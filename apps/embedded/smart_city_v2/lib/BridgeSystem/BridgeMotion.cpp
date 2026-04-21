#include "BridgeMotion.h"

namespace bridge {

// ---------------------------------------------------------------------------
// Half-step sequence for 28BYJ-48
// 8 phases, each column is {IN1, IN2, IN3, IN4}.
// Translated from the [bool; 4] arrays applied by StepperTrait::apply_step()
// in legacy/bridge/src/stepper.rs.
// ---------------------------------------------------------------------------
const bool BridgeMotion::HALF_STEP_SEQ[8][4] = {
    {1, 0, 0, 0},
    {1, 1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 1, 0},
    {0, 0, 1, 1},
    {0, 0, 0, 1},
    {1, 0, 0, 1},
};

// ---------------------------------------------------------------------------
// Public
// ---------------------------------------------------------------------------

bool BridgeMotion::begin() {
    // Stepper coil pins — all low (de-energised) on startup.
    pinMode(PIN_IN1, OUTPUT);
    pinMode(PIN_IN2, OUTPUT);
    pinMode(PIN_IN3, OUTPUT);
    pinMode(PIN_IN4, OUTPUT);
    _stopStepper();

    // Leave barrier position as Unknown; setBarriers() will move them on first command
    // regardless of starting position (mirrors BarrierPosition::Unknown in servo_barrier.rs).
    _barrierPos   = BarrierPosition::Unknown;
    _barrierPhase = BarrierPhase::Idle;

    return true;
}

void BridgeMotion::update() {
    // -----------------------------------------------------------------------
    // Barrier state machine — translated from the async open()/close() logic
    // in BarrierPairTrait (servo_barrier.rs) into a millis()-driven FSM.
    // -----------------------------------------------------------------------
    unsigned long now = millis();

    switch (_barrierPhase) {
        case BarrierPhase::Idle:
            break;

        case BarrierPhase::MovingLeft:
            // Wait for left servo to complete its travel, then detach to cut PWM
            // (mirrors left.stop() → set_duty(0) in servo_barrier.rs).
            if (now - _barrierTimer >= BARRIER_MOVE_MS) {
                _servoLeft.detach();
                _barrierTimer = now;
                _barrierPhase = BarrierPhase::WaitingBetween;
            }
            break;

        case BarrierPhase::WaitingBetween:
            // Stagger gap between the two servos to prevent inrush current overlap
            // (mirrors Timer::after(Duration::from_millis(200)).await in servo_barrier.rs).
            if (now - _barrierTimer >= BARRIER_STAGGER_MS) {
                _servoRight.attach(PIN_SERVO_RIGHT);
                _servoRight.write(_barrierTarget ? SERVO_OPEN_DEG : SERVO_CLOSED_DEG);
                _barrierTimer = now;
                _barrierPhase = BarrierPhase::MovingRight;
            }
            break;

        case BarrierPhase::MovingRight:
            // Wait for right servo to complete its travel, then detach.
            if (now - _barrierTimer >= BARRIER_MOVE_MS) {
                _servoRight.detach();
                _barrierPos   = _barrierTarget ? BarrierPosition::Open : BarrierPosition::Closed;
                _barrierPhase = BarrierPhase::Idle;
            }
            break;
    }

    // -----------------------------------------------------------------------
    // Stepper — mutual exclusion with barriers (power guard).
    // The 5V rail cannot handle simultaneous servo inrush and stepper current.
    // Matches the "Mutual Exclusion" rule in docs/features/bridge/power_analysis.md.
    // -----------------------------------------------------------------------
    if (_barrierPhase != BarrierPhase::Idle) {
        return;
    }

    if (_stepperRemaining <= 0) {
        return;
    }

    if (now - _stepperLastMs >= STEPPER_STEP_MS) {
        _stepperLastMs = now;

        // Advance or reverse through the 8-phase half-step sequence.
        if (_stepperDir > 0) {
            _stepperIdx = (_stepperIdx + 1) % 8;
        } else {
            _stepperIdx = (_stepperIdx + 7) % 8;  // Equivalent to (_stepperIdx - 1) mod 8
        }

        _applyStepperPattern(_stepperIdx);
        _stepperRemaining--;

        if (_stepperRemaining == 0) {
            // De-energise coils when movement is complete (mirrors StepperTrait::stop()
            // calling apply_step(&[false, false, false, false]) in stepper.rs).
            _stopStepper();
        }
    }
}

void BridgeMotion::moveBy(int steps) {
    if (steps == 0) return;
    _stepperDir       = (steps > 0) ? 1 : -1;
    _stepperRemaining = (steps > 0) ? steps : -steps;
    _stepperLastMs    = millis();
}

void BridgeMotion::setBarriers(bool open) {
    // Guard: ignore if already moving.
    if (_barrierPhase != BarrierPhase::Idle) {
        return;
    }

    // Guard: skip if already in the requested position
    // (mirrors the BarrierPosition check at the top of open()/close() in servo_barrier.rs).
    BarrierPosition target = open ? BarrierPosition::Open : BarrierPosition::Closed;
    if (_barrierPos == target) {
        return;
    }

    _barrierTarget = open;

    // Activate left servo immediately — right servo follows after the stagger.
    _servoLeft.attach(PIN_SERVO_LEFT);
    _servoLeft.write(open ? SERVO_OPEN_DEG : SERVO_CLOSED_DEG);
    _barrierTimer = millis();
    _barrierPhase = BarrierPhase::MovingLeft;
}

void BridgeMotion::stopAll() {
    // Stop stepper and de-energise coils.
    _stepperRemaining = 0;
    _stopStepper();

    // Detach both servos immediately (mirrors BarrierPairTrait::stop() in servo_barrier.rs).
    if (_servoLeft.attached())  _servoLeft.detach();
    if (_servoRight.attached()) _servoRight.detach();

    _barrierPhase = BarrierPhase::Idle;
}

// ---------------------------------------------------------------------------
// Private
// ---------------------------------------------------------------------------

void BridgeMotion::_applyStepperPattern(uint8_t idx) {
    digitalWrite(PIN_IN1, HALF_STEP_SEQ[idx][0] ? HIGH : LOW);
    digitalWrite(PIN_IN2, HALF_STEP_SEQ[idx][1] ? HIGH : LOW);
    digitalWrite(PIN_IN3, HALF_STEP_SEQ[idx][2] ? HIGH : LOW);
    digitalWrite(PIN_IN4, HALF_STEP_SEQ[idx][3] ? HIGH : LOW);
}

void BridgeMotion::_stopStepper() {
    // De-energise all coils — mirrors apply_step(&[false, false, false, false]) in stepper.rs.
    digitalWrite(PIN_IN1, LOW);
    digitalWrite(PIN_IN2, LOW);
    digitalWrite(PIN_IN3, LOW);
    digitalWrite(PIN_IN4, LOW);
}

} // namespace bridge
