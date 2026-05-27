// Tests RailwaySignaling: the four crossing LEDs (red+green per side) are
// driven over direct GPIO. Output pins are inspected via mock_gpio::out[].

#include <unity.h>
#include "stubs/Arduino.h"
#include "RailwaySignaling.h"

uint32_t custom_mock_millis = 0;
uint32_t custom_mock_micros = 0;
MockSerial Serial;

void setUp() {
    custom_mock_millis = 0;
    custom_mock_micros = 0;
    mock_gpio::reset();
}

void tearDown() {}

// ── helpers ─────────────────────────────────────────────────────────────────
static bool reds_on() {
    return mock_gpio::out[RAIL_LED_RED_LEFT_PIN]  == HIGH &&
           mock_gpio::out[RAIL_LED_RED_RIGHT_PIN] == HIGH;
}
static bool reds_off() {
    return mock_gpio::out[RAIL_LED_RED_LEFT_PIN]  == LOW &&
           mock_gpio::out[RAIL_LED_RED_RIGHT_PIN] == LOW;
}
static bool greens_on() {
    return mock_gpio::out[RAIL_LED_GREEN_LEFT_PIN]  == HIGH &&
           mock_gpio::out[RAIL_LED_GREEN_RIGHT_PIN] == HIGH;
}
static bool greens_off() {
    return mock_gpio::out[RAIL_LED_GREEN_LEFT_PIN]  == LOW &&
           mock_gpio::out[RAIL_LED_GREEN_RIGHT_PIN] == LOW;
}

// ── begin() lands in the idle (safe-to-cross) aspect ─────────────────────────
void test_begin_shows_idle_greens() {
    railway::RailwaySignaling s;
    s.begin();
    TEST_ASSERT_TRUE(greens_on());
    TEST_ASSERT_TRUE(reds_off());
    TEST_ASSERT_TRUE(s.greenOn());
    TEST_ASSERT_FALSE(s.redOn());
}

// ── setStop() drops greens, raises reds (barriers down) ──────────────────────
void test_set_stop_reds_only() {
    railway::RailwaySignaling s;
    s.begin();
    s.setStop();
    TEST_ASSERT_TRUE(reds_on());
    TEST_ASSERT_TRUE(greens_off());
}

// ── setWarning() flashes the reds; greens always off during a warning ────────
void test_set_warning_flash_phases() {
    railway::RailwaySignaling s;
    s.begin();
    s.setWarning(true);
    TEST_ASSERT_TRUE(reds_on());
    TEST_ASSERT_TRUE(greens_off());
    s.setWarning(false);
    TEST_ASSERT_TRUE(reds_off());
    TEST_ASSERT_TRUE(greens_off());
}

// ── both sides always mirror each other ──────────────────────────────────────
void test_both_sides_mirror() {
    railway::RailwaySignaling s;
    s.begin();
    s.setStop();
    TEST_ASSERT_EQUAL(mock_gpio::out[RAIL_LED_RED_LEFT_PIN],
                      mock_gpio::out[RAIL_LED_RED_RIGHT_PIN]);
    TEST_ASSERT_EQUAL(mock_gpio::out[RAIL_LED_GREEN_LEFT_PIN],
                      mock_gpio::out[RAIL_LED_GREEN_RIGHT_PIN]);
}

// ── allOff() clears everything ────────────────────────────────────────────────
void test_all_off() {
    railway::RailwaySignaling s;
    s.begin();
    s.allOff();
    TEST_ASSERT_TRUE(reds_off());
    TEST_ASSERT_TRUE(greens_off());
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_begin_shows_idle_greens);
    RUN_TEST(test_set_stop_reds_only);
    RUN_TEST(test_set_warning_flash_phases);
    RUN_TEST(test_both_sides_mirror);
    RUN_TEST(test_all_off);
    return UNITY_END();
}
