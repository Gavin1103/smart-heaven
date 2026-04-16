#include "BridgeController.h"

BridgeController::BridgeController(I2CManager& bus, uint8_t address)
    : _bus(bus), _address(address) {}

bool BridgeController::begin() {
    // TODO: perform any one-time hardware initialisation via _bus (e.g. set I2C addresses, reset peripherals)
    transitionTo(State::Startup);
    return true;
}

// -----------------------------------------------------------------------------
// transitionTo — records entry time so every state can use millis()-based timing
// -----------------------------------------------------------------------------
void BridgeController::transitionTo(State newState) {
    _currentState = newState;
    _stateTimer   = millis();
}

// -----------------------------------------------------------------------------
// update — called every loop tick; must NEVER block
// Translated from BridgeState::next() in legacy/bridge/src/state_machine.rs
// -----------------------------------------------------------------------------
void BridgeController::update() {
    // Refresh sensor cache once per tick
    _boatDetected     = readBoatSensor();
    _obstacleDetected = readObstacleSensor();
    _reedClosed       = readReedSensor();
    _carDetected      = readCarDetected();
    _stepperPos       = readStepperPosition();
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
                _reedTriggerPosSet = false;
                transitionTo(State::Homing);
                startHomingMotor();
            }
            break;

        // ------------------------------------------------------------------ //
        // Homing — drive toward closed position until reed triggers, then     //
        // seat the bridge HOMING_EXTRA_STEPS further to ensure firm contact   //
        // ------------------------------------------------------------------ //
        case State::Homing:
            if (_reedClosed) {
                if (!_reedTriggerPosSet) {
                    _reedTriggerPos    = _stepperPos;
                    _reedTriggerPosSet = true;
                }
                if (_stepperPos <= _reedTriggerPos - HOMING_EXTRA_STEPS) {
                    stopMotor();
                    _reedTriggerPosSet = false;
                    transitionTo(State::IdleClosed);
                    setTrafficLightsIdle();
                }
            } else {
                // Reed not yet triggered — reset sub-state and check timeout
                _reedTriggerPosSet = false;
                if (elapsed >= HOMING_TIMEOUT_MS) {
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
            if (_boatDetected) {
                transitionTo(State::BoatDetected);
            } else if (!_reedClosed) {
                // Reed opened unexpectedly (e.g. vibration) — re-home
                _reedTriggerPosSet = false;
                transitionTo(State::Homing);
                startHomingMotor();
            }
            break;

        // ------------------------------------------------------------------ //
        // BoatDetected — debounce: boat must stay detected for BOAT_CONFIRM_MS//
        // ------------------------------------------------------------------ //
        case State::BoatDetected:
            if (!_boatDetected) {
                // Boat disappeared before confirmation window — abort
                transitionTo(State::IdleClosed);
            } else if (elapsed >= BOAT_CONFIRM_MS) {
                transitionTo(State::WarningRoadTraffic);
                setTrafficLightsWarning(true);
                setBuzzer(true);
            }
            break;

        // ------------------------------------------------------------------ //
        // WarningRoadTraffic — flash lights to alert road users               //
        // ------------------------------------------------------------------ //
        case State::WarningRoadTraffic:
            // Light flashing is driven by setTrafficLightsWarning(); call it
            // each tick so the caller can manage flash timing internally.
            if (elapsed >= WARNING_DURATION_MS) {
                setBuzzer(false);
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
                lowerBarriers();
            } else if (elapsed >= WAIT_CLEAR_MS) {
                _faultReason = FaultReason::SafetyCheckFailed;
                transitionTo(State::Fault);
            }
            break;

        // ------------------------------------------------------------------ //
        // LowerBarriers — wait for servo travel to complete                   //
        // ------------------------------------------------------------------ //
        case State::LowerBarriers:
            if (elapsed >= BARRIER_MOVE_MS) {
                stopBarriers();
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
            } else if (_stepperPos >= FULL_ROTATION) {
                if (_reedClosed) {
                    // Full rotation completed but bridge never left closed pos
                    stopMotor();
                    _faultReason = FaultReason::MotorStall;
                    transitionTo(State::Fault);
                } else {
                    stopMotor();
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
                transitionTo(State::Opening);
                startOpeningMotor();
            } else if (elapsed >= BRIDGE_TIMEOUT_MS) {
                stopMotor();
                _faultReason = FaultReason::ClosingTimeout;
                transitionTo(State::Fault);
            } else if (_reedClosed) {
                stopMotor();
                transitionTo(State::RaiseBarriers);
                raiseBarriers();
            }
            break;

        // ------------------------------------------------------------------ //
        // RaiseBarriers — wait for servo travel to complete                   //
        // ------------------------------------------------------------------ //
        case State::RaiseBarriers:
            if (elapsed >= BARRIER_MOVE_MS) {
                stopBarriers();
                transitionTo(State::IdleClosed);
                setTrafficLightsIdle();
            }
            break;

        // ------------------------------------------------------------------ //
        // Fault — halted; press encoder button to reset and re-home            //
        // ------------------------------------------------------------------ //
        case State::Fault:
            if (_encoderSwPressed) {
                _reedTriggerPosSet = false;
                transitionTo(State::Homing);
                startHomingMotor();
            }
            break;
    }
}

// =============================================================================
// SENSOR STUBS
// Replace each body with a real I2C read via _bus at the appropriate address.
// =============================================================================

bool BridgeController::readBoatSensor() {
    // TODO: read ultrasonic distance sensor via _bus
    //   uint32_t dist_mm = _bus.readUltrasonic(_address, BOAT_SENSOR_REG);
    //   return dist_mm < BOAT_DETECTION_DISTANCE_MM;
    return false;
}

bool BridgeController::readObstacleSensor() {
    // TODO: read IR obstacle sensor via _bus
    //   return _bus.readDigital(_address, IR_OBSTACLE_REG);
    return false;
}

bool BridgeController::readReedSensor() {
    // TODO: read reed switch via _bus
    //   return _bus.readDigital(_address, REED_SENSOR_REG);
    return false;
}

bool BridgeController::readCarDetected() {
    // TODO: read weight / IR car-presence sensor via _bus
    //   return _bus.readDigital(_address, CAR_SENSOR_REG);
    return false;
}

int BridgeController::readStepperPosition() {
    // TODO: read stepper position counter from motor driver via _bus
    //   return _bus.readInt16(_address, STEPPER_POS_REG);
    return _stepperPos;  // return cached value until real read is wired up
}

bool BridgeController::readEncoderSwitch() {
    // TODO: read rotary encoder push-button via _bus
    //   return _bus.readDigital(_address, ENCODER_SW_REG);
    return false;
}

// =============================================================================
// ACTUATOR STUBS
// Replace each body with a real I2C command via _bus.
// =============================================================================

void BridgeController::startHomingMotor() {
    // TODO: send "move toward closed position" command to stepper driver via _bus
    //   _bus.writeCommand(_address, STEPPER_CMD_REG, CMD_HOMING);
}

void BridgeController::startOpeningMotor() {
    // TODO: send "move to open position" command to stepper driver via _bus
    //   _bus.writeCommand(_address, STEPPER_CMD_REG, CMD_OPEN);
}

void BridgeController::startClosingMotor() {
    // TODO: send "move to closed position" command to stepper driver via _bus
    //   _bus.writeCommand(_address, STEPPER_CMD_REG, CMD_CLOSE);
}

void BridgeController::stopMotor() {
    // TODO: de-energize all stepper coils to prevent overheating
    //   _bus.writeCommand(_address, STEPPER_CMD_REG, CMD_STOP);
}

void BridgeController::lowerBarriers() {
    // TODO: command servo barrier pair to lower via _bus
    //   _bus.writeCommand(_address, BARRIER_CMD_REG, CMD_BARRIER_DOWN);
}

void BridgeController::raiseBarriers() {
    // TODO: command servo barrier pair to raise via _bus
    //   _bus.writeCommand(_address, BARRIER_CMD_REG, CMD_BARRIER_UP);
}

void BridgeController::stopBarriers() {
    // TODO: stop servo barrier pair via _bus
    //   _bus.writeCommand(_address, BARRIER_CMD_REG, CMD_BARRIER_STOP);
}

void BridgeController::setTrafficLightsIdle() {
    // TODO: set shift register to "green for road traffic" via _bus
    //   _bus.writeCommand(_address, LIGHTS_CMD_REG, LIGHTS_IDLE);
}

void BridgeController::setTrafficLightsWarning(bool flashOn) {
    // TODO: toggle amber/flash state via _bus
    //   uint8_t state = flashOn ? LIGHTS_WARN_ON : LIGHTS_WARN_OFF;
    //   _bus.writeCommand(_address, LIGHTS_CMD_REG, state);
    (void)flashOn;
}

void BridgeController::setTrafficLightsStop() {
    // TODO: set traffic lights to red (road stopped) via _bus
    //   _bus.writeCommand(_address, LIGHTS_CMD_REG, LIGHTS_STOP);
}

void BridgeController::setWaterLightsRedGreen() {
    // TODO: set water traffic lights to red+green (preparation signal) via _bus
    //   _bus.writeCommand(_address, WATER_LIGHTS_REG, WATER_PREP);
}

void BridgeController::setWaterLightsGreen() {
    // TODO: set water traffic lights to green (bridge open, proceed) via _bus
    //   _bus.writeCommand(_address, WATER_LIGHTS_REG, WATER_OPEN);
}

void BridgeController::setBuzzer(bool on) {
    // TODO: toggle buzzer via _bus
    //   _bus.writeCommand(_address, BUZZER_REG, on ? 1 : 0);
    (void)on;
}
