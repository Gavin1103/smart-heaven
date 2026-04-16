#ifndef BRIDGE_SENSORS_H
#define BRIDGE_SENSORS_H

#include <Arduino.h>

namespace bridge {

/// Aggregates all sensor subsystems for the Smart Drawbridge.
///
/// Translated from:
///   legacy/bridge/src/sensors.rs         — HC-SR04, KY-032 IR, KY-025 Reed, HX711
///   legacy/bridge/src/encoder.rs         — KY-040 rotary encoder
///   legacy/bridge/src/hardware_test/load_cell.rs — HX711 tare and drift compensation
///
/// Pin assignments (direct GPIO, no I2C):
///   HC-SR04 East   Trig=21, Echo=4
///   HC-SR04 West   Trig=38, Echo=39
///   KY-032 IR      Signal=11
///   KY-025 Reed    Signal=40
///   HX711          Data=41, Clock=42
///   KY-040 Encoder A=1, B=2, Button=3
///
/// Debouncing: reed, IR, and boat-detection all require DEBOUNCE_SAMPLES (2+)
/// consecutive matching readings before a state change is reported.
/// Source: bridge_code_review.md §4, "Debounces sensor readings".
///
/// Call begin() once in setup(). Call update() every loop() iteration.
/// Call tareLoadCell() after the bridge reaches IdleClosed to set the weight baseline.
class BridgeSensors {
public:
    bool begin();
    void update();

    // -----------------------------------------------------------------------
    // HC-SR04 Ultrasonic — boat approach detection (East / West)
    // -----------------------------------------------------------------------

    /// True when DEBOUNCE_SAMPLES consecutive readings are below BOAT_DETECT_MM.
    /// Mirrors the 2+ consecutive sample guard from bridge_code_review.md §4.
    bool isBoatDetectedEast() const { return _sonarEast.confirmCount >= DEBOUNCE_SAMPLES; }
    bool isBoatDetectedWest() const { return _sonarWest.confirmCount >= DEBOUNCE_SAMPLES; }

    uint32_t getDistanceEastMm() const { return _sonarEast.lastDistMm; }
    uint32_t getDistanceWestMm() const { return _sonarWest.lastDistMm; }

    // -----------------------------------------------------------------------
    // KY-032 IR Obstacle — under-bridge clearance safety interlock
    // -----------------------------------------------------------------------

    /// True when DEBOUNCE_SAMPLES consecutive LOW readings (active-low sensor).
    /// Mirrors ObstacleSensorTrait::is_blocked() → is_low() in sensors.rs.
    bool isObstacleBlocking() const { return _irConfirmCount >= DEBOUNCE_SAMPLES; }

    // -----------------------------------------------------------------------
    // KY-025 Reed Switch — magnetic "Home / Closed" limit switch
    // -----------------------------------------------------------------------

    /// True when DEBOUNCE_SAMPLES consecutive LOW readings (magnet present = closed).
    /// Mirrors ReedSensorTrait::is_closed() → is_low() in sensors.rs.
    bool isReedClosed() const { return _reedConfirmCount >= DEBOUNCE_SAMPLES; }

    // -----------------------------------------------------------------------
    // HX711 Load Cell — bridge deck occupancy detection
    // -----------------------------------------------------------------------

    /// Restarts the 30-sample tare sequence.
    /// Call after the bridge reaches IdleClosed (mirrors load_cell.rs tare logic).
    void tareLoadCell();

    /// True when HX711_CONFIRM_SAMPLES (3+) consecutive readings exceed the weight threshold.
    /// Mirrors the car_counter >= 3 guard from hardware_test/load_cell.rs.
    bool isWeightDetected() const { return _hx711.carCounter >= HX711_CONFIRM_SAMPLES; }

    // -----------------------------------------------------------------------
    // KY-040 Rotary Encoder — stall detection and position feedback
    // -----------------------------------------------------------------------

    /// Raw position counter; increments CW, decrements CCW.
    /// Mirrors EncoderTrait::get_position() in encoder.rs.
    int32_t getEncoderPosition() const { return _encoder.position; }

    /// Resets the position counter to zero.
    /// Mirrors EncoderTrait::reset() in encoder.rs.
    void resetEncoderPosition() { _encoder.position = 0; }

