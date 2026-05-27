#ifndef STUBS_ARDUINO_H
#define STUBS_ARDUINO_H

#include <stddef.h>
#include <stdint.h>

// Mock time controller that you can manually advance in your tests
extern uint32_t custom_mock_millis;
extern uint32_t custom_mock_micros;

inline uint32_t millis() { return custom_mock_millis; }
inline uint32_t micros() { return custom_mock_micros; }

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