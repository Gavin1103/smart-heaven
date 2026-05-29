// Tests BridgeSensors in isolation: debounce counters, sonar distance
// calculation, encoder direction, and HX711 glitch filtering.
// BridgeSensors is constructed directly with mock MCP/PCA instances.

#include <unity.h>
#include "stubs/Arduino.h"
#include "BridgeSensors.h"

uint32_t custom_mock_millis = 0;
uint32_t custom_mock_micros = 0;
MockSerial Serial;

static I2CManager bus(8, 9);
static MCP23017   mcp(bus, 0x20);
static PCA9685    pca(bus, 0x40);

void setUp() {
    custom_mock_millis = 0;
    custom_mock_micros = 0;
    mock_mcp::reset();
    mock_pca::reset();
}

void tearDown() {}

// ── Reed debounce ─────────────────────────────────────────────────────────────
// Reed switch is active-low on MCP_B_REED (bit 4).

void test_reed_not_triggered_by_default() {
    bridge::BridgeSensors s(mcp, pca);
    s.begin();
    s.update();
    TEST_ASSERT_FALSE(s.isReedClosed());
}

void test_reed_requires_two_consecutive_low_reads() {
    bridge::BridgeSensors s(mcp, pca);
    s.begin();
    mock_mcp::portB = 0xFF & ~(1u << 4);  // bit4 = 0 → reed triggered
    s.update();
    TEST_ASSERT_FALSE(s.isReedClosed());   // confirmCount = 1, need 2
    s.update();
    TEST_ASSERT_TRUE(s.isReedClosed());    // confirmCount = 2
}

void test_reed_clears_on_high_read() {
    bridge::BridgeSensors s(mcp, pca);
    s.begin();
    mock_mcp::portB = 0xFF & ~(1u << 4);
    s.update(); s.update();
    TEST_ASSERT_TRUE(s.isReedClosed());
    mock_mcp::portB = 0xFF;               // bit4 = 1 → not triggered
    s.update();
    TEST_ASSERT_FALSE(s.isReedClosed());  // confirmCount reset to 0
}

// ── IR obstacle debounce ──────────────────────────────────────────────────────
// IR is active-low on MCP_B_IR (bit 5).

void test_ir_requires_two_consecutive_low_reads() {
    bridge::BridgeSensors s(mcp, pca);
    s.begin();
    mock_mcp::portB = 0xFF & ~(1u << 5);  // bit5 = 0 → obstacle
    s.update();
    TEST_ASSERT_FALSE(s.isObstacleBlocking());
    s.update();
    TEST_ASSERT_TRUE(s.isObstacleBlocking());
}

void test_ir_clears_when_unblocked() {
    bridge::BridgeSensors s(mcp, pca);
    s.begin();
    mock_mcp::portB = 0xFF & ~(1u << 5);
    s.update(); s.update();
    TEST_ASSERT_TRUE(s.isObstacleBlocking());
    mock_mcp::portB = 0xFF;
    s.update();
    TEST_ASSERT_FALSE(s.isObstacleBlocking());
}

// ── Encoder direction ─────────────────────────────────────────────────────────
// MCP_B_ENC_A=1 (CLK), MCP_B_ENC_B=2 (DT).
// Rule: if DT != CLK on a CLK edge → position++; else → position--.

void test_encoder_increments_clockwise() {
    // portB=0xFF → CLK=1 (initial lastClk after begin)
    bridge::BridgeSensors s(mcp, pca);
    mock_mcp::portB = 0xFF;
    s.begin();  // lastClk = (0xFF>>1)&1 = 1

    // CLK 1→0, DT=1: dt(1) != currentClk(0) → position++
    mock_mcp::portB = 0xFF & ~(1u << 1);   // bit1=0, bit2=1
    s.update();
    TEST_ASSERT_EQUAL(1, s.getEncoderPosition());
}

void test_encoder_decrements_counter_clockwise() {
    bridge::BridgeSensors s(mcp, pca);
    mock_mcp::portB = 0xFF;
    s.begin();  // lastClk = 1

    // CLK 1→0, DT=0: dt(0) == currentClk(0) → position--
    mock_mcp::portB = 0xFF & ~(1u << 1) & ~(1u << 2);  // bit1=0, bit2=0
    s.update();
    TEST_ASSERT_EQUAL(-1, s.getEncoderPosition());
}

