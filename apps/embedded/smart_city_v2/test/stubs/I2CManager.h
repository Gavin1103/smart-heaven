#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <vector>

class I2CManager {
public:
    I2CManager(uint8_t, uint8_t, uint32_t = 400000) {}
    bool begin() { return true; }
    void setBusClock(uint32_t) {}
    bool writeBytes(uint8_t, uint8_t, const uint8_t*, size_t) { return true; }
    bool readBytes(uint8_t, uint8_t, uint8_t* buf, size_t len) {
        memset(buf, 0, len);
        return true;
    }
    std::vector<uint8_t> scan() { return {}; }
};
