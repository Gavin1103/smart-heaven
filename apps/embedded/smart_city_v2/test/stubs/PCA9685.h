// Native-test mock for the PCA9685 driver. The real driver lives in its own
// library (lib/PCA9685) which `lib_ignore` excludes from the native build, so
// the bridge code's quoted #include "PCA9685.h" resolves to this stub via
// `-I test/stubs`. Tests inspect the mock_pca namespace to observe driver I/O.
#pragma once
#include <stdint.h>
#include "I2CManager.h"

// Global state — read/write by tests between update() calls
namespace mock_pca {
    inline uint8_t  addr        = 0;
    inline uint8_t  lastFullOff = 0xFF;

    struct ChannelCall { uint8_t ch; uint16_t on; uint16_t off; };
    inline ChannelCall lastChannel = {0, 0, 0};

    struct ServoCall { uint8_t ch; uint8_t degrees; };
    inline ServoCall lastServo = {0, 0};

    inline void reset() {
        lastFullOff    = 0xFF;
        lastChannel    = {0, 0, 0};
        lastServo      = {0, 0};
    }
}

class PCA9685 {
public:
    PCA9685(I2CManager&, uint8_t a) { mock_pca::addr = a; }
    bool begin(float)                                     { return true; }
    void setChannel(uint8_t ch, uint16_t on, uint16_t off){ mock_pca::lastChannel = {ch, on, off}; }
    void setFullOff(uint8_t ch)                           { mock_pca::lastFullOff = ch; }
    void setServoAngle(uint8_t ch, uint8_t deg)           { mock_pca::lastServo = {ch, deg}; }
    void setSonarTrigger(uint8_t, uint16_t)               {}
};
