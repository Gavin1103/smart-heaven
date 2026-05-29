// Tests RailwaySensors: the non-blocking HC-SR04 state machine. Echo pulses are
// injected by toggling mock_gpio::in[echoPin] and advancing custom_mock_micros
// across update() calls; the per-approach debounce requires two near cycles.

#include <unity.h>
#include "stubs/Arduino.h"
#include "RailwaySensors.h"

uint32_t custom_mock_millis = 0;
uint32_t custom_mock_micros = 0;
MockSerial Serial;

using railway::RailwaySensors;

void setUp() {
    custom_mock_millis = 0;
    custom_mock_micros = 0;
    mock_gpio::reset();
}

void tearDown() {}

// Drive one full sonar cycle on a given echo pin: trigger → echo HIGH → echo
// LOW. pulseUs sets the measured echo width (→ distance). millis is advanced
// one sonar period each call so the trigger window opens.
static void run_cycle(RailwaySensors& s, int echoPin, uint32_t pulseUs) {
    custom_mock_millis += 60;                  // reach the next trigger window
    mock_gpio::in[echoPin] = LOW;
    s.update();                                // fire trigger (→ WaitEchoHigh)
    custom_mock_micros += 50;
    mock_gpio::in[echoPin] = HIGH;
    s.update();                                // echo rising (→ WaitEchoLow)
    custom_mock_micros += pulseUs;
    mock_gpio::in[echoPin] = LOW;
    s.update();                                // echo falling → sample registered
}

// distMm = pulseUs * 343 / 2000.  NEAR_US ≈ 85 mm (< 150 detect threshold),
// FAR_US ≈ 343 mm (> threshold).
static constexpr uint32_t NEAR_US = 500;
static constexpr uint32_t FAR_US  = 2000;

// ── nothing detected on a fresh sensor ───────────────────────────────────────
void test_idle_no_detection() {
    RailwaySensors s;
    s.begin();
    s.update();
    TEST_ASSERT_FALSE(s.isTrainDetected());
}

// ── one near cycle is not enough (debounce = 2) ──────────────────────────────
void test_single_near_cycle_insufficient() {
    RailwaySensors s;
    s.begin();
    run_cycle(s, RAIL_SONAR_A_ECHO_PIN, NEAR_US);
    TEST_ASSERT_FALSE(s.isTrainDetectedA());
}

// ── two consecutive near cycles confirm a train on approach A ─────────────────
void test_two_near_cycles_detect_A() {
    RailwaySensors s;
    s.begin();
    run_cycle(s, RAIL_SONAR_A_ECHO_PIN, NEAR_US);
    run_cycle(s, RAIL_SONAR_A_ECHO_PIN, NEAR_US);
    TEST_ASSERT_TRUE(s.isTrainDetectedA());
    TEST_ASSERT_TRUE(s.isTrainDetected());
}

// ── distance is computed from the echo pulse width ───────────────────────────
void test_distance_calculation() {
    RailwaySensors s;
    s.begin();
    run_cycle(s, RAIL_SONAR_A_ECHO_PIN, NEAR_US);
    // 500 µs * 343 / 2000 = 85 mm
    TEST_ASSERT_EQUAL_UINT32(85, s.getDistanceAMm());
}

// ── a far reading clears a previously confirmed detection ────────────────────
void test_far_reading_clears_detection() {
    RailwaySensors s;
    s.begin();
    run_cycle(s, RAIL_SONAR_A_ECHO_PIN, NEAR_US);
    run_cycle(s, RAIL_SONAR_A_ECHO_PIN, NEAR_US);
    TEST_ASSERT_TRUE(s.isTrainDetectedA());

    run_cycle(s, RAIL_SONAR_A_ECHO_PIN, FAR_US);  // train passed / out of range
    TEST_ASSERT_FALSE(s.isTrainDetectedA());
}

// ── the two approaches are independent; B alone still trips isTrainDetected ──
void test_approach_B_independent() {
    RailwaySensors s;
    s.begin();
    run_cycle(s, RAIL_SONAR_B_ECHO_PIN, NEAR_US);
    run_cycle(s, RAIL_SONAR_B_ECHO_PIN, NEAR_US);
    TEST_ASSERT_TRUE(s.isTrainDetectedB());
    TEST_ASSERT_FALSE(s.isTrainDetectedA());
    TEST_ASSERT_TRUE(s.isTrainDetected());
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_idle_no_detection);
    RUN_TEST(test_single_near_cycle_insufficient);
    RUN_TEST(test_two_near_cycles_detect_A);
    RUN_TEST(test_distance_calculation);
    RUN_TEST(test_far_reading_clears_detection);
    RUN_TEST(test_approach_B_independent);
    return UNITY_END();
}
