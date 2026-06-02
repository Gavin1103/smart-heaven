// Native-test mock for the MCP23017 driver. The real driver lives in its own
// library (lib/MCP23017) which `lib_ignore` excludes from the native build, so
// the bridge code's quoted #include "MCP23017.h" resolves to this stub via
// `-I test/stubs`. Tests inspect the mock_mcp namespace to observe driver I/O.
#pragma once
#include <stdint.h>
#include "I2CManager.h"

// MCP_A_SR_DATA = GPA6, MCP_A_SR_CLK = GPA7  (from city_config.h)
static constexpr uint8_t MOCK_SR_DATA_BIT = 6;
static constexpr uint8_t MOCK_SR_CLK_BIT  = 7;

// Global state — set by tests, read by all MCP23017 instances in the binary.
// Using C++17 inline variables to avoid ODR issues across translation units.
namespace mock_mcp {
    inline uint8_t portA = 0x00;  // what readPortA() returns
    inline uint8_t portB = 0xFF;  // what readPortB() returns (0xFF = pullups, nothing triggered)
    inline uint8_t latchA = 0x00; // tracks writePortA / setBitA output
    inline uint8_t latchB = 0x00;
    inline uint8_t addr   = 0;    // recorded in constructor for address-math tests

    // Shift-register tracking: capture the byte shifted into 74HC595 on each
    // complete 8-clock sequence (MSB-first, sampled on CLK rising edge).
    inline bool    srClkPrev  = false;
    inline uint8_t srScratch  = 0;
    inline uint8_t srBitCount = 0;
    inline uint8_t lastSRByte = 0;  // updated after every complete 8-bit shift

    inline void reset() {
        portA = 0x00; portB = 0xFF;
        latchA = 0;   latchB = 0;
        srClkPrev = false; srScratch = 0; srBitCount = 0; lastSRByte = 0;
    }
}

class MCP23017 {
public:
    MCP23017(I2CManager&, uint8_t a) { mock_mcp::addr = a; }

    bool    begin(uint8_t, uint8_t, uint8_t, uint8_t) { return true; }
    uint8_t readPortA() { return mock_mcp::portA; }
    uint8_t readPortB() { return mock_mcp::portB; }
    uint8_t latchA()  const { return mock_mcp::latchA; }

    void writePortA(uint8_t v) { mock_mcp::latchA = v; }

    void setBitA(uint8_t bit, bool on) {
        bool prevClk = (mock_mcp::latchA >> MOCK_SR_CLK_BIT) & 1u;
        if (on) mock_mcp::latchA |=  (1u << bit);
        else    mock_mcp::latchA &= ~(1u << bit);

        if (bit == MOCK_SR_CLK_BIT) {
            bool nowClk = on;
            if (nowClk && !prevClk) {  // rising edge — sample DATA (GPA6)
                bool dataVal = (mock_mcp::latchA >> MOCK_SR_DATA_BIT) & 1u;
                mock_mcp::srScratch = (mock_mcp::srScratch << 1) | (dataVal ? 1u : 0u);
                if (++mock_mcp::srBitCount >= 8) {
                    mock_mcp::lastSRByte = mock_mcp::srScratch;
                    mock_mcp::srBitCount = 0;
                }
            }
        }
    }

    void setBitB(uint8_t bit, bool on) {
        if (on) mock_mcp::latchB |=  (1u << bit);
        else    mock_mcp::latchB &= ~(1u << bit);
    }

    void pulseBitA(uint8_t bit) {       // HIGH then LOW; ends low
        mock_mcp::latchA |=  (1u << bit);
        mock_mcp::latchA &= ~(1u << bit);
    }

    void setBusClock(uint32_t) {}
};
