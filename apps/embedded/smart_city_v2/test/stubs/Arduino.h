#ifndef STUBS_ARDUINO_H
#define STUBS_ARDUINO_H

#include <stddef.h>
#include <stdint.h>

// Mock time controller that you can manually advance in your tests
extern uint32_t custom_mock_millis;
extern uint32_t custom_mock_micros;

inline uint32_t millis() { return custom_mock_millis; }
inline uint32_t micros() { return custom_mock_micros; }

// ── Digital GPIO mock ──────────────────────────────────────────────────────
// Direct-GPIO modules (e.g. RailwaySystem) use pinMode/digitalWrite/digitalRead.
// Tests drive inputs via mock_gpio::in[pin] and inspect outputs via
// mock_gpio::out[pin]. Pin numbers index a fixed table (ESP32-S3 GPIO ≤ 48).
#define HIGH 1
#define LOW  0
#define INPUT        0
#define OUTPUT       1
#define INPUT_PULLUP 2

namespace mock_gpio {
    inline constexpr int PIN_COUNT = 64;
    inline int out[PIN_COUNT];   // last value written via digitalWrite()
    inline int in[PIN_COUNT];    // value returned by digitalRead()
    inline int mode[PIN_COUNT];  // last pinMode() applied

    inline void reset() {
        for (int i = 0; i < PIN_COUNT; ++i) { out[i] = LOW; in[i] = LOW; mode[i] = INPUT; }
    }
}

inline void pinMode(int pin, int m) {
    if (pin >= 0 && pin < mock_gpio::PIN_COUNT) mock_gpio::mode[pin] = m;
}
inline void digitalWrite(int pin, int v) {
    if (pin >= 0 && pin < mock_gpio::PIN_COUNT) mock_gpio::out[pin] = v;
}
inline int digitalRead(int pin) {
    return (pin >= 0 && pin < mock_gpio::PIN_COUNT) ? mock_gpio::in[pin] : LOW;
}
inline void delayMicroseconds(uint32_t) {}
inline void delay(unsigned long) {}  // no-op in native tests (hardware-only settle)

// ── LEDC (servo PWM) mock ──────────────────────────────────────────────────
// RailwaySystem drives its servos via the native LEDC API. Tests inspect motion
// through mock_ledc: which pin each channel is attached to, the last duty
// written, and a duty→angle inverse that mirrors RailwayMotion's servo mapping
// (500–2500 µs over 0–180°, 20000 µs frame, 14-bit resolution).
namespace mock_ledc {
    inline constexpr int CH_COUNT = 16;
    inline constexpr float PULSE_MIN_US = 500.0f;
    inline constexpr float PULSE_MAX_US = 2500.0f;
    inline constexpr float FRAME_US     = 20000.0f;
    inline constexpr int   RES_BITS     = 14;

    inline int      chPin[CH_COUNT];                 // pin attached to channel, -1 if none
    inline bool     pinAttached[mock_gpio::PIN_COUNT];
    inline uint32_t pinDuty[mock_gpio::PIN_COUNT];   // last duty seen on that pin

    inline void reset() {
        for (int i = 0; i < CH_COUNT; ++i) chPin[i] = -1;
        for (int i = 0; i < mock_gpio::PIN_COUNT; ++i) { pinAttached[i] = false; pinDuty[i] = 0; }
    }

    // Invert the duty back to a commanded angle (rounded to nearest degree).
    inline int angleOfPin(int pin) {
        if (pin < 0 || pin >= mock_gpio::PIN_COUNT) return -1;
        float maxDuty = static_cast<float>((1UL << RES_BITS) - 1);
        float pulseUs = (static_cast<float>(pinDuty[pin]) / maxDuty) * FRAME_US;
        float deg = (pulseUs - PULSE_MIN_US) / (PULSE_MAX_US - PULSE_MIN_US) * 180.0f;
        return static_cast<int>(deg + 0.5f);
    }
}

inline void ledcSetup(int /*ch*/, int /*freq*/, int /*resBits*/) {}

inline int ledcAttachPin(int pin, int ch) {
    if (ch >= 0 && ch < mock_ledc::CH_COUNT) mock_ledc::chPin[ch] = pin;
    if (pin >= 0 && pin < mock_gpio::PIN_COUNT) mock_ledc::pinAttached[pin] = true;
    return ch;
}

inline void ledcDetachPin(int pin) {
    if (pin >= 0 && pin < mock_gpio::PIN_COUNT) mock_ledc::pinAttached[pin] = false;
    for (int c = 0; c < mock_ledc::CH_COUNT; ++c)
        if (mock_ledc::chPin[c] == pin) mock_ledc::chPin[c] = -1;
}

inline void ledcWrite(int ch, uint32_t duty) {
    if (ch < 0 || ch >= mock_ledc::CH_COUNT) return;
    int pin = mock_ledc::chPin[ch];
    if (pin >= 0 && pin < mock_gpio::PIN_COUNT) mock_ledc::pinDuty[pin] = duty;
}

// Minimal Serial Stub
class MockSerial {
public:
    void begin(unsigned long) {}
    void print(const char*) {}
    void println(const char*) {}
    template<typename... Args>
    void printf(const char*, Args...) {}
};
extern MockSerial Serial;

#endif