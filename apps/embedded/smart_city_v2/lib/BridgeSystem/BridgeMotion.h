#ifndef BRIDGE_MOTION_H
#define BRIDGE_MOTION_H

#include <Arduino.h>
#include <ESP32Servo.h>

namespace bridge {

/// Tracks the last known barrier position (translated from BarrierPosition in servo_barrier.rs).
enum class BarrierPosition : uint8_t {
    Open,
    Closed,
    Unknown,
};

/// Drives the 28BYJ-48 stepper motor (half-stepping) and the two SG90 servo barriers.
///
/// Power constraints (see docs/features/bridge/power_analysis.md):
///   - The 5V rail is limited to 500 mA; both servos stalling simultaneously draw ~1200 mA.
///   - Servos are activated one at a time with a BARRIER_STAGGER_MS gap (Sequential Activation Guard).
///   - The stepper is mutually excluded from stepping while barriers are in motion.
///   - Each servo PWM is detached after its movement window to reduce idle current draw.
///
/// Pin assignments (direct GPIO, no I2C):
///   Stepper IN1=15, IN2=16, IN3=17, IN4=18
///   Servo Left=5, Servo Right=10
///
/// Call begin() once in setup(), then call update() every loop() iteration.
class BridgeMotion {
public:
    bool begin();
    void update();

    /// Queue a relative stepper movement. Positive = forward, negative = reverse.
    /// Stepper will not move while barriers are in motion (power guard).
    void moveBy(int steps);

    /// Start a non-blocking barrier sequence.
    /// Moves left servo first, staggered by BARRIER_STAGGER_MS, then right servo.
    /// Ignored if the barriers are already in the requested position or currently moving.
    void setBarriers(bool open);

    /// Immediately stop the stepper and detach both servos.
    void stopAll();

    bool isStepperMoving() const { return _stepperRemaining > 0; }
    bool isBarrierMoving()  const { return _barrierPhase != BarrierPhase::Idle; }

    // --- Public constants (used by test sketches so calibration stays in one place) ---
    static constexpr uint8_t PIN_SERVO_LEFT  = 5;
    static constexpr uint8_t PIN_SERVO_RIGHT = 10;

    // Servo calibration — tune these to match physical mounting.
    static constexpr uint8_t L_SERVO_OPEN   = 180;
    static constexpr uint8_t L_SERVO_CLOSED = 90;
    static constexpr uint8_t R_SERVO_OPEN   = 90;
    static constexpr uint8_t R_SERVO_CLOSED = 180;

    // Barrier timing — exposed so the test uses the same values as the FSM.
    static constexpr unsigned long BARRIER_MOVE_MS    = 1200UL;
    static constexpr unsigned long BARRIER_STAGGER_MS = 200UL;

private:
    // --- Private pin constants ---
    static constexpr uint8_t PIN_IN1 = 15;
    static constexpr uint8_t PIN_IN2 = 16;
    static constexpr uint8_t PIN_IN3 = 17;
    static constexpr uint8_t PIN_IN4 = 18;

    // --- Stepper timing ---
    // 3 ms/step ≈ 333 steps/sec; safe for the 28BYJ-48 at ~200 mA draw.
    static constexpr unsigned long STEPPER_STEP_MS = 3UL;

    // --- Half-step sequence for 28BYJ-48 (8 phases, columns = IN1..IN4) ---
    // Translated from the [bool; 4] pattern applied by apply_step() in stepper.rs.
    static const bool HALF_STEP_SEQ[8][4];

    // --- Barrier state machine ---
    // Implements the async open/close sequences from BarrierPairTrait in servo_barrier.rs
    // as a non-blocking millis()-driven FSM.
    enum class BarrierPhase : uint8_t {
        Idle,
        MovingLeft,       // Left servo active, waiting BARRIER_MOVE_MS
        WaitingBetween,   // Left servo detached, waiting BARRIER_STAGGER_MS before right
        MovingRight,      // Right servo active, waiting BARRIER_MOVE_MS
    };

    Servo           _servoLeft;
    Servo           _servoRight;
    BarrierPhase    _barrierPhase  = BarrierPhase::Idle;
    BarrierPosition _barrierPos    = BarrierPosition::Unknown;
    bool            _barrierTarget = false;   // true = open, false = close
    unsigned long   _barrierTimer  = 0;

    // --- Stepper state ---
    int           _stepperRemaining = 0;
    int8_t        _stepperDir       = 1;    // +1 = forward, -1 = reverse
    uint8_t       _stepperIdx       = 0;    // current index in HALF_STEP_SEQ
    unsigned long _stepperLastMs    = 0;

    // --- Private helpers ---
    void _applyStepperPattern(uint8_t idx);
    void _stopStepper();
};

} // namespace bridge

#endif // BRIDGE_MOTION_H
