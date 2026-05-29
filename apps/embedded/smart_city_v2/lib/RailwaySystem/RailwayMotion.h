#ifndef RAILWAY_MOTION_H
#define RAILWAY_MOTION_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include "city_config.h"

namespace railway {

enum class BarrierPosition : uint8_t { Open, Closed, Unknown };

/// Drives the two SG90 barrier servos (left + right) over direct GPIO.
///
/// Both arms move together in a non-blocking sweep: update() advances the
/// commanded angle by one step every SERVO_STEP_MS until the target is
/// reached. This keeps the 100 Hz control loop responsive instead of the
/// blocking per-degree delay() the legacy .ino sketch used.
///
/// Servos are detached once a move completes so the arms don't draw holding
/// current (and don't jitter) while idle. isMoving() lets the controller wait
/// for a sweep to finish before advancing its state machine.
///
/// Call begin() once in setup(). Call update() every loop() iteration.
class RailwayMotion {
public:
    bool begin();
    void update();

    // Command both barriers to the open (raised) or closed (lowered) position.
    void setBarriers(bool open);

    bool isMoving() const { return _phase != Phase::Idle; }
    BarrierPosition position() const { return _position; }

    // Calibration — open = arm raised (road clear), closed = arm lowered.
    static constexpr int BARRIER_OPEN_ANGLE   = 0;
    static constexpr int BARRIER_CLOSED_ANGLE = 90;

    // One degree every SERVO_STEP_MS → a full 0–90° sweep takes ~0.9 s.
    static constexpr unsigned long SERVO_STEP_MS = 10UL;

    // Test-only: read the current commanded angle (degrees).
    int commandedAngle() const { return _angle; }

private:
    Servo _left;
    Servo _right;

    enum class Phase : uint8_t { Idle, Sweeping };

    Phase           _phase    = Phase::Idle;
    BarrierPosition _position = BarrierPosition::Unknown;
    int             _angle    = BARRIER_OPEN_ANGLE;  // current commanded angle
    int             _target   = BARRIER_OPEN_ANGLE;
    unsigned long   _lastStepMs = 0;

    void _attach();
    void _writeBoth(int deg);
};

} // namespace railway

#endif // RAILWAY_MOTION_H
