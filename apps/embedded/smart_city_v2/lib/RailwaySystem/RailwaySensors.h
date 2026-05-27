#ifndef RAILWAY_SENSORS_H
#define RAILWAY_SENSORS_H

#include <Arduino.h>
#include "city_config.h"

namespace railway {

/// Two HC-SR04 sonars (one per track approach) read over direct GPIO.
///
/// Each sonar runs its own non-blocking state machine: it emits a 10 µs
/// trigger pulse, then samples the echo pin across subsequent update() ticks
/// to measure the high-pulse width and derive distance. This avoids the
/// blocking pulseIn() the legacy .ino used, which would stall the 100 Hz loop.
///
/// The two sonars fire half a period out of phase (SONAR_PERIOD_MS / 2) so
/// their echoes don't interfere. A train is "detected" once an approach reads
/// closer than RAIL_TRAIN_DETECT_MM on DEBOUNCE_SAMPLES consecutive cycles;
/// any out-of-range or missing echo resets that approach's counter.
///
/// Call begin() once in setup(). Call update() every loop() iteration.
class RailwaySensors {
public:
    bool begin();
    void update();

    bool isTrainDetectedA() const { return _a.confirmCount >= DEBOUNCE_SAMPLES; }
    bool isTrainDetectedB() const { return _b.confirmCount >= DEBOUNCE_SAMPLES; }
    bool isTrainDetected()  const { return isTrainDetectedA() || isTrainDetectedB(); }

    uint32_t getDistanceAMm() const { return _a.lastDistMm; }
    uint32_t getDistanceBMm() const { return _b.lastDistMm; }

private:
    static constexpr uint8_t  DEBOUNCE_SAMPLES   = 2;
    static constexpr uint32_t TRAIN_DETECT_MM    = RAIL_TRAIN_DETECT_MM;
    static constexpr uint32_t SONAR_MIN_PULSE_US = 100;
    static constexpr uint32_t ECHO_TIMEOUT_US    = 30000;     // ~5 m round trip
    static constexpr unsigned long SONAR_PERIOD_MS = 60UL;    // per-sonar cadence

    enum class Phase : uint8_t { WaitTrigger, WaitEchoHigh, WaitEchoLow };

    struct SonarSM {
        int           trigPin    = -1;
        int           echoPin    = -1;
        Phase         phase      = Phase::WaitTrigger;
        unsigned long nextFireMs = 0;      // signed-compared against millis()
        uint32_t      triggerUs  = 0;      // micros() at trigger (echo-wait timeout)
        uint32_t      echoStartUs = 0;     // micros() when echo went HIGH
        uint32_t      lastDistMm  = 0;
        uint8_t       confirmCount = 0;
    };

    SonarSM _a;
    SonarSM _b;

    void _updateSonar(SonarSM& sm);
    static void _registerSample(SonarSM& sm, bool detected);
};

} // namespace railway

#endif // RAILWAY_SENSORS_H
