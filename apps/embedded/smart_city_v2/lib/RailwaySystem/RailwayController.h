#ifndef RAILWAY_CONTROLLER_H
#define RAILWAY_CONTROLLER_H

#include "CityModule.h"
#include "RailwaySignaling.h"
#include "RailwayMotion.h"
#include "RailwaySensors.h"
#include "TelemetryManager.h"
#include "city_config.h"

namespace railway {

/// Smart-city railway level crossing.
///
/// Reworks the legacy single-servo `railway-barrier.ino` sketch into the
/// smart_city_v2 module pattern (see lib/BridgeSystem as the reference):
/// a CityModule that owns three subsystems — Signaling (4 LEDs), Motion
/// (2 barrier servos) and Sensors (2 approach sonars) — and drives them
/// through a non-blocking finite state machine. All hardware is direct GPIO.
///
/// telemetry is optional — pass nullptr to disable remote logging.
class RailwayController : public CityModule {
public:
    // deviceCode identifies this node to the backend (Advise.md "deviceCode").
    explicit RailwayController(uint8_t address,
                               telemetry::TelemetryManager* telemetry = nullptr,
                               const char* deviceCode = "railway-01");

    bool begin() override;
    void update() override;
    const char* getName() override { return "RailwayNode"; }

private:
    uint8_t     _address;
    const char* _deviceCode;

    RailwaySignaling _signaling;
    RailwayMotion    _motion;
    RailwaySensors   _sensors;

    telemetry::TelemetryManager* _telemetry;

    // -------------------------------------------------------------------------
    // Timing constants
    // -------------------------------------------------------------------------
    static constexpr unsigned long TRAIN_CONFIRM_MS    = 1000UL;  // debounce before closing
    static constexpr unsigned long WARNING_DURATION_MS = 10000UL; // flash before barriers drop
    static constexpr unsigned long SERVO_TIMEOUT_MS    = 5000UL;  // barrier sweep watchdog
    static constexpr unsigned long MIN_CLOSED_MS       = 2000UL;  // min barrier-down time
    static constexpr unsigned long FAULT_RECOVER_MS    = 3000UL;  // cooldown before re-open
    static constexpr unsigned long FLASH_INTERVAL_MS   = 500UL;   // warning-light cadence

    // -------------------------------------------------------------------------
    // Simulation mode — the approach sonars are not yet wired, so without a
    // real sensor the crossing would sit in Idle forever. While SIMULATE_TRAIN
    // is true, readTrainSensor() fakes a train passing every SIM_INTERVAL_MS,
    // present for SIM_PRESENT_MS, so the full close/open cycle plays out for
    // demos. Set SIMULATE_TRAIN to false once the sonars are connected.
    // Disabled under native unit tests so the FSM reads the injected sonar
    // instead of the time-based fake (which would make tests non-deterministic).
#ifdef PIO_UNIT_TESTING
    static constexpr bool          SIMULATE_TRAIN   = false;
#else
    static constexpr bool          SIMULATE_TRAIN   = true;
#endif
    static constexpr unsigned long SIM_INTERVAL_MS  = 180000UL; // a "train" every 3 min
    static constexpr unsigned long SIM_PRESENT_MS   = 8000UL;   // train "present" window

    // -------------------------------------------------------------------------
    // Fault reasons
    // -------------------------------------------------------------------------
    enum class FaultReason {
        ServoCloseTimeout,
        ServoOpenTimeout,
    };

    // -------------------------------------------------------------------------
    // FSM states
    // -------------------------------------------------------------------------
    enum class State {
        Startup,
        Idle,              // barriers up, greens on
        TrainApproaching,  // train seen; debounce window
        Warning,           // flashing reds before barriers drop
        Closing,           // servos sweeping down
        Closed,            // barriers down, reds on, train passing
        Opening,           // servos sweeping up
        Fault,             // fail-safe: barriers held down, reds flashing
    };

    State       _currentState = State::Startup;
    FaultReason _faultReason   = FaultReason::ServoCloseTimeout;
    unsigned long _stateTimer  = 0;

    bool _trainDetected = false;

    void transitionTo(State newState);
    static const char* stateToString(State s);
    static const char* faultReasonToString(FaultReason reason);
    static telemetry::EventCode toEventCode(State from, State to);

    bool readTrainSensor();
};

} // namespace railway

#endif // RAILWAY_CONTROLLER_H
