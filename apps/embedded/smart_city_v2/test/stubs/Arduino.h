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