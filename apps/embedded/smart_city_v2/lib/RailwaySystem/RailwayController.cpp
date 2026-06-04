#include "RailwayController.h"

namespace railway {

RailwayController::RailwayController(uint8_t address,
                                     telemetry::TelemetryManager* telemetry,
                                     const char* deviceCode)
    : _address(address),
      _deviceCode(deviceCode),
      _telemetry(telemetry) {}

bool RailwayController::begin() {
    Serial.printf("[Railway] Node 0x%02X starting\n", _address);
    _signaling.begin();
    _motion.begin();
    _sensors.begin();
    transitionTo(State::Startup);
    return true;
}

// -----------------------------------------------------------------------------
// stateToString — human-readable label for Serial logs and telemetry
// -----------------------------------------------------------------------------
const char* RailwayController::stateToString(State s) {
    switch (s) {
        case State::Startup:          return "Startup";
        case State::Idle:             return "Idle";
        case State::TrainApproaching: return "TrainApproaching";
        case State::Warning:          return "Warning";
        case State::Closing:          return "Closing";
        case State::Closed:           return "Closed";
        case State::Opening:          return "Opening";
        case State::Fault:            return "Fault";
        default:                      return "Unknown";
    }
}

const char* RailwayController::faultReasonToString(FaultReason reason) {
    switch (reason) {
        case FaultReason::ServoCloseTimeout: return "ServoCloseTimeout";
        case FaultReason::ServoOpenTimeout:  return "ServoOpenTimeout";
        default:                             return "Unknown";
    }
}

// -----------------------------------------------------------------------------
// toEventCode — maps (from, to) onto the railway-specific telemetry event codes
// so the backend receives meaningful eventType strings (TRAIN_DETECTED,
// RAILWAY_CLOSED, …) rather than bridge vocabulary.
// -----------------------------------------------------------------------------
telemetry::EventCode RailwayController::toEventCode(State from, State to) {
    if (to   == State::Fault)                                             return telemetry::EventCode::FaultEntered;
    if (from == State::Fault)                                             return telemetry::EventCode::FaultRecovered;
    if (from == State::Startup          && to == State::Idle)             return telemetry::EventCode::StartupValidated;
    if (from == State::Idle             && to == State::TrainApproaching) return telemetry::EventCode::TrainDetected;
    if (from == State::TrainApproaching && to == State::Idle)             return telemetry::EventCode::TrainCleared;
    if (from == State::Closing          && to == State::Closed)           return telemetry::EventCode::RailwayClosed;
    if (from == State::Opening          && to == State::Idle)             return telemetry::EventCode::RailwayOpened;
    return telemetry::EventCode::StateTransition;
}

// -----------------------------------------------------------------------------
// transitionTo — records entry time so every state can use millis()-based timing
// -----------------------------------------------------------------------------
void RailwayController::transitionTo(State newState) {
    Serial.printf("[Railway] %s -> %s  (t=%lu ms)\n",
                  stateToString(_currentState),
                  stateToString(newState),
                  millis());

    if (_telemetry) {
        telemetry::TelemetryPayload payload{};
        payload.deviceCode  = _deviceCode;
        payload.eventCode   = toEventCode(_currentState, newState);
        payload.fromState   = stateToString(_currentState);
        payload.toState     = stateToString(newState);
        payload.faultReason = (newState == State::Fault)
                                  ? faultReasonToString(_faultReason)
                                  : nullptr;
        // Railway-specific readings — no dead bridge fields.
        payload.data.addBool("trainDetected", _trainDetected);
        payload.data.addBool("trainApproachA", _sensors.isTrainDetectedA());
        payload.data.addBool("trainApproachB", _sensors.isTrainDetectedB());
        payload.data.addBool("barriersClosed",
                             _motion.position() == BarrierPosition::Closed);
        payload.uptimeMs = millis();
        _telemetry->enqueue(payload);
    }

    _currentState = newState;
    _stateTimer   = millis();
}

// -----------------------------------------------------------------------------
// update — called every loop tick; must NEVER block
// -----------------------------------------------------------------------------
void RailwayController::update() {
    // Drive hardware subsystems first so sensor reads are current.
    _signaling.update();
    _motion.update();
    _sensors.update();

    _trainDetected = readTrainSensor();

    unsigned long elapsed = millis() - _stateTimer;

    switch (_currentState) {

        // ------------------------------------------------------------------ //
        // Startup — barriers parked open by Motion::begin(); show greens.     //
        // ------------------------------------------------------------------ //
        case State::Startup:
            _signaling.setIdle();
            _motion.setBarriers(true);
            transitionTo(State::Idle);
            break;

        // ------------------------------------------------------------------ //
        // Idle — crossing open, greens lit. Wait for a train on either side.  //
        // ------------------------------------------------------------------ //
        case State::Idle:
            if (_trainDetected) {
                transitionTo(State::TrainApproaching);
            }
            break;

        // ------------------------------------------------------------------ //
        // TrainApproaching — debounce: train must persist TRAIN_CONFIRM_MS.   //
        // ------------------------------------------------------------------ //
        case State::TrainApproaching:
            if (!_trainDetected) {
                transitionTo(State::Idle);          // false alarm
                _signaling.setIdle();
            } else if (elapsed >= TRAIN_CONFIRM_MS) {
                transitionTo(State::Warning);
            }
            break;

        // ------------------------------------------------------------------ //
        // Warning — flash reds (greens off) before the barriers drop.         //
        // ------------------------------------------------------------------ //
        case State::Warning:
            _signaling.setWarning((elapsed / FLASH_INTERVAL_MS) % 2 == 0);
            if (elapsed >= WARNING_DURATION_MS) {
                transitionTo(State::Closing);
                _signaling.setStop();
                _motion.setBarriers(false);
            }
            break;

        // ------------------------------------------------------------------ //
        // Closing — wait for the servo sweep to seat the arms.                //
        // ------------------------------------------------------------------ //
        case State::Closing:
            _signaling.setStop();
            if (!_motion.isMoving()) {
                transitionTo(State::Closed);
            } else if (elapsed >= SERVO_TIMEOUT_MS) {
                _faultReason = FaultReason::ServoCloseTimeout;
                transitionTo(State::Fault);
                _motion.setBarriers(false);          // fail-safe: keep arms down
            }
            break;

        // ------------------------------------------------------------------ //
        // Closed — barriers down, reds solid. Hold until the train clears AND //
        // the minimum closed time has elapsed, then re-open.                  //
        // ------------------------------------------------------------------ //
        case State::Closed:
            _signaling.setStop();
            if (elapsed >= MIN_CLOSED_MS && !_trainDetected) {
                transitionTo(State::Opening);
                _motion.setBarriers(true);
            }
            break;

        // ------------------------------------------------------------------ //
        // Opening — wait for the servo sweep to raise the arms.               //
        // ------------------------------------------------------------------ //
        case State::Opening:
            if (!_motion.isMoving()) {
                transitionTo(State::Idle);
                _signaling.setIdle();
            } else if (elapsed >= SERVO_TIMEOUT_MS) {
                _faultReason = FaultReason::ServoOpenTimeout;
                transitionTo(State::Fault);
                _motion.setBarriers(false);          // fail-safe: keep arms down
            }
            break;

        // ------------------------------------------------------------------ //
        // Fault — fail-safe per the feature spec: keep the barrier lowered    //
        // and flash the warning lights. Auto-recover once the track is clear  //
        // and a cooldown has elapsed.                                         //
        // ------------------------------------------------------------------ //
        case State::Fault:
            _signaling.setWarning((elapsed / FLASH_INTERVAL_MS) % 2 == 0);
            if (!_trainDetected && elapsed >= FAULT_RECOVER_MS) {
                transitionTo(State::Opening);
                _motion.setBarriers(true);
            }
            break;
    }
}

// =============================================================================
// SENSOR READS
// =============================================================================

bool RailwayController::readTrainSensor() {
    if (SIMULATE_TRAIN) {
        // Fake a train at the start of every SIM_INTERVAL_MS window. The FSM
        // sees this exactly like a real detection and runs the full sequence.
        return (millis() % SIM_INTERVAL_MS) < SIM_PRESENT_MS;
    }
    return _sensors.isTrainDetected();
}

} // namespace railway
