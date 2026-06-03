// Tests BridgeMotion: stepper half-step sequencing, step count tracking,
// direction, and barrier servo phase transitions.

#include <unity.h>
#include "stubs/Arduino.h"
#include "city_config.h"  // PCA_CH_SERVO_LEFT / PCA_CH_SERVO_RIGHT macros (not pulled in by BridgeMotion.h)
#include "BridgeMotion.h"

uint32_t custom_mock_millis = 0;
uint32_t custom_mock_micros = 0;
MockSerial Serial;

static I2CManager bus(8, 9);
static MCP23017   mcp(bus, 0x20);
static PCA9685    pca(bus, 0x40);

// 28BYJ-48 half-step sequence (from BridgeMotion.cpp)
static const uint8_t HALF_STEP_SEQ[8] = {
    0b00000001, 0b00000011, 0b00000010, 0b00000110,
    0b00000100, 0b00001100, 0b00001000, 0b00001001,
};

void setUp() {
    custom_mock_millis = 0;
    custom_mock_micros = 0;
    mock_mcp::reset();
    mock_pca::reset();
}

void tearDown() {}

// ── begin() de-energises coils ────────────────────────────────────────────────

void test_begin_clears_stepper_coils() {
    bridge::BridgeMotion m(mcp, pca);
    mock_mcp::latchA = 0xFF;  // pre-set latch to non-zero
    m.begin();
    TEST_ASSERT_EQUAL_HEX8(0x00, mock_mcp::latchA & 0x0F);
}

// ── moveBy → step after STEPPER_STEP_MS (3 ms) ───────────────────────────────

void test_stepper_not_moving_initially() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    TEST_ASSERT_FALSE(m.isStepperMoving());
}

void test_stepper_moving_after_move_by() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    m.moveBy(10);
    TEST_ASSERT_TRUE(m.isStepperMoving());
}

void test_stepper_advances_one_step_after_delay() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    // Request 2 steps so the motor doesn't auto-stop (clearing coils) after step 1
    m.moveBy(2);
    custom_mock_millis = 3;
    m.update();
    TEST_ASSERT_EQUAL_HEX8(HALF_STEP_SEQ[1], mock_mcp::latchA & 0x0F);
    TEST_ASSERT_TRUE(m.isStepperMoving());
}

void test_stepper_no_step_before_delay() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    m.moveBy(2);
    custom_mock_millis = 2;  // < STEPPER_STEP_MS (3)
    m.update();
    TEST_ASSERT_EQUAL_HEX8(0x00, mock_mcp::latchA & 0x0F);
    TEST_ASSERT_TRUE(m.isStepperMoving());
}

void test_stepper_direction_forward_cycles_sequence() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    // Request 4 steps; check steps 1-3 (step 4 would trigger auto-stop)
    m.moveBy(4);
    for (int step = 1; step <= 3; step++) {
        custom_mock_millis = (uint32_t)step * 3UL;
        m.update();
        TEST_ASSERT_EQUAL_HEX8(HALF_STEP_SEQ[step], mock_mcp::latchA & 0x0F);
    }
}

void test_stepper_direction_backward() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    m.moveBy(-2);
    custom_mock_millis = 3;
    m.update();
    // Backward: idx = (0 + 7) % 8 = 7
    TEST_ASSERT_EQUAL_HEX8(HALF_STEP_SEQ[7], mock_mcp::latchA & 0x0F);
}

void test_stepper_upper_nibble_preserved() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    mock_mcp::latchA = 0x60;
    m.moveBy(2);
    custom_mock_millis = 3;
    m.update();
    TEST_ASSERT_EQUAL_HEX8(0x60, mock_mcp::latchA & 0xF0);
    TEST_ASSERT_EQUAL_HEX8(HALF_STEP_SEQ[1], mock_mcp::latchA & 0x0F);
}

void test_stop_all_stops_stepper() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    m.moveBy(100);
    m.stopAll();
    TEST_ASSERT_FALSE(m.isStepperMoving());
}

// ── Barrier phase transitions ─────────────────────────────────────────────────
// BARRIER_MOVE_MS=1200, BARRIER_STAGGER_MS=200.

void test_barrier_idle_initially() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    TEST_ASSERT_FALSE(m.isBarrierMoving());
}

void test_barrier_moving_after_set_barriers() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    m.setBarriers(false);  // lower barriers
    TEST_ASSERT_TRUE(m.isBarrierMoving());
    // Left servo should have been commanded to closed angle (90°)
    TEST_ASSERT_EQUAL(PCA_CH_SERVO_LEFT,        mock_pca::lastServo.ch);
    TEST_ASSERT_EQUAL(bridge::BridgeMotion::L_SERVO_CLOSED, mock_pca::lastServo.degrees);
}

void test_barrier_left_completes_after_move_ms() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    m.setBarriers(false);
    custom_mock_millis = bridge::BridgeMotion::BARRIER_MOVE_MS;
    m.update();  // left done → setFullOff(LEFT), enter WaitingBetween
    TEST_ASSERT_EQUAL(PCA_CH_SERVO_LEFT, mock_pca::lastFullOff);
    TEST_ASSERT_TRUE(m.isBarrierMoving());  // still moving (right not yet started)
}

void test_barrier_right_starts_after_stagger() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    m.setBarriers(false);
    custom_mock_millis = bridge::BridgeMotion::BARRIER_MOVE_MS;
    m.update();  // left done
    custom_mock_millis += bridge::BridgeMotion::BARRIER_STAGGER_MS;
    m.update();  // right starts
    TEST_ASSERT_EQUAL(PCA_CH_SERVO_RIGHT, mock_pca::lastServo.ch);
    TEST_ASSERT_EQUAL(bridge::BridgeMotion::R_SERVO_CLOSED, mock_pca::lastServo.degrees);
}

void test_barrier_completes_after_full_sequence() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    m.setBarriers(false);
    custom_mock_millis = bridge::BridgeMotion::BARRIER_MOVE_MS;
    m.update();
    custom_mock_millis += bridge::BridgeMotion::BARRIER_STAGGER_MS;
    m.update();
    custom_mock_millis += bridge::BridgeMotion::BARRIER_MOVE_MS;
    m.update();  // right done → full sequence complete
    TEST_ASSERT_FALSE(m.isBarrierMoving());
}

void test_stepper_blocked_while_barrier_moving() {
    bridge::BridgeMotion m(mcp, pca);
    m.begin();
    m.setBarriers(false);
    m.moveBy(10);
    custom_mock_millis = 3;
    m.update();
    // Barrier still moving → stepper must not have stepped
    TEST_ASSERT_EQUAL_HEX8(0x00, mock_mcp::latchA & 0x0F);
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_begin_clears_stepper_coils);
    RUN_TEST(test_stepper_not_moving_initially);
    RUN_TEST(test_stepper_moving_after_move_by);
    RUN_TEST(test_stepper_advances_one_step_after_delay);
    RUN_TEST(test_stepper_no_step_before_delay);
    RUN_TEST(test_stepper_direction_forward_cycles_sequence);
    RUN_TEST(test_stepper_direction_backward);
    RUN_TEST(test_stepper_upper_nibble_preserved);
    RUN_TEST(test_stop_all_stops_stepper);
    RUN_TEST(test_barrier_idle_initially);
    RUN_TEST(test_barrier_moving_after_set_barriers);
    RUN_TEST(test_barrier_left_completes_after_move_ms);
    RUN_TEST(test_barrier_right_starts_after_stagger);
    RUN_TEST(test_barrier_completes_after_full_sequence);
    RUN_TEST(test_stepper_blocked_while_barrier_moving);
    return UNITY_END();
}
