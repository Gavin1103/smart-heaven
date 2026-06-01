// Tests BridgeSignaling: verifies that the correct bitmask byte is shifted into
// the 74HC595 shift register (captured in mock_mcp::lastSRByte) for each
// signal state, and that PCA9685 buzzer channel calls are correct.

#include <unity.h>
#include "stubs/Arduino.h"
#include "city_config.h"  // PCA_CH_BUZZER and other channel macros (not pulled in by BridgeSignaling.h)
#include "BridgeSignaling.h"

uint32_t custom_mock_millis = 0;
uint32_t custom_mock_micros = 0;
MockSerial Serial;

static I2CManager bus(8, 9);
static MCP23017   mcp(bus, 0x20);
static PCA9685    pca(bus, 0x40);

// Bit masks mirrored from BridgeSignaling.h (private, but values are in .h)
static constexpr uint8_t BIT_ROAD_RED    = (1u << 0);
static constexpr uint8_t BIT_ROAD_GREEN  = (1u << 1);
static constexpr uint8_t BIT_ROAD_YELLOW = (1u << 2);
static constexpr uint8_t BIT_WATER_RED   = (1u << 3);
static constexpr uint8_t BIT_WATER_GREEN = (1u << 4);
static constexpr uint8_t BIT_STATUS_1    = (1u << 5);
static constexpr uint8_t BIT_STATUS_2    = (1u << 6);
static constexpr uint8_t BIT_FAULT       = (1u << 7);

void setUp() {
    custom_mock_millis = 0;
    mock_mcp::reset();
    mock_pca::reset();
}

void tearDown() {}

// ── Road traffic ──────────────────────────────────────────────────────────────

void test_road_red() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setRoadTraffic(bridge::Color::Red);
    TEST_ASSERT_BITS(BIT_ROAD_RED | BIT_ROAD_GREEN | BIT_ROAD_YELLOW,
                     BIT_ROAD_RED,
                     mock_mcp::lastSRByte);
}

void test_road_green() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setRoadTraffic(bridge::Color::Green);
    TEST_ASSERT_BITS(BIT_ROAD_RED | BIT_ROAD_GREEN | BIT_ROAD_YELLOW,
                     BIT_ROAD_GREEN,
                     mock_mcp::lastSRByte);
}

void test_road_yellow() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setRoadTraffic(bridge::Color::Yellow);
    TEST_ASSERT_BITS(BIT_ROAD_RED | BIT_ROAD_GREEN | BIT_ROAD_YELLOW,
                     BIT_ROAD_YELLOW,
                     mock_mcp::lastSRByte);
}

void test_road_off_clears_all_road_bits() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setRoadTraffic(bridge::Color::Red);
    s.setRoadTraffic(bridge::Color::Off);
    TEST_ASSERT_BITS(BIT_ROAD_RED | BIT_ROAD_GREEN | BIT_ROAD_YELLOW,
                     0x00,
                     mock_mcp::lastSRByte);
}

// ── Water traffic ─────────────────────────────────────────────────────────────

void test_water_red() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setWaterTraffic(bridge::Color::Red);
    TEST_ASSERT_BITS(BIT_WATER_RED | BIT_WATER_GREEN,
                     BIT_WATER_RED,
                     mock_mcp::lastSRByte);
}

void test_water_green() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setWaterTraffic(bridge::Color::Green);
    TEST_ASSERT_BITS(BIT_WATER_RED | BIT_WATER_GREEN,
                     BIT_WATER_GREEN,
                     mock_mcp::lastSRByte);
}

// ── Independent channels don't clobber each other ────────────────────────────

void test_road_and_water_bits_independent() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setRoadTraffic(bridge::Color::Red);
    s.setWaterTraffic(bridge::Color::Green);
    TEST_ASSERT_BITS(BIT_ROAD_RED,   BIT_ROAD_RED,   mock_mcp::lastSRByte);
    TEST_ASSERT_BITS(BIT_WATER_GREEN,BIT_WATER_GREEN, mock_mcp::lastSRByte);
}

// ── Fault bit ─────────────────────────────────────────────────────────────────

void test_fault_bit_set_and_cleared() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setFault(true);
    TEST_ASSERT_BITS(BIT_FAULT, BIT_FAULT, mock_mcp::lastSRByte);
    s.setFault(false);
    TEST_ASSERT_BITS(BIT_FAULT, 0x00, mock_mcp::lastSRByte);
}

// ── Status bits ───────────────────────────────────────────────────────────────

void test_status_bits() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setStatus(true, false);
    TEST_ASSERT_BITS(BIT_STATUS_1 | BIT_STATUS_2, BIT_STATUS_1, mock_mcp::lastSRByte);
    s.setStatus(false, true);
    TEST_ASSERT_BITS(BIT_STATUS_1 | BIT_STATUS_2, BIT_STATUS_2, mock_mcp::lastSRByte);
}

// ── Buzzer / PCA9685 ──────────────────────────────────────────────────────────

void test_buzzer_on_sets_pca_channel() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setBuzzer(true);
    TEST_ASSERT_EQUAL(PCA_CH_BUZZER, mock_pca::lastChannel.ch);
    TEST_ASSERT_EQUAL(0,    mock_pca::lastChannel.on);
    TEST_ASSERT_EQUAL(2048, mock_pca::lastChannel.off);
}

void test_buzzer_off_calls_full_off() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    s.setBuzzer(false);
    TEST_ASSERT_EQUAL(PCA_CH_BUZZER, mock_pca::lastFullOff);
}

void test_begin_clears_all_leds() {
    bridge::BridgeSignaling s(mcp, pca);
    s.begin();
    TEST_ASSERT_EQUAL_HEX8(0x00, mock_mcp::lastSRByte);
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_begin_clears_all_leds);
    RUN_TEST(test_road_red);
    RUN_TEST(test_road_green);
    RUN_TEST(test_road_yellow);
    RUN_TEST(test_road_off_clears_all_road_bits);
    RUN_TEST(test_water_red);
    RUN_TEST(test_water_green);
    RUN_TEST(test_road_and_water_bits_independent);
    RUN_TEST(test_fault_bit_set_and_cleared);
    RUN_TEST(test_status_bits);
    RUN_TEST(test_buzzer_on_sets_pca_channel);
    RUN_TEST(test_buzzer_off_calls_full_off);
    return UNITY_END();
}
