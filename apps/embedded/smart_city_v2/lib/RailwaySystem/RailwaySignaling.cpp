#include "RailwaySignaling.h"

namespace railway {

bool RailwaySignaling::begin() {
    pinMode(RAIL_LED_RED_LEFT_PIN,    OUTPUT);
    pinMode(RAIL_LED_GREEN_LEFT_PIN,  OUTPUT);
    pinMode(RAIL_LED_RED_RIGHT_PIN,   OUTPUT);
    pinMode(RAIL_LED_GREEN_RIGHT_PIN, OUTPUT);
    setIdle();
    return true;
}

void RailwaySignaling::update() {
    // LED state is purely level-driven; the controller owns the flash cadence
    // and calls setWarning() with the current phase. Nothing to do per tick.
}

void RailwaySignaling::setIdle() {
    _red   = false;
    _green = true;
    _apply();
}

void RailwaySignaling::setWarning(bool flashOn) {
    _red   = flashOn;
    _green = false;
    _apply();
}

void RailwaySignaling::setStop() {
    _red   = true;
    _green = false;
    _apply();
}

void RailwaySignaling::allOff() {
    _red   = false;
    _green = false;
    _apply();
}

void RailwaySignaling::_apply() {
    digitalWrite(RAIL_LED_RED_LEFT_PIN,    _red   ? HIGH : LOW);
    digitalWrite(RAIL_LED_RED_RIGHT_PIN,   _red   ? HIGH : LOW);
    digitalWrite(RAIL_LED_GREEN_LEFT_PIN,  _green ? HIGH : LOW);
    digitalWrite(RAIL_LED_GREEN_RIGHT_PIN, _green ? HIGH : LOW);
}

} // namespace railway
