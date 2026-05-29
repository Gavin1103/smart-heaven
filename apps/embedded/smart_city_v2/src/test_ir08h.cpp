// =============================================================================
// test_ir08h.cpp — Standalone IR-08H obstacle sensor bench test
// =============================================================================
// Tests the IR-08H module on its own, wired DIRECTLY to the ESP32-S3 (bypasses
// the Bridge Node PCB / MCP23017). Use this to verify the component after
// resoldering its resistors.
//
// Upload : pio run -e irtest -t upload
// Monitor: pio device monitor -e irtest
//
// ── Wiring (ESP32-S3 DevKitM-1) ──────────────────────────────────────────────
//   IR-08H VCC  -> 3V3        (use 3V3, NOT 5V — ESP32 GPIOs are not 5V tolerant)
//   IR-08H GND  -> GND
//   IR-08H OUT  -> GPIO 4
//
// The module's digital OUT is active-LOW: it goes LOW when an obstacle is
// detected and HIGH when the path is clear. The onboard LED also lights on
// detection. Adjust the potentiometer to set detection distance.
// =============================================================================

#include <Arduino.h>

static constexpr uint8_t IR_OUT_PIN = 4;

static int  _lastState   = -1;
static unsigned long _lastPrintMs = 0;

void setup() {
    Serial.begin(115200);
    delay(300);
    pinMode(IR_OUT_PIN, INPUT);   // module output is push-pull; no pull needed

    Serial.println(F("\n=== IR-08H bench test ==="));
    Serial.println(F("OUT on GPIO 4. LOW = obstacle detected, HIGH = clear."));
    Serial.println(F("Wave your hand in front of the sensor...\n"));
}

void loop() {
    int raw = digitalRead(IR_OUT_PIN);     // LOW = blocked (active-low)
    bool blocked = (raw == LOW);

    // Print on every change, plus a heartbeat every 2 s so you know it's alive.
    if (raw != _lastState || (millis() - _lastPrintMs) >= 2000UL) {
        Serial.printf("[IR] raw=%d  ->  %s\n", raw, blocked ? "OBSTACLE" : "clear");
        _lastState   = raw;
        _lastPrintMs = millis();
    }
    delay(20);
}
