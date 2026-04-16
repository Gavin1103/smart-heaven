#include "BridgeSignaling.h"

namespace bridge {

// ---------------------------------------------------------------------------
// Public
// ---------------------------------------------------------------------------

bool BridgeSignaling::begin() {
    pinMode(PIN_SER,    OUTPUT);
    pinMode(PIN_SRCLK,  OUTPUT);
    pinMode(PIN_RCLK,   OUTPUT);
    pinMode(PIN_OE,     OUTPUT);
    pinMode(PIN_BUZZER, OUTPUT);

    // Enable shift register outputs — OE is active LOW.
    digitalWrite(PIN_OE, LOW);

    // Silence buzzer on startup.
    digitalWrite(PIN_BUZZER, LOW);

    // Clear all LEDs by shifting out 0x00.
    _outputByte = 0x00;
    _writeByte(_outputByte);

    return true;
}

void BridgeSignaling::update() {
    if (!_alarmActive) return;

    unsigned long now = millis();
    if (now - _alarmLastToggle >= ALARM_TOGGLE_MS) {
        _alarmLastToggle = now;
        _alarmBuzzerOn   = !_alarmBuzzerOn;
        digitalWrite(PIN_BUZZER, _alarmBuzzerOn ? HIGH : LOW);
    }
}

// --- Shift register LED control ---

void BridgeSignaling::setRoadTraffic(Color c) {
    _outputByte &= ~(BIT_ROAD_RED | BIT_ROAD_GREEN | BIT_ROAD_YELLOW);
    switch (c) {
        case Color::Red:    _outputByte |= BIT_ROAD_RED;    break;
        case Color::Green:  _outputByte |= BIT_ROAD_GREEN;  break;
        case Color::Yellow: _outputByte |= BIT_ROAD_YELLOW; break;
        case Color::Off:    break;
    }
    _flushOutputs();
}

void BridgeSignaling::setWaterTraffic(Color c) {
    _outputByte &= ~(BIT_WATER_RED | BIT_WATER_GREEN);
    switch (c) {
        case Color::Red:   _outputByte |= BIT_WATER_RED;   break;
        case Color::Green: _outputByte |= BIT_WATER_GREEN; break;
        // Water traffic has no Yellow output (no Q5 mapping); treat as Off.
        case Color::Yellow:
        case Color::Off:   break;
    }
    _flushOutputs();
}

void BridgeSignaling::setStatus(bool s1, bool s2) {
    _outputByte &= ~(BIT_STATUS_1 | BIT_STATUS_2);
    if (s1) _outputByte |= BIT_STATUS_1;
    if (s2) _outputByte |= BIT_STATUS_2;
    _flushOutputs();
}

void BridgeSignaling::setFault(bool on) {
    if (on) {
        _outputByte |= BIT_FAULT;
    } else {
        _outputByte &= ~BIT_FAULT;
    }
    _flushOutputs();
}

// --- Buzzer control ---

void BridgeSignaling::setBuzzer(bool on) {
    _alarmActive = false;  // Cancel any running alarm pattern.
    digitalWrite(PIN_BUZZER, on ? HIGH : LOW);
}

void BridgeSignaling::triggerAlarm() {
    _alarmActive     = true;
    _alarmBuzzerOn   = true;
    _alarmLastToggle = millis();
    digitalWrite(PIN_BUZZER, HIGH);
}

void BridgeSignaling::stopAlarm() {
    _alarmActive = false;
    digitalWrite(PIN_BUZZER, LOW);
}

// ---------------------------------------------------------------------------
// Private
// ---------------------------------------------------------------------------

void BridgeSignaling::_writeByte(uint8_t data) {
    // Shift MSB first — matches the Rust write_byte() loop: (0..8).rev()
    for (int8_t i = 7; i >= 0; i--) {
        digitalWrite(PIN_SER, (data & (1u << i)) ? HIGH : LOW);
        // Pulse shift clock to push bit into register.
        digitalWrite(PIN_SRCLK, HIGH);
        digitalWrite(PIN_SRCLK, LOW);
    }
    // Pulse latch clock to transfer shift register to output register.
    digitalWrite(PIN_RCLK, HIGH);
    digitalWrite(PIN_RCLK, LOW);
}

void BridgeSignaling::_flushOutputs() {
    _writeByte(_outputByte);
}

} // namespace bridge
