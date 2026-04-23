#ifndef BRIDGE_CONTROLLER_H
#define BRIDGE_CONTROLLER_H

#include "CityModule.h"
#include "I2CManager.h"
#include "BridgeSignaling.h"
#include "BridgeMotion.h"
#include "BridgeSensors.h"
#include "TelemetryManager.h"

namespace bridge {

class BridgeController : public CityModule {
public:
    // telemetry is optional — pass nullptr to disable remote logging.
    BridgeController(I2CManager& bus, uint8_t address,
                     telemetry::TelemetryManager* telemetry = nullptr);

    bool begin() override;
    void update() override;
    const char* getName() override { return "BridgeNode"; }

private:
    I2CManager& _bus;      // reserved for future I2C peripheral integration
    uint8_t     _address;  // reserved for future I2C peripheral integration

    // Hardware subsystems (direct GPIO, no I2C yet)
    bridge::BridgeSignaling _signaling;
    bridge::BridgeMotion    _motion;
    bridge::BridgeSensors   _sensors;

    // Optional telemetry sink (nullptr = local logging only)
    telemetry::TelemetryManager* _telemetry;

    // -------------------------------------------------------------------------
    // Timing constants (translated from legacy/bridge/src/config.rs)
    // -------------------------------------------------------------------------
    static constexpr unsigned long HOMING_TIMEOUT_MS    = 30000UL;
    static constexpr unsigned long BOAT_CONFIRM_MS      = 1000UL;
    static constexpr unsigned long WARNING_DURATION_MS  = 3000UL;
    static constexpr unsigned long WAIT_CLEAR_MS        = 30000UL;
    static constexpr unsigned long BARRIER_MOVE_MS      = 2000UL;
    static constexpr unsigned long WATER_PREP_MS        = 2000UL;
    static constexpr unsigned long BRIDGE_TIMEOUT_MS    = 40000UL;
    static constexpr unsigned long CLEARANCE_CHECK_MS   = 2000UL;
    static constexpr unsigned long BRIDGE_WAIT_MS       = 30000UL;
    static constexpr int           HOMING_EXTRA_STEPS   = 200;
    static constexpr int           FULL_ROTATION        = 6400;

    // -------------------------------------------------------------------------
    // Fault reasons (translated from legacy/bridge/src/state_machine.rs)
    // -------------------------------------------------------------------------
    enum class FaultReason {
        HomingTimeout,
        OpeningTimeout,
        ClosingTimeout,
        InvalidStartupState,
        SafetyCheckFailed,
        MotorStall,
    };

    // -------------------------------------------------------------------------
    // State machine states (translated from BridgeState enum in state_machine.rs)
    // -------------------------------------------------------------------------
    enum class State {
        Startup,
        Homing,
        IdleClosed,
        BoatDetected,
        WarningRoadTraffic,
        WaitBridgeClear,
        LowerBarriers,
        WaterPrepRedGreen,
        Opening,
        Open,
        ClosingCheckClearance,
        Closing,
        RaiseBarriers,
        Fault,
    };

    // -------------------------------------------------------------------------
    // State machine members
    // -------------------------------------------------------------------------
    State       _currentState  = State::Startup;
    FaultReason _faultReason   = FaultReason::InvalidStartupState;
    unsigned long _stateTimer  = 0;  // millis() snapshot when current state was entered

    // Sub-state used during Homing to track where the reed first triggered.
    bool _reedTriggerPosSet = false;
    int  _reedTriggerPos    = 0;

    // -------------------------------------------------------------------------
    // Cached sensor readings (refreshed at the top of every update() call)
    // -------------------------------------------------------------------------
    bool _boatDetected     = false;
    bool _obstacleDetected = false;
    bool _reedClosed       = false;
    bool _carDetected      = false;
    int  _stepperPos       = 0;
    bool _encoderSwPressed = false;

    // -------------------------------------------------------------------------
    // Internal helpers
    // -------------------------------------------------------------------------
    void transitionTo(State newState);
    static const char* stateToString(State s);
    static const char* faultReasonToString(FaultReason reason);
    static telemetry::EventCode toEventCode(State from, State to);

    // Sensor stubs — each will eventually read from an I2C peripheral via _bus.
    bool readBoatSensor();
    bool readObstacleSensor();
    bool readReedSensor();
    bool readCarDetected();
    int  readStepperPosition();
    bool readEncoderSwitch();

    // Actuator stubs — each will eventually write to an I2C peripheral via _bus.
    void startHomingMotor();
    void startOpeningMotor();
    void startClosingMotor();
    void stopMotor();
    void lowerBarriers();
    void raiseBarriers();
    void stopBarriers();
    void setTrafficLightsIdle();
    void setTrafficLightsWarning(bool flashOn);
    void setTrafficLightsStop();
    void setWaterLightsRedGreen();
    void setWaterLightsGreen();
    void setBuzzer(bool on);
};

}

#endif