void test_encoder_reset() {
    bridge::BridgeSensors s(mcp, pca);
    mock_mcp::portB = 0xFF;
    s.begin();
    mock_mcp::portB = 0xFF & ~(1u << 1);
    s.update();
    TEST_ASSERT_EQUAL(1, s.getEncoderPosition());
    s.resetEncoderPosition();
    TEST_ASSERT_EQUAL(0, s.getEncoderPosition());
}

// ── Sonar distance + debounce ─────────────────────────────────────────────────
// MCP_B_ECHO_EAST = bit6.  distMm = (pulseUs * 343) / 2000.
// BOAT_DETECT_MM = 500 → pulseUs must be < ~2915 us.
// DEBOUNCE_SAMPLES = 2 → need two valid close-range pulses.

static void simulate_east_echo_pulse(bridge::BridgeSensors& s, uint32_t pulseUs) {
    // rising edge
    mock_mcp::portB |= (1u << 6);
    s.update();
    // advancing micros and falling edge
    custom_mock_micros += pulseUs;
    mock_mcp::portB &= ~(1u << 6);
    s.update();
}

void test_sonar_not_detected_initially() {
    bridge::BridgeSensors s(mcp, pca);
    mock_mcp::portB = 0xFF & ~(1u << 6);  // echo LOW (not yet triggered)
    s.begin();
    s.update();
    TEST_ASSERT_FALSE(s.isBoatDetectedEast());
}

void test_sonar_detects_after_two_close_pulses() {
    bridge::BridgeSensors s(mcp, pca);
    mock_mcp::portB = 0xFF & ~(1u << 6);
    s.begin();
    // pulse 1: 1000 us → 171 mm → in range
    simulate_east_echo_pulse(s, 1000);
    TEST_ASSERT_FALSE(s.isBoatDetectedEast());  // confirmCount = 1
    // pulse 2: another 1000 us pulse
    simulate_east_echo_pulse(s, 1000);
    TEST_ASSERT_TRUE(s.isBoatDetectedEast());   // confirmCount = 2
}

void test_sonar_no_detect_beyond_range() {
    bridge::BridgeSensors s(mcp, pca);
    mock_mcp::portB = 0xFF & ~(1u << 6);
    s.begin();
    // pulse: 6000 us → 1029 mm → out of range → confirmCount stays 0
    simulate_east_echo_pulse(s, 6000);
    simulate_east_echo_pulse(s, 6000);
    TEST_ASSERT_FALSE(s.isBoatDetectedEast());
}

// ── HX711 glitch filtering ────────────────────────────────────────────────────
// When portA = 0x00 (DOUT bit4=0 → HX711 ready, all data bits = 0),
// _hx711ReadRaw returns 0 → HX711_GLITCH_ZERO → discarded.
// carCounter must remain 0 through the tare phase.

void test_hx711_glitch_zero_not_counted() {
    bridge::BridgeSensors s(mcp, pca);
    mock_mcp::portA = 0x00;  // DOUT=0 → ready; all data bits 0 → raw=0 → glitch
    s.begin();
    // Advance time so HX711 polling triggers on every update
    for (int i = 0; i < 40; i++) {
        custom_mock_millis += 20;
        s.update();
    }
    TEST_ASSERT_FALSE(s.isWeightDetected());
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_reed_not_triggered_by_default);
    RUN_TEST(test_reed_requires_two_consecutive_low_reads);
    RUN_TEST(test_reed_clears_on_high_read);
    RUN_TEST(test_ir_requires_two_consecutive_low_reads);
    RUN_TEST(test_ir_clears_when_unblocked);
    RUN_TEST(test_encoder_increments_clockwise);
    RUN_TEST(test_encoder_decrements_counter_clockwise);
    RUN_TEST(test_encoder_reset);
    RUN_TEST(test_sonar_not_detected_initially);
    RUN_TEST(test_sonar_detects_after_two_close_pulses);
    RUN_TEST(test_sonar_no_detect_beyond_range);
    RUN_TEST(test_hx711_glitch_zero_not_counted);
    return UNITY_END();
}
