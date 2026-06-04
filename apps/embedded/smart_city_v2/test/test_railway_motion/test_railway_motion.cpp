// Tests RailwayMotion: the two barrier servos sweep non-blockingly between the
// open (180°) and closed (0°) angles, and detach once seated. Per the board's
// power budget only ONE servo is energized at a time — the LEFT arm sweeps to
// target first, then the RIGHT. Motion is inspected via the LEDC mock
// (mock_ledc::angleOfPin / pinAttached).

#include <unity.h>
#include "stubs/Arduino.h"
#include "RailwayMotion.h"

uint32_t custom_mock_millis = 0;
uint32_t custom_mock_micros = 0;
MockSerial Serial;

using railway::RailwayMotion;
using railway::BarrierPosition;

static int leftAngle()  { return mock_ledc::angleOfPin(RAIL_SERVO_LEFT_PIN); }
static int rightAngle() { return mock_ledc::angleOfPin(RAIL_SERVO_RIGHT_PIN); }

void setUp() {
    custom_mock_millis = 0;
    custom_mock_micros = 0;
    mock_gpio::reset();
    mock_ledc::reset();
}

void tearDown() {}

// Advance time and tick the motion FSM until it stops moving (or a step cap).
// A full cycle is ~360 steps (180° per arm, one arm at a time).
static void run_until_idle(RailwayMotion& m, int maxSteps = 500) {
    for (int i = 0; i < maxSteps && m.isMoving(); ++i) {
        custom_mock_millis += RailwayMotion::SERVO_STEP_MS;
        m.update();
    }
}

// ── begin() parks both arms open and detached ────────────────────────────────
void test_begin_parks_open() {
    RailwayMotion m;
    m.begin();
    TEST_ASSERT_FALSE(m.isMoving());
    TEST_ASSERT_EQUAL(RailwayMotion::BARRIER_OPEN_ANGLE, m.commandedAngle());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE, leftAngle());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE, rightAngle());
    // Startup parks one arm at a time, releasing each — nothing held at idle.
    TEST_ASSERT_FALSE(mock_ledc::pinAttached[RAIL_SERVO_LEFT_PIN]);
    TEST_ASSERT_FALSE(mock_ledc::pinAttached[RAIL_SERVO_RIGHT_PIN]);
}

// ── closing sweeps both servos to the closed angle, then detaches ────────────
void test_close_sweeps_to_closed_and_detaches() {
    RailwayMotion m;
    m.begin();
    m.setBarriers(false);
    TEST_ASSERT_TRUE(m.isMoving());

    run_until_idle(m);

    TEST_ASSERT_FALSE(m.isMoving());
    // Right is the last arm to seat, so commandedAngle reports the right's angle.
    TEST_ASSERT_EQUAL(RailwayMotion::RIGHT_CLOSED_ANGLE, m.commandedAngle());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::LEFT_CLOSED_ANGLE,  leftAngle());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::RIGHT_CLOSED_ANGLE, rightAngle());
    TEST_ASSERT_EQUAL(BarrierPosition::Closed, m.position());
    // Holding current released once seated.
    TEST_ASSERT_FALSE(mock_ledc::pinAttached[RAIL_SERVO_LEFT_PIN]);
    TEST_ASSERT_FALSE(mock_ledc::pinAttached[RAIL_SERVO_RIGHT_PIN]);
}

// ── only ONE servo is energized at a time during a sweep ─────────────────────
void test_one_servo_at_a_time() {
    RailwayMotion m;
    m.begin();
    m.setBarriers(false);

    // The left arm moves first; the right must stay detached until the left is
    // seated. Check the attach invariant on every step of the whole cycle.
    for (int i = 0; i < 500 && m.isMoving(); ++i) {
        bool both = mock_ledc::pinAttached[RAIL_SERVO_LEFT_PIN] &&
                    mock_ledc::pinAttached[RAIL_SERVO_RIGHT_PIN];
        TEST_ASSERT_FALSE(both);
        custom_mock_millis += RailwayMotion::SERVO_STEP_MS;
        m.update();
    }
    TEST_ASSERT_FALSE(m.isMoving());
}

// ── the left arm leads: it reaches closed while the right is still open ──────
void test_left_leads_right_follows() {
    RailwayMotion m;
    m.begin();
    m.setBarriers(false);

    // Step through the LEFT arm's sweep (180 steps). The right shouldn't have
    // moved off the open angle yet.
    for (int i = 0; i < 180; ++i) {
        custom_mock_millis += RailwayMotion::SERVO_STEP_MS;
        m.update();
    }
    TEST_ASSERT_EQUAL_INT(RailwayMotion::LEFT_CLOSED_ANGLE, leftAngle());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE, rightAngle());
    TEST_ASSERT_TRUE(m.isMoving());  // right arm still to go
}

// ── the sweep is gradual, not instantaneous ──────────────────────────────────
void test_sweep_is_gradual() {
    RailwayMotion m;
    m.begin();
    m.setBarriers(false);

    // One step only — left arm moves one degree down from open toward closed.
    custom_mock_millis += RailwayMotion::SERVO_STEP_MS;
    m.update();
    TEST_ASSERT_TRUE(m.isMoving());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE - 1, m.commandedAngle());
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

// ── re-opening sweeps back and re-attaches the left arm during motion ─────────
void test_reopen_sweeps_back() {
    RailwayMotion m;
    m.begin();
    m.setBarriers(false);
    run_until_idle(m);
    TEST_ASSERT_EQUAL(RailwayMotion::RIGHT_CLOSED_ANGLE, m.commandedAngle());

    m.setBarriers(true);
    TEST_ASSERT_TRUE(m.isMoving());
    TEST_ASSERT_TRUE(mock_ledc::pinAttached[RAIL_SERVO_LEFT_PIN]);   // left re-attached
    TEST_ASSERT_FALSE(mock_ledc::pinAttached[RAIL_SERVO_RIGHT_PIN]); // right still released
    run_until_idle(m);

    TEST_ASSERT_EQUAL(RailwayMotion::BARRIER_OPEN_ANGLE, m.commandedAngle());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE, leftAngle());
    TEST_ASSERT_EQUAL_INT(RailwayMotion::BARRIER_OPEN_ANGLE, rightAngle());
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
    RUN_TEST(test_one_servo_at_a_time);
    RUN_TEST(test_left_leads_right_follows);
    RUN_TEST(test_sweep_is_gradual);
    RUN_TEST(test_step_respects_interval);
    RUN_TEST(test_reopen_sweeps_back);
    RUN_TEST(test_redundant_command_is_noop);
    return UNITY_END();
}