    /// True while the encoder push-button is held (active-low).
    /// Mirrors EncoderTrait::is_pressed() → is_low() in encoder.rs.
    bool isEncoderPressed() const { return _encoder.buttonPressed; }

private:
    // -----------------------------------------------------------------------
    // Pin constants — from docs/features/bridge/bridge_components_list.md §2
    // -----------------------------------------------------------------------
    static constexpr uint8_t PIN_SONAR_E_TRIG = 21;
    static constexpr uint8_t PIN_SONAR_E_ECHO = 4;
    static constexpr uint8_t PIN_SONAR_W_TRIG = 38;
    static constexpr uint8_t PIN_SONAR_W_ECHO = 39;
    static constexpr uint8_t PIN_IR            = 11;
    static constexpr uint8_t PIN_REED          = 40;
    static constexpr uint8_t PIN_HX711_DATA    = 41;
    static constexpr uint8_t PIN_HX711_CLK     = 42;
    static constexpr uint8_t PIN_ENC_A         = 1;
    static constexpr uint8_t PIN_ENC_B         = 2;
    static constexpr uint8_t PIN_ENC_BTN       = 3;

    // -----------------------------------------------------------------------
    // Detection thresholds and timing constants
    // -----------------------------------------------------------------------

    /// Consecutive matching samples required before confirming a boolean sensor state.
    /// From bridge_code_review.md §4: "reed, obstacle, boat — all require 2+ consecutive samples".
    static constexpr uint8_t DEBOUNCE_SAMPLES = 2;

    /// HX711 car detection requires 3+ consecutive readings (from load_cell.rs, car_counter >= 3).
    static constexpr uint8_t HX711_CONFIRM_SAMPLES = 3;

    /// Distance threshold below which a boat is considered "detected" (millimetres).
    static constexpr uint32_t BOAT_DETECT_MM = 500;

    /// Valid echo pulse range for the HC-SR04 (100 µs..35 000 µs ≈ 17 mm..6 m).
    /// Mirrors the pulse_us > 100 && pulse_us < 35000 guard in sensors.rs.
    static constexpr uint32_t SONAR_MIN_PULSE_US = 100;
    static constexpr uint32_t SONAR_MAX_PULSE_US = 35000;

    /// Minimum interval between measurement cycles on the same sonar.
    static constexpr unsigned long SONAR_INTERVAL_MS     = 60UL;
    /// Timeout waiting for the echo pin to go HIGH or LOW.
    static constexpr unsigned long SONAR_ECHO_TIMEOUT_MS = 50UL;
    /// Settle delay between retry attempts (mirrors Timer::after_millis(10) in sensors.rs).
    static constexpr unsigned long SONAR_RETRY_MS        = 10UL;
    /// Maximum number of measurement attempts per cycle (mirrors the 0..3 loop in sensors.rs).
    static constexpr uint8_t SONAR_MAX_ATTEMPTS = 3;

    /// HX711 poll interval during taring (10 ms between samples).
    static constexpr unsigned long HX711_TARE_POLL_MS  = 10UL;
    /// HX711 poll interval during normal weight monitoring (150 ms, from load_cell.rs).
    static constexpr unsigned long HX711_POLL_MS        = 150UL;
    /// Timeout for HX711 DOUT to go LOW (data ready). Mirrors the 100 ms guard in sensors.rs.
    static constexpr unsigned long HX711_READY_TIMEOUT_MS = 100UL;
    /// Number of samples collected for the initial tare (from load_cell.rs).
    static constexpr uint8_t HX711_TARE_SAMPLES = 30;

    /// HX711 raw-value sentinels that indicate a corrupt reading.
    /// Mirrors the val != 0 && val != -1 && val != 8388607 guard in load_cell.rs.
    static constexpr int32_t HX711_GLITCH_ZERO     = 0;
    static constexpr int32_t HX711_GLITCH_NEG_ONE  = -1;
    static constexpr int32_t HX711_GLITCH_SATURATE = 8388607; // 0x7FFFFF (24-bit max)

    /// Car weight threshold in grams (CAR_THRESHOLD in load_cell.rs).
    static constexpr float CAR_THRESHOLD_G   = 90.0f;
    /// Raw-to-grams scale factor (SCALE_FACTOR in load_cell.rs).
    static constexpr float HX711_SCALE       = 0.76f;
    /// EMA alpha for drift correction when no car is present (load_cell.rs: 80/20 blend).
    static constexpr float DRIFT_ALPHA       = 0.2f;

    // -----------------------------------------------------------------------
    // HC-SR04 non-blocking state machine
    //
    // The async measure_distance_mm() in sensors.rs awaits timer futures.
    // Here the same phases are modelled as a millis()-driven FSM so that
    // update() returns on every call without blocking the Arduino loop().
    //
    // delayMicroseconds(12) is used only for the 12 µs trigger pulse — the
    // same duration as Timer::after_micros(12) in sensors.rs. This is
    // acceptable because it is only 12 µs and cannot be avoided in polling code.
    // -----------------------------------------------------------------------
    enum class SonarPhase : uint8_t {
        Idle,          ///< Waiting for the next measurement interval
        WaitEchoStart, ///< Trigger fired; polling for echo to go HIGH
        WaitEchoEnd,   ///< Echo is HIGH; polling for it to go LOW
        Cooldown,      ///< Short settle before a retry attempt
    };

    struct SonarSM {
        uint8_t       pinTrig      = 0;
        uint8_t       pinEcho      = 0;
        SonarPhase    phase        = SonarPhase::Idle;
        unsigned long lastCycleMs  = 0; ///< millis() when this cycle started
        unsigned long phaseStartMs = 0; ///< millis() when current phase started
        unsigned long echoStartUs  = 0; ///< micros() when echo went HIGH
        uint8_t       attempt      = 0; ///< retry counter within one cycle
        uint32_t      lastDistMm   = 0; ///< most recent valid distance reading
        uint8_t       confirmCount = 0; ///< consecutive below-threshold readings
    };

    // -----------------------------------------------------------------------
    // HX711 non-blocking state machine
    //
    // Translated from Hx711::read() in sensors.rs (bit-bang read) and the
    // tare + drift logic in hardware_test/load_cell.rs.
    //
    // The 24-bit clock loop uses delayMicroseconds(1) — identical to the
    // delay_us_blocking(1) calls in sensors.rs — because the HX711 enters
    // power-down if SCLK remains HIGH for > 60 µs. A cooperative yield would
    // allow other work to run and violate this constraint.
    // -----------------------------------------------------------------------
    enum class Hx711Phase : uint8_t {
        Taring,  ///< Collecting HX711_TARE_SAMPLES to establish the zero baseline
        Reading, ///< Normal operation: polling weight and applying drift correction
    };

    struct Hx711SM {
        Hx711Phase    phase       = Hx711Phase::Taring;
        unsigned long lastPollMs  = 0;
        float         baseline    = 0.0f;
        uint8_t       tareSamples = 0;
        float         tareAccum   = 0.0f;
        uint8_t       carCounter  = 0; ///< consecutive above-threshold readings
    };

    // -----------------------------------------------------------------------
    // KY-040 Encoder state
    // Translated from Encoder struct in encoder.rs.
    // -----------------------------------------------------------------------
    struct EncoderState {
        bool    lastClk       = false; ///< CLK pin state on previous update
        int32_t position      = 0;
        bool    buttonPressed = false;
    };

    // -----------------------------------------------------------------------
    // Member data
    // -----------------------------------------------------------------------
    SonarSM      _sonarEast;
    SonarSM      _sonarWest;
    uint8_t      _irConfirmCount   = 0;
    uint8_t      _reedConfirmCount = 0;
    Hx711SM      _hx711;
    EncoderState _encoder;

    // -----------------------------------------------------------------------
    // Private helpers
    // -----------------------------------------------------------------------
    void    _updateSonar(SonarSM& sm);
    void    _fireSonarTrigger(SonarSM& sm);
    void    _updateIrReed();
    void    _updateHx711();
    void    _updateEncoder();
    int32_t _hx711ReadRaw();

    static bool _isHx711Glitch(int32_t v) {
        return v == HX711_GLITCH_ZERO
            || v == HX711_GLITCH_NEG_ONE
            || v == HX711_GLITCH_SATURATE;
    }
};

} // namespace bridge

#endif // BRIDGE_SENSORS_H
