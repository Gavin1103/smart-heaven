#include "RailwayMotion.h"

namespace railway {

bool RailwayMotion::begin() {
    // Configure the shared 50 Hz LEDC timers for both servo channels.
    ledcSetup(LEDC_CH_LEFT,  LEDC_FREQ_HZ, LEDC_RES_BITS);
    ledcSetup(LEDC_CH_RIGHT, LEDC_FREQ_HZ, LEDC_RES_BITS);

    // Park both arms open at startup — one at a time so we never energize both
    // servos together (power budget). This is the only place we block.
    _parkArm(LEDC_CH_LEFT,  RAIL_SERVO_LEFT_PIN,  BARRIER_OPEN_ANGLE);
    _parkArm(LEDC_CH_RIGHT, RAIL_SERVO_RIGHT_PIN, BARRIER_OPEN_ANGLE);

    _angle      = BARRIER_OPEN_ANGLE;
    _target     = BARRIER_OPEN_ANGLE;
    _leftRest   = BARRIER_OPEN_ANGLE;
    _rightRest  = BARRIER_OPEN_ANGLE;
    _targetOpen = true;
    _position   = BarrierPosition::Open;
    _phase      = Phase::Idle;
    return true;
}

void RailwayMotion::setBarriers(bool open) {
    if (_phase == Phase::Idle &&
        _position == (open ? BarrierPosition::Open : BarrierPosition::Closed)) {
        return;  // already there — nothing to do
    }
    _targetOpen = open;
    // Always start with the LEFT arm; the right follows once the left is seated.
    _detachRight();            // make sure the right is released while the left moves
    _attachLeft();
    _angle      = _leftRest;   // begin sweeping the left from where it last settled
    _target     = open ? BARRIER_OPEN_ANGLE : LEFT_CLOSED_ANGLE;
    _phase      = Phase::SweepLeft;
    _lastStepMs = millis();
}

void RailwayMotion::update() {
    if (_phase == Phase::Idle) return;

    if (millis() - _lastStepMs < SERVO_STEP_MS) return;
    _lastStepMs = millis();

    if (_angle < _target)      _angle++;
    else if (_angle > _target) _angle--;

    if (_phase == Phase::SweepLeft) {
        _writeLeft(_angle);
        if (_angle == _target) {
            // Left seated — release it, then hand off to the right arm so only
            // one servo is ever energized. The right closes to its OWN angle.
            _leftRest = _target;
            _detachLeft();
            _attachRight();
            _angle  = _rightRest;         // right still sits where it last settled
            _target = _targetOpen ? BARRIER_OPEN_ANGLE : RIGHT_CLOSED_ANGLE;
            _phase  = Phase::SweepRight;
        }
    } else {  // Phase::SweepRight
        _writeRight(_angle);
        if (_angle == _target) {
            _detachRight();
            _rightRest = _target;
            _position  = _targetOpen ? BarrierPosition::Open : BarrierPosition::Closed;
            _phase     = Phase::Idle;
        }
    }
}

void RailwayMotion::_parkArm(int channel, int pin, int deg) {
    ledcAttachPin(pin, channel);
    int a = deg;
    ledcWrite(channel, _angleToDuty(a));
    delay(600);              // give the arm time to travel before releasing
    ledcDetachPin(pin);
}

void RailwayMotion::_attachLeft() {
    if (_leftAttached) return;
    ledcAttachPin(RAIL_SERVO_LEFT_PIN, LEDC_CH_LEFT);
    _leftAttached = true;
}
void RailwayMotion::_detachLeft() {
    if (!_leftAttached) return;
    ledcDetachPin(RAIL_SERVO_LEFT_PIN);
    _leftAttached = false;
}
void RailwayMotion::_attachRight() {
    if (_rightAttached) return;
    ledcAttachPin(RAIL_SERVO_RIGHT_PIN, LEDC_CH_RIGHT);
    _rightAttached = true;
}
void RailwayMotion::_detachRight() {
    if (!_rightAttached) return;
    ledcDetachPin(RAIL_SERVO_RIGHT_PIN);
    _rightAttached = false;
}

void RailwayMotion::_writeLeft(int deg)  { ledcWrite(LEDC_CH_LEFT,  _angleToDuty(deg)); }
void RailwayMotion::_writeRight(int deg) { ledcWrite(LEDC_CH_RIGHT, _angleToDuty(deg)); }

uint32_t RailwayMotion::_angleToDuty(int deg) {
    if (deg < 0)   deg = 0;
    if (deg > 180) deg = 180;
    float pulseUs = PULSE_MIN_US +
                    (static_cast<float>(deg) / 180.0f) * (PULSE_MAX_US - PULSE_MIN_US);
    float maxDuty = static_cast<float>((1UL << LEDC_RES_BITS) - 1);
    return static_cast<uint32_t>((pulseUs / static_cast<float>(FRAME_US)) * maxDuty + 0.5f);
}

} // namespace railway
