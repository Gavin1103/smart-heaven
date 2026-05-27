// Tests RailwayMotion: the two barrier servos sweep non-blockingly between the
// open (0°) and closed (90°) angles, and detach once seated. Servo angles are
// inspected via mock_servo::angle[] / attached[].

#include <unity.h>
#include "stubs/Arduino.h"
#include "RailwayMotion.h"

uint32_t custom_mock_millis = 0;
uint32_t custom_mock_micros = 0;
MockSerial Serial;

using railway::RailwayMotion;
using railway::BarrierPosition;

void setUp() {
    custom_mock_millis = 0;
    custom_mock_micros = 0;
    mock_gpio::reset();
    mock_servo::reset();
}

void tearDown() {}

// Advance time and tick the motion FSM until it stops moving (or a step cap).
static void run_until_idle(RailwayMotion& m, int maxSteps = 400) {
    for (int i = 0; i < maxSteps && m.isMoving(); ++i) {
        custom_mock_millis += RailwayMotion::SERVO_STEP_MS;
        m.update();
    }
}

// ── begin() parks both arms open and attached ────────────────────────────────
void test_begin_parks_open() {
    RailwayMotion m;
    m.begin();
    TEST_ASSERT_FALSE(m.isMoving());
    TEST_ASSERT_EQUAL(RailwayMotion::BARRIER_OPEN_ANGLE, m.commandedAngle());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE,
                          mock_servo::angle[RAIL_SERVO_LEFT_PIN]);
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE,
                          mock_servo::angle[RAIL_SERVO_RIGHT_PIN]);
}

// ── closing sweeps both servos to the closed angle, then detaches ────────────
void test_close_sweeps_to_closed_and_detaches() {
    RailwayMotion m;
    m.begin();
    m.setBarriers(false);
    TEST_ASSERT_TRUE(m.isMoving());

    run_until_idle(m);

    TEST_ASSERT_FALSE(m.isMoving());
    TEST_ASSERT_EQUAL(RailwayMotion::BARRIER_CLOSED_ANGLE, m.commandedAngle());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_CLOSED_ANGLE,
                          mock_servo::angle[RAIL_SERVO_LEFT_PIN]);
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_CLOSED_ANGLE,
                          mock_servo::angle[RAIL_SERVO_RIGHT_PIN]);
    TEST_ASSERT_EQUAL(BarrierPosition::Closed, m.position());
    // Holding current released once seated.
    TEST_ASSERT_FALSE(mock_servo::attached[RAIL_SERVO_LEFT_PIN]);
    TEST_ASSERT_FALSE(mock_servo::attached[RAIL_SERVO_RIGHT_PIN]);
}

// ── the sweep is gradual, not instantaneous ──────────────────────────────────
void test_sweep_is_gradual() {
    RailwayMotion m;
    m.begin();
    m.setBarriers(false);

    // One step only.
    custom_mock_millis += RailwayMotion::SERVO_STEP_MS;
    m.update();
    TEST_ASSERT_TRUE(m.isMoving());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE + 1, m.commandedAngle());
}

// ── a step does not advance before SERVO_STEP_MS has elapsed ──────────────────
void test_step_respects_interval() {
    RailwayMotion m;
    m.begin();
    m.setBarriers(false);

    custom_mock_millis += RailwayMotion::SERVO_STEP_MS - 1;  // not enough
    m.update();
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE, m.commandedAngle());
}

// ── re-opening sweeps back and re-attaches during motion ─────────────────────
void test_reopen_sweeps_back() {
    RailwayMotion m;
    m.begin();
    m.setBarriers(false);
    run_until_idle(m);
    TEST_ASSERT_EQUAL(RailwayMotion::BARRIER_CLOSED_ANGLE, m.commandedAngle());

    m.setBarriers(true);
    TEST_ASSERT_TRUE(m.isMoving());
    TEST_ASSERT_TRUE(mock_servo::attached[RAIL_SERVO_LEFT_PIN]);  // re-attached
    run_until_idle(m);

    TEST_ASSERT_EQUAL(RailwayMotion::BARRIER_OPEN_ANGLE, m.commandedAngle());
    TEST_ASSERT_EQUAL(BarrierPosition::Open, m.position());
}

// ── commanding the position it is already in is a no-op ──────────────────────
void test_redundant_command_is_noop() {
    RailwayMotion m;
    m.begin();                 // already open + idle
    m.setBarriers(true);
    TEST_ASSERT_FALSE(m.isMoving());
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_begin_parks_open);
    RUN_TEST(test_close_sweeps_to_closed_and_detaches);
    RUN_TEST(test_sweep_is_gradual);
    RUN_TEST(test_step_respects_interval);
    RUN_TEST(test_reopen_sweeps_back);
    RUN_TEST(test_redundant_command_is_noop);
    return UNITY_END();
}
