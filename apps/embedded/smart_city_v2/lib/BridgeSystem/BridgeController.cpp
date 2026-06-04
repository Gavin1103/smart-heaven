#include "BridgeController.h"

namespace bridge {

BridgeController::BridgeController(I2CManager &bus, uint8_t address,
                                   telemetry::TelemetryManager *telemetry)
    : _bus(bus), _address(address),
      _mcp(bus, _mcpAddr(address)), // must precede subsystems in decl order
      _pca(bus, _pcaAddr(address)), // must precede subsystems in decl order
      _signaling(_mcp, _pca), _motion(_mcp, _pca), _sensors(_mcp, _pca),
      _telemetry(telemetry) {}

bool BridgeController::begin() {
  Serial.printf("[Bridge] Node 0x%02X -- MCP=0x%02X PCA=0x%02X\n", _address,
                _mcpAddr(_address), _pcaAddr(_address));

  if (!_mcp.begin(MCP_A_IODIR, MCP_B_IODIR, MCP_A_PULLUP, MCP_B_PULLUP)) {
    Serial.println("[Bridge] ERROR: MCP23017 not found -- check I2C wiring and "
                   "address jumpers");
    return false;
  }
  if (!_pca.begin(50.0f)) {
    Serial.println("[Bridge] ERROR: PCA9685PW not found -- check I2C wiring "
                   "and address jumpers");
    return false;
  }

  _signaling.begin();
  _motion.begin();
  _sensors.begin();
  transitionTo(State::Startup);
  return true;
}

// -----------------------------------------------------------------------------
// stateToString — human-readable label for Serial logs
// -----------------------------------------------------------------------------
const char *BridgeController::stateToString(State s) {
  switch (s) {
  case State::Startup:
    return "Startup";
  case State::Homing:
    return "Homing";
  case State::IdleClosed:
    return "IdleClosed";
  case State::BoatDetected:
    return "BoatDetected";
  case State::WarningRoadTraffic:
    return "WarningRoadTraffic";
  case State::WaitBridgeClear:
    return "WaitBridgeClear";
  case State::LowerBarriers:
    return "LowerBarriers";
  case State::WaterPrepRedGreen:
    return "WaterPrepRedGreen";
  case State::Opening:
    return "Opening";
  case State::Open:
    return "Open";
  case State::ClosingCheckClearance:
    return "ClosingCheckClearance";
  case State::Closing:
    return "Closing";
  case State::RaiseBarriers:
    return "RaiseBarriers";
  case State::Fault:
    return "Fault";
  default:
    return "Unknown";
  }
}

// -----------------------------------------------------------------------------
// faultReasonToString — human-readable fault label for logs and telemetry
// -----------------------------------------------------------------------------
const char *BridgeController::faultReasonToString(FaultReason reason) {
  switch (reason) {
  case FaultReason::HomingTimeout:
    return "HomingTimeout";
  case FaultReason::OpeningTimeout:
    return "OpeningTimeout";
  case FaultReason::ClosingTimeout:
    return "ClosingTimeout";
  case FaultReason::InvalidStartupState:
    return "InvalidStartupState";
  case FaultReason::SafetyCheckFailed:
    return "SafetyCheckFailed";
  case FaultReason::MotorStall:
    return "MotorStall";
  default:
    return "Unknown";
  }
}

// -----------------------------------------------------------------------------
// toEventCode — maps (from, to) state pairs to the most specific EventCode so
// the backend can filter events without parsing state-name strings.
// -----------------------------------------------------------------------------
telemetry::EventCode BridgeController::toEventCode(State from, State to) {
  if (to == State::Fault)
    return telemetry::EventCode::FaultEntered;
  if (from == State::Fault)
    return telemetry::EventCode::FaultRecovered;
  if (from == State::BoatDetected && to == State::WarningRoadTraffic)
    return telemetry::EventCode::BoatDetected;  // only on confirmed detection
  if (from == State::BoatDetected && to == State::IdleClosed)
    return telemetry::EventCode::BoatCleared;
  if (to == State::Open)
    return telemetry::EventCode::BridgeOpened;
  if (from == State::Closing && to == State::RaiseBarriers)
    return telemetry::EventCode::BridgeClosed;
  if (from == State::Closing && to == State::Opening)
    return telemetry::EventCode::ClosingAborted;
  if (from == State::Homing && to == State::IdleClosed)
    return telemetry::EventCode::HomingComplete;
  if (from == State::Startup && to == State::Homing)
    return telemetry::EventCode::StartupValidated;
  return telemetry::EventCode::StateTransition;
}

// -----------------------------------------------------------------------------
// transitionTo — records entry time so every state can use millis()-based
// timing
// -----------------------------------------------------------------------------
void BridgeController::transitionTo(State newState) {
  Serial.printf("[Bridge] %s -> %s  (t=%lu ms)\n", stateToString(_currentState),
                stateToString(newState), millis());

    // IdleClosed↔BoatDetected churn is noise — BOAT_DETECTED fires on
    // BoatDetected→WarningRoadTraffic (confirmed), BOAT_CLEARED fires on
    // BoatDetected→IdleClosed (boat retreated after being held).
    bool skipTelemetry = (_currentState == State::IdleClosed &&
                          newState == State::BoatDetected);

    if (_telemetry && !skipTelemetry) {
        telemetry::TelemetryPayload payload{};
        payload.eventCode   = toEventCode(_currentState, newState);
        payload.fromState   = stateToString(_currentState);
        payload.toState     = stateToString(newState);
        payload.faultReason = (newState == State::Fault)
                                  ? faultReasonToString(_faultReason)
                                  : nullptr;
        payload.data.addBool("boatDetected",     _boatDetected);
        payload.data.addBool("obstacleDetected", _obstacleDetected);
        payload.data.addBool("carDetected",      _carDetected);
        payload.data.addBool("reedClosed",       _reedClosed);
        payload.data.addInt ("stepperPos",       _stepperPos);
        payload.uptimeMs    = millis();
        _telemetry->enqueue(payload);
    }

  _currentState = newState;
  _stateTimer = millis();

  // Tare the load cell every time we reach IdleClosed so the weight
  // baseline is always fresh (bridge deck empty, bridge seated).
  if (newState == State::IdleClosed) {
    _sensors.tareLoadCell();
  }
}

// -----------------------------------------------------------------------------
// update — called every loop tick; must NEVER block
// Translated from BridgeState::next() in legacy/bridge/src/state_machine.rs
// -----------------------------------------------------------------------------
void BridgeController::update() {
  // Drive all hardware subsystems first so sensor readings are current.
  _signaling.update();
  _motion.update();
  _sensors.update();

  // Refresh sensor cache once per tick.
  _boatDetected = readBoatSensor();
  _obstacleDetected = readObstacleSensor();
  _reedClosed = readReedSensor();
  _carDetected = readCarDetected();
  _stepperPos = readStepperPosition();
  _encoderSwPressed = readEncoderSwitch();

  unsigned long elapsed = millis() - _stateTimer;

  switch (_currentState) {

  // ------------------------------------------------------------------ //
  // Startup — validate that sensors aren't in a contradictory state     //
  // ------------------------------------------------------------------ //
  case State::Startup:
    if (_boatDetected && _obstacleDetected) {
      // Multiple sensors blocked simultaneously is physically impossible
      _faultReason = FaultReason::InvalidStartupState;
      transitionTo(State::Fault);
    } else {
      transitionTo(State::Homing);
      startHomingMotor();
    }
    break;

  // ------------------------------------------------------------------ //
  // Homing — drive toward closed position until reed triggers, then     //
  // run motor for HOMING_SEAT_MS to press the bridge firmly into place  //
  // ------------------------------------------------------------------ //
  case State::Homing:
    if (_reedClosed) {
      if (!_homingSeatActive) {
        _homingSeatActive = true;
        _homingSeatTimer = millis();
        Serial.printf("[Homing] Reed triggered at pos=%d — seating for %lu ms\n",
                      _stepperPos, HOMING_SEAT_MS);
      }
      if (millis() - _homingSeatTimer >= HOMING_SEAT_MS) {
        Serial.println("[Homing] Seated — homing complete");
        stopMotor();
        _homingSeatActive = false;
        transitionTo(State::RaiseBarriers);
      }
    } else {
      _homingSeatActive = false;
      if (millis() - _logTimer >= 5000UL) {
        _logTimer = millis();
        Serial.printf("[Homing] Searching... pos=%d  elapsed=%lu ms\n",
                      _stepperPos, elapsed);
      }
      if (elapsed >= HOMING_TIMEOUT_MS) {
        Serial.printf("[Homing] TIMEOUT after %lu ms — entering Fault\n",
                      elapsed);
        stopMotor();
        _faultReason = FaultReason::HomingTimeout;
        transitionTo(State::Fault);
      }
    }
    break;

  // ------------------------------------------------------------------ //
  // IdleClosed — bridge seated, waiting for a boat                      //
  // ------------------------------------------------------------------ //
  case State::IdleClosed:
    if (millis() - _logTimer >= 3000UL) {
      _logTimer = millis();
      Serial.printf("[Sonar] E=%lu mm  W=%lu mm  boat=%d\n",
                    _sensors.getDistanceEastMm(), _sensors.getDistanceWestMm(),
                    (int)_boatDetected);
    }
    if (_boatDetected) {
      unsigned long sinceCycle = millis() - _lastCycleEndMs;
      if (_cooldownActive && sinceCycle < REOPEN_COOLDOWN_MS) {
        // Still cooling down after the last cycle — ignore the boat for now.
        if (millis() - _logTimer >= 3000UL) {
          _logTimer = millis();
          Serial.printf("[Bridge] Boat seen but in cooldown — %lu ms remaining\n",
                        REOPEN_COOLDOWN_MS - sinceCycle);
        }
      } else {
        _cooldownActive = false;
        transitionTo(State::BoatDetected);
      }
    } else if (!_reedClosed) {
      // Reed opened unexpectedly (e.g. vibration) — re-home
      transitionTo(State::Homing);
      startHomingMotor();
    }
    break;

  // ------------------------------------------------------------------ //
  // BoatDetected — boat must stay detected for BOAT_CONFIRM_MS to      //
  // trigger the sequence. If it disappears, stay here until             //
  // BOAT_CLEAR_MS elapses so a single noisy reading can't abort.       //
  // ------------------------------------------------------------------ //
  case State::BoatDetected:
    if (elapsed >= BOAT_CONFIRM_MS && _boatDetected) {
      transitionTo(State::WarningRoadTraffic);
      setTrafficLightsWarning(true);
    } else if (!_boatDetected && elapsed >= BOAT_CLEAR_MS) {
      transitionTo(State::IdleClosed);
    }
    break;

  // ------------------------------------------------------------------ //
  // WarningRoadTraffic — flash lights to alert road users               //
  // ------------------------------------------------------------------ //
  case State::WarningRoadTraffic:
    // Flash traffic lights at 500 ms intervals each tick.
    setTrafficLightsWarning((elapsed / 500UL) % 2 == 0);
    if (elapsed >= WARNING_DURATION_MS) {
      setTrafficLightsStop();
      transitionTo(State::WaitBridgeClear);
    }
    break;

  // ------------------------------------------------------------------ //
  // WaitBridgeClear — ensure no car is on the bridge before lowering    //
  // barriers. Timeout after 30 s → Fault.                              //
  // ------------------------------------------------------------------ //
  case State::WaitBridgeClear:
    if (!_carDetected) {
      transitionTo(State::LowerBarriers);
    } else if (elapsed >= WAIT_CLEAR_MS) {
      _faultReason = FaultReason::SafetyCheckFailed;
      transitionTo(State::Fault);
    }
    break;

  // ------------------------------------------------------------------ //
  // LowerBarriers — trigger on entry, then wait for BridgeMotion       //
  // ------------------------------------------------------------------ //
  case State::LowerBarriers:
    if (elapsed < 10UL) {
      lowerBarriers();
    }
    if (elapsed >= 50UL && !_motion.isBarrierMoving()) {
      transitionTo(State::WaterPrepRedGreen);
      setWaterLightsRedGreen();
    }
    break;

  // ------------------------------------------------------------------ //
  // WaterPrepRedGreen — signal water traffic to prepare (red+green)     //
  // ------------------------------------------------------------------ //
  case State::WaterPrepRedGreen:
    if (elapsed >= WATER_PREP_MS) {
      transitionTo(State::Opening);
      startOpeningMotor();
    }
    break;

  // ------------------------------------------------------------------ //
  // Opening — motor drives bridge to open position                       //
  // Fault if timeout or if reed still closed after full rotation         //
  // (motor stall / overload)                                            //
  // ------------------------------------------------------------------ //
  case State::Opening:
    if (elapsed >= BRIDGE_TIMEOUT_MS) {
      stopMotor();
      _faultReason = FaultReason::OpeningTimeout;
      transitionTo(State::Fault);
    } else if (!_motion.isStepperMoving()) {
      if (_reedClosed) {
        // Stepper finished but bridge never left closed position — stall
        _faultReason = FaultReason::MotorStall;
        transitionTo(State::Fault);
      } else {
        transitionTo(State::Open);
        setWaterLightsGreen();
      }
    }
    break;

  // ------------------------------------------------------------------ //
  // Open — bridge is fully open; wait for waterway to clear AND for the //
  // minimum hold time before initiating closing sequence                //
  // ------------------------------------------------------------------ //
  case State::Open:
    if (elapsed >= BRIDGE_WAIT_MS && !_boatDetected && !_obstacleDetected) {
      transitionTo(State::ClosingCheckClearance);
    }
    break;

  // ------------------------------------------------------------------ //
  // ClosingCheckClearance — final safety window before closing           //
  // ------------------------------------------------------------------ //
  case State::ClosingCheckClearance:
    if (_boatDetected || _obstacleDetected) {
      // Something entered the waterway — go back to full open wait
      transitionTo(State::Open);
    } else if (elapsed >= CLEARANCE_CHECK_MS) {
      transitionTo(State::Closing);
      startClosingMotor();
    }
    break;

  // ------------------------------------------------------------------ //
  // Closing — motor drives bridge back to closed position                //
  // Abort and re-open if IR blocked during close                        //
  // ------------------------------------------------------------------ //
  case State::Closing:
    if (_obstacleDetected) {
      // Boat/obstacle crossed while closing — reverse
      stopMotor();
      transitionTo(State::Opening);
      startOpeningMotor();
    } else if (elapsed >= BRIDGE_TIMEOUT_MS) {
      stopMotor();
      _faultReason = FaultReason::ClosingTimeout;
      transitionTo(State::Fault);
    } else if (_reedClosed) {
      stopMotor();
      // Cycle complete — arm the re-open cooldown so boats can't immediately
      // trigger another opening.
      _lastCycleEndMs = millis();
      _cooldownActive = true;
      transitionTo(State::RaiseBarriers);
    }
    break;

  // ------------------------------------------------------------------ //
  // RaiseBarriers — trigger on entry, then wait for BridgeMotion       //
  // ------------------------------------------------------------------ //
  case State::RaiseBarriers:
    if (elapsed < 10UL) {
      raiseBarriers();
    }
    if (elapsed >= 50UL && !_motion.isBarrierMoving()) {
      transitionTo(State::IdleClosed);
      setTrafficLightsIdle();
    }
    break;

  // ------------------------------------------------------------------ //
  // Fault — halted; press encoder button to reset and re-home            //
  // ------------------------------------------------------------------ //
  case State::Fault:
    if (_encoderSwPressed) {
      transitionTo(State::Homing);
      startHomingMotor();
    }
    break;
  }
}

// =============================================================================
// SENSOR READS
// Delegate to BridgeSensors; cached into _boatDetected etc. at top of update().
// =============================================================================

bool BridgeController::readBoatSensor() {
  // Boat detected from either approach direction.
  return _sensors.isBoatDetectedEast() || _sensors.isBoatDetectedWest();
}

bool BridgeController::readObstacleSensor() {
  return _sensors.isObstacleBlocking();
}

bool BridgeController::readReedSensor() { return _sensors.isReedClosed(); }

bool BridgeController::readCarDetected() { return _sensors.isWeightDetected(); }

int BridgeController::readStepperPosition() {
  // Encoder position is reset at the start of each homing/opening move,
  // providing a relative step count for the current motion segment.
  return static_cast<int>(_sensors.getEncoderPosition());
}

bool BridgeController::readEncoderSwitch() {
  return _sensors.isEncoderPressed();
}

// =============================================================================
// ACTUATORS — MOTOR
// =============================================================================

void BridgeController::startHomingMotor() {
  // Safety interlock: do not start stepper while barriers are in motion
  // (power budget constraint, see docs/features/bridge/power_analysis.md).
  if (_motion.isBarrierMoving())
    return;
  _homingSeatActive = false;
  _motion.stopAll();               // cancel any in-flight move
  _sensors.resetEncoderPosition(); // fresh position baseline
  // Positive direction physically closes the bridge (verified 2026-06-03).
  // The Homing state stops the motor after HOMING_SEAT_MS of reed-closed time.
  _motion.moveBy(FULL_ROTATION + 700);
}

void BridgeController::startOpeningMotor() {
  if (_motion.isBarrierMoving())
    return;
  _motion.stopAll(); // cancel any in-flight move (e.g. Closing reversal)
  _sensors.resetEncoderPosition(); // count steps from zero so Opening can check
                                   // >= FULL_ROTATION
  // Negative direction physically opens the bridge (verified 2026-06-03).
  // Slightly over-queue; stopped at FULL_ROTATION by state machine.
  _motion.moveBy(-(FULL_ROTATION * 2 + 500));
}

void BridgeController::startClosingMotor() {
  if (_motion.isBarrierMoving())
    return;
  _motion.stopAll();
  // Positive direction physically closes the bridge (verified 2026-06-03).
  // Closing stops on reed trigger, not encoder position.
  _motion.moveBy(FULL_ROTATION * 2 + 500);
}

void BridgeController::stopMotor() { _motion.stopAll(); }

// =============================================================================
// ACTUATORS — BARRIERS
// =============================================================================

void BridgeController::lowerBarriers() {
  // false = closed/lowered (road blocked for boat passage).
  // BridgeMotion handles the staggered Sequential Activation Guard internally.
  _motion.setBarriers(false);
}

void BridgeController::raiseBarriers() {
  // true = open/raised (road re-opened after bridge closes).
  _motion.setBarriers(true);
}

// =============================================================================
// ACTUATORS — SIGNALING
// =============================================================================

void BridgeController::setTrafficLightsIdle() {
  // Bridge is closed — road traffic green, boat traffic red.
  _signaling.setRoadTraffic(bridge::Color::Green);
  _signaling.setWaterTraffic(bridge::Color::Red);
}

void BridgeController::setTrafficLightsWarning(bool flashOn) {
  // flashOn toggles Yellow on/off to create the flashing warning pattern.
  _signaling.setRoadTraffic(flashOn ? bridge::Color::Yellow
                                    : bridge::Color::Off);
}

void BridgeController::setTrafficLightsStop() {
  // Bridge sequence in progress — road traffic must stop.
  _signaling.setRoadTraffic(bridge::Color::Red);
}

void BridgeController::setWaterLightsRedGreen() {
  // Preparation signal: bridge is about to open (Red = wait, approach slowly).
  // Full Red+Green simultaneous output requires a future BridgeSignaling API
  // extension (two independent water-light channels).
  _signaling.setWaterTraffic(bridge::Color::Red);
}

void BridgeController::setWaterLightsGreen() {
  // Bridge is fully open — waterway is clear to proceed.
  _signaling.setWaterTraffic(bridge::Color::Green);
}

} // namespace bridge