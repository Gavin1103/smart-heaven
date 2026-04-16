#ifndef BRIDGE_SIGNALING_H
#define BRIDGE_SIGNALING_H

#include <Arduino.h>

namespace bridge {

/// Traffic light color, shared by road and water signaling.
/// Water traffic only supports Red/Green (no Yellow output on the 595).
enum class Color : uint8_t {
    Off,
    Red,
    Green,
    Yellow,  // Road only (Q2). Ignored for water traffic.
};

/// Drives the SN74HC595 shift register (LEDs) and the alarm buzzer.
///
/// Pin assignments (direct GPIO, no I2C):
///   SER=6, SRCLK=7, RCLK=8, OE=9 (active LOW), Buzzer=12
///
/// Shift-register output mapping (from docs/features/bridge/bridge_components_list.md):
///   Q0 Road Red    Q1 Road Green    Q2 Road Yellow
///   Q3 Water Red   Q4 Water Green
///   Q5 Status 1    Q6 Status 2      Q7 Fault
///
/// Call begin() once in setup(), then call update() every loop() iteration
/// to service the non-blocking buzzer alarm pattern.
class BridgeSignaling {
public:
    bool begin();
    void update();

    // --- Shift register LED control ---
    void setRoadTraffic(Color c);
    void setWaterTraffic(Color c);
    void setStatus(bool s1, bool s2);
    void setFault(bool on);

    // --- Buzzer control ---
    /// Immediate on/off; also cancels any running alarm pattern.
    void setBuzzer(bool on);

    /// Starts a non-blocking 500 ms on/off alarm pattern (driven by update()).
    void triggerAlarm();

    /// Stops the alarm pattern and silences the buzzer.
    void stopAlarm();

private:
    // --- Pin constants ---
    static constexpr uint8_t PIN_SER    = 6;
    static constexpr uint8_t PIN_SRCLK  = 7;
    static constexpr uint8_t PIN_RCLK   = 8;
    static constexpr uint8_t PIN_OE     = 9;   // Active LOW — drive LOW to enable outputs
    static constexpr uint8_t PIN_BUZZER = 12;

    // --- Shift register bit masks (Q0 = LSB) ---
    static constexpr uint8_t BIT_ROAD_RED    = (1u << 0);
    static constexpr uint8_t BIT_ROAD_GREEN  = (1u << 1);
    static constexpr uint8_t BIT_ROAD_YELLOW = (1u << 2);
    static constexpr uint8_t BIT_WATER_RED   = (1u << 3);
    static constexpr uint8_t BIT_WATER_GREEN = (1u << 4);
    static constexpr uint8_t BIT_STATUS_1    = (1u << 5);
    static constexpr uint8_t BIT_STATUS_2    = (1u << 6);
    static constexpr uint8_t BIT_FAULT       = (1u << 7);

    // --- Alarm timing (non-blocking, millis-based) ---
    static constexpr unsigned long ALARM_TOGGLE_MS = 500UL;

    uint8_t       _outputByte      = 0x00;
    bool          _alarmActive     = false;
    bool          _alarmBuzzerOn   = false;
    unsigned long _alarmLastToggle = 0;

    /// Shifts 8 bits into the 74HC595 MSB-first and latches to outputs.
    /// Mirrors the Rust shift_register.rs write_byte() logic.
    void _writeByte(uint8_t data);

    /// Pushes the current _outputByte to the shift register.
    void _flushOutputs();
};

} // namespace bridge

#endif // BRIDGE_SIGNALING_H
