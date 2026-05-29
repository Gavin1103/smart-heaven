#include "RailwayMotion.h"

namespace railway {

bool RailwayMotion::begin() {
    // Park both arms in the raised/open position at startup.
    _attach();
    _angle  = BARRIER_OPEN_ANGLE;
    _target = BARRIER_OPEN_ANGLE;
    _writeBoth(_angle);
    _position = BarrierPosition::Open;
    _phase    = Phase::Idle;
    return true;
}

void RailwayMotion::setBarriers(bool open) {
    int newTarget = open ? BARRIER_OPEN_ANGLE : BARRIER_CLOSED_ANGLE;
    if (newTarget == _target && _phase == Phase::Idle && _angle == newTarget) {
        return;  // already there — nothing to do
    }
    _target = newTarget;
    _attach();                 // re-attach in case we were detached while idle
    _phase      = Phase::Sweeping;
    _lastStepMs = millis();
}

void RailwayMotion::update() {
    if (_phase != Phase::Sweeping) return;

    if (millis() - _lastStepMs < SERVO_STEP_MS) return;
    _lastStepMs = millis();

    if (_angle < _target)      _angle++;
    else if (_angle > _target) _angle--;

    _writeBoth(_angle);

    if (_angle == _target) {
        _position = (_target == BARRIER_OPEN_ANGLE) ? BarrierPosition::Open
                                                    : BarrierPosition::Closed;
        _phase = Phase::Idle;
        // Release holding current now that the arms are seated.
        _left.detach();
        _right.detach();
    }
}

void RailwayMotion::_attach() {
    if (!_left.attached())  _left.attach(RAIL_SERVO_LEFT_PIN);
    if (!_right.attached()) _right.attach(RAIL_SERVO_RIGHT_PIN);
}

void RailwayMotion::_writeBoth(int deg) {
    _left.write(deg);
    _right.write(deg);
}

} // namespace railway
