// Tests the RailwayController FSM end-to-end. Train presence is injected by
// running sonar echo cycles through update(); timer-driven transitions are
// exercised by advancing custom_mock_millis between ticks. Transitions are
// observed via the telemetry stub's log.

#include <unity.h>
#include <string.h>
#include "stubs/Arduino.h"
#include "RailwayController.h"

uint32_t custom_mock_millis = 0;
uint32_t custom_mock_micros = 0;
MockSerial Serial;

using railway::RailwayController;

void setUp() {
    custom_mock_millis = 0;
    custom_mock_micros = 0;
    mock_gpio::reset();
    mock_ledc::reset();
}

void tearDown() {}

// ── helpers ──────────────────────────────────────────────────────────────────

static const char* lastTo(telemetry::TelemetryManager& t) {
    return t.log.back().toState;
}

// Boot the controller into Idle (greens on, barriers up).
// After this: log[0] Startup→Startup, log[1] Startup→Idle (StartupValidated).
static RailwayController* boot_to_idle(telemetry::TelemetryManager& t) {
    auto* c = new RailwayController(0x40, &t);
    c->begin();   // transitionTo(Startup)
    c->update();  // Startup → Idle
    return c;
}

// Run one full sonar cycle on approach A: trigger → echo HIGH → echo LOW.
// near=true reports ~85 mm (< detect threshold), false reports ~343 mm.
static void feed_train(RailwayController* c, bool near) {
    uint32_t pulse = near ? 500u : 2000u;
    custom_mock_millis += 60;
    mock_gpio::in[RAIL_SONAR_A_ECHO_PIN] = LOW;
    c->update();
    custom_mock_micros += 50;
    mock_gpio::in[RAIL_SONAR_A_ECHO_PIN] = HIGH;
    c->update();
    custom_mock_micros += pulse;
    mock_gpio::in[RAIL_SONAR_A_ECHO_PIN] = LOW;
    c->update();
}

// Tick (advancing only millis, which freezes sonar sampling) until the latest
// logged transition lands on `target`, or a step cap is hit.
static bool pump_until_state(RailwayController* c, telemetry::TelemetryManager& t,
                             const char* target, int cap = 600) {
    for (int i = 0; i < cap; ++i) {
        if (strcmp(lastTo(t), target) == 0) return true;
        custom_mock_millis += 10;
        c->update();
    }
    return strcmp(lastTo(t), target) == 0;
}

// ── Startup → Idle ────────────────────────────────────────────────────────────
void test_startup_transitions_to_idle() {
    telemetry::TelemetryManager t("", "");
    auto* c = boot_to_idle(t);
    TEST_ASSERT_EQUAL(2u, t.log.size());
    TEST_ASSERT_EQUAL(telemetry::EventCode::StartupValidated, t.log[1].eventCode);
    TEST_ASSERT_EQUAL_STRING("Idle", lastTo(t));
    delete c;
}

// ── Idle → TrainApproaching once a train is confirmed (debounce = 2) ─────────
void test_train_triggers_approaching() {
    telemetry::TelemetryManager t("", "");
    auto* c = boot_to_idle(t);
    feed_train(c, true);
    TEST_ASSERT_EQUAL_STRING("Idle", lastTo(t));  // one cycle: not yet confirmed
    feed_train(c, true);
    TEST_ASSERT_EQUAL_STRING("TrainApproaching", lastTo(t));
    TEST_ASSERT_EQUAL(telemetry::EventCode::TrainDetected, t.log.back().eventCode);
    delete c;
}

// ── TrainApproaching aborts back to Idle if the train clears before confirm ──
void test_approaching_aborts_on_false_alarm() {
    telemetry::TelemetryManager t("", "");
    auto* c = boot_to_idle(t);
    feed_train(c, true);
    feed_train(c, true);
    TEST_ASSERT_EQUAL_STRING("TrainApproaching", lastTo(t));

    feed_train(c, false);  // train gone before TRAIN_CONFIRM_MS
    TEST_ASSERT_EQUAL_STRING("Idle", lastTo(t));
    TEST_ASSERT_EQUAL(telemetry::EventCode::TrainCleared, t.log.back().eventCode);
    delete c;
}

// ── TrainApproaching → Warning after the confirm window ──────────────────────
void test_approaching_to_warning_after_confirm() {
    telemetry::TelemetryManager t("", "");
    auto* c = boot_to_idle(t);
    feed_train(c, true);
    feed_train(c, true);          // → TrainApproaching, train held
    custom_mock_millis += 1000;   // TRAIN_CONFIRM_MS
    c->update();
    TEST_ASSERT_EQUAL_STRING("Warning", lastTo(t));
    delete c;
}

// ── Telemetry carries railway-specific data fields (not bridge-shaped) ───────
void test_payload_carries_train_fields() {
    telemetry::TelemetryManager t("", "");
    auto* c = boot_to_idle(t);
    feed_train(c, true);
    feed_train(c, true);                          // → TrainApproaching, payload emitted
    const telemetry::TelemetryPayload& last = t.log.back();

    TEST_ASSERT_EQUAL_STRING("railway-01", last.deviceCode);

    const telemetry::TelemetryField* train = last.data.find("trainDetected");
    TEST_ASSERT_NOT_NULL(train);
    TEST_ASSERT_EQUAL(telemetry::TelemetryField::Type::Bool, train->type);
    TEST_ASSERT_TRUE(train->value != 0);

    // No leftover bridge-shaped fields in railway telemetry.
    TEST_ASSERT_NULL(last.data.find("boatDetected"));
    TEST_ASSERT_NULL(last.data.find("reedClosed"));
    delete c;
}

// ── Full crossing cycle: Idle → … → Closed → … → Idle ────────────────────────
void test_full_close_open_cycle() {
    telemetry::TelemetryManager t("", "");
    auto* c = boot_to_idle(t);

    feed_train(c, true);
    feed_train(c, true);          // → TrainApproaching
    custom_mock_millis += 1000;
    c->update();                  // → Warning
    custom_mock_millis += 10000;  // WARNING_DURATION_MS
    c->update();                  // → Closing (barriers start lowering)

    TEST_ASSERT_TRUE(pump_until_state(c, t, "Closed"));  // servo sweep completes
    TEST_ASSERT_EQUAL(telemetry::EventCode::RailwayClosed, t.log.back().eventCode);

    feed_train(c, false);         // train passes / clears
    TEST_ASSERT_TRUE(pump_until_state(c, t, "Idle"));    // min-closed wait, then re-open
    TEST_ASSERT_EQUAL(telemetry::EventCode::RailwayOpened, t.log.back().eventCode);

    delete c;
}

// ── Servo close timeout drives Fault, then auto-recovers when track clears ───
void test_servo_close_timeout_faults_and_recovers() {
    telemetry::TelemetryManager t("", "");
    auto* c = boot_to_idle(t);

    feed_train(c, true);
    feed_train(c, true);
    custom_mock_millis += 1000;
    c->update();                  // → Warning
    custom_mock_millis += 10000;  // WARNING_DURATION_MS
    c->update();                  // → Closing

    // Jump past SERVO_TIMEOUT_MS in a single tick: motion can't finish in one
    // step, so the watchdog fires.
    custom_mock_millis += 5001;
    c->update();
    TEST_ASSERT_EQUAL_STRING("Fault", lastTo(t));
    TEST_ASSERT_EQUAL(telemetry::EventCode::FaultEntered, t.log.back().eventCode);
    TEST_ASSERT_EQUAL_STRING("ServoCloseTimeout", t.log.back().faultReason);

    // Clear the track, wait the recovery cooldown → auto re-open.
    feed_train(c, false);
    custom_mock_millis += 3000;   // FAULT_RECOVER_MS
    c->update();
    TEST_ASSERT_EQUAL_STRING("Opening", lastTo(t));
    TEST_ASSERT_EQUAL(telemetry::EventCode::FaultRecovered, t.log.back().eventCode);

    delete c;
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_startup_transitions_to_idle);
    RUN_TEST(test_train_triggers_approaching);
    RUN_TEST(test_approaching_aborts_on_false_alarm);
    RUN_TEST(test_approaching_to_warning_after_confirm);
    RUN_TEST(test_payload_carries_train_fields);
    RUN_TEST(test_full_close_open_cycle);
    RUN_TEST(test_servo_close_timeout_faults_and_recovers);
    return UNITY_END();
}
