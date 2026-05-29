#ifndef STUBS_ESP32SERVO_H
#define STUBS_ESP32SERVO_H

// Native-build mock of the madhephaestus/ESP32Servo library.
// Records the last angle written and attach state per pin so tests can assert
// barrier position without real PWM hardware.

#include <stdint.h>

namespace mock_servo {
    inline constexpr int PIN_COUNT = 64;
    inline int  angle[PIN_COUNT];    // last write() value (-1 = never written)
    inline bool attached[PIN_COUNT]; // true between attach() and detach()

    inline void reset() {
        for (int i = 0; i < PIN_COUNT; ++i) { angle[i] = -1; attached[i] = false; }
    }
}

class Servo {
public:
    // Real API returns the LEDC channel; tests don't care, so return the pin.
    int attach(int pin) {
        _pin = pin;
        if (pin >= 0 && pin < mock_servo::PIN_COUNT) mock_servo::attached[pin] = true;
        return pin;
    }
    int attach(int pin, int /*minUs*/, int /*maxUs*/) { return attach(pin); }

    void write(int deg) {
        if (_pin >= 0 && _pin < mock_servo::PIN_COUNT) mock_servo::angle[_pin] = deg;
    }

    void detach() {
        if (_pin >= 0 && _pin < mock_servo::PIN_COUNT) mock_servo::attached[_pin] = false;
    }

    bool attached() const {
        return _pin >= 0 && _pin < mock_servo::PIN_COUNT && mock_servo::attached[_pin];
    }

private:
    int _pin = -1;
};

#endif // STUBS_ESP32SERVO_H
