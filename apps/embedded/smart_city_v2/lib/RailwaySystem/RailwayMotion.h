#ifndef RAILWAY_MOTION_H
#define RAILWAY_MOTION_H

#include <Arduino.h>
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

    // Per-arm calibration (found by eye via the railcal sketch). Both arms
    // raise to 180° (road clear), but they close to DIFFERENT angles: the left
    // horn seats so the arm lies flat across the road at 0°, while the right
    // arm reaches its mechanical stop at 40° — driving the right to 0° pushes
    // it past that stop, stalling the servo against it (it can't recover and
    // won't re-open). Each arm therefore needs its own closed angle.
    static constexpr int BARRIER_OPEN_ANGLE  = 180;  // both arms: raised/open
    static constexpr int LEFT_CLOSED_ANGLE   = 0;    // left arm lowered/closed
    static constexpr int RIGHT_CLOSED_ANGLE  = 40;   // right arm lowered/closed

    // One degree every SERVO_STEP_MS → a full 0–180° sweep takes ~1.8 s per arm.
    // Arms move one at a time (power budget), so a full cycle takes ~3.6 s.
    static constexpr unsigned long SERVO_STEP_MS = 10UL;

    // Test-only: read the current commanded angle (degrees).
    int commandedAngle() const { return _angle; }

private:
    // Native LEDC PWM — one channel per arm, both on a shared 50 Hz timer.
    // We drive the SG90s directly instead of via ESP32Servo, whose timer
    // allocator hangs in a while(1) on this ESP32-S3 + core 2.0.x combo.
    static constexpr int      LEDC_CH_LEFT   = 0;
    static constexpr int      LEDC_CH_RIGHT  = 1;
    static constexpr int      LEDC_FREQ_HZ   = 50;     // standard servo frame
    static constexpr int      LEDC_RES_BITS  = 14;     // ESP32-S3 LEDC max is 14-bit
    static constexpr uint32_t FRAME_US       = 20000;  // 1 / 50 Hz
    static constexpr float    PULSE_MIN_US   = 500.0f; // 0°
    static constexpr float    PULSE_MAX_US   = 2500.0f;// 180°

    // Power budget allows only ONE servo energized at a time, so a sweep first
    // drives the LEFT arm to target (right detached), then the RIGHT arm.
    enum class Phase : uint8_t { Idle, SweepLeft, SweepRight };

    Phase           _phase    = Phase::Idle;
    BarrierPosition _position = BarrierPosition::Unknown;
    int             _angle    = BARRIER_OPEN_ANGLE;  // angle of the arm currently sweeping
    int             _target   = BARRIER_OPEN_ANGLE;  // target for the arm currently sweeping
    int             _leftRest  = BARRIER_OPEN_ANGLE; // where the left arm last settled
    int             _rightRest = BARRIER_OPEN_ANGLE; // where the right arm last settled
    bool            _targetOpen = true;              // intent carried across both sweep phases
    unsigned long   _lastStepMs = 0;
    bool            _leftAttached  = false;
    bool            _rightAttached = false;

    void _attachLeft();   void _detachLeft();
    void _attachRight();  void _detachRight();
    void _writeLeft(int deg);
    void _writeRight(int deg);
    void _parkArm(int channel, int pin, int deg);  // blocking, startup-only
    static uint32_t _angleToDuty(int deg);
};

} // namespace railway

#endif // RAILWAY_MOTION_H
