#![allow(dead_code)]
use crate::config::*;
use embassy_time::{Duration, Instant};
use log::{error, info, warn};

#[derive(Debug, Clone, Copy)]
pub struct SharedSensors {
    pub boat_detected: bool,
    pub obstacle_detected: bool,
    pub reed_closed: bool,
    pub car_detected: bool,
    pub encoder_pos: i32,
    pub stepper_pos: i32,
    pub encoder_sw_pressed: bool,
    pub last_sensor_update: Instant,
}

impl Default for SharedSensors {
    fn default() -> Self {
        Self {
            boat_detected: false,
            obstacle_detected: false,
            reed_closed: false,
            car_detected: false,
            encoder_pos: 0,
            stepper_pos: 0,
            encoder_sw_pressed: false,
            last_sensor_update: Instant::now(),
        }
    }
}


#[derive(Debug, Clone, Copy, PartialEq)]
pub enum FaultReason {
    HomingTimeout,
    OpeningTimeout,
    ClosingTimeout,
    InvalidStartupState,
    SafetyCheckFailed,
    SensorReadTimeout,
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum BridgeState {
    Startup,
    Homing(Instant),
    IdleClosed,
    BoatDetected(Instant),
    WarningRoadTraffic(Instant),
    LowerBarriers(Instant),
    WaitBridgeClear(Instant),
    WaterPrepRedGreen(Instant),
    Opening(Instant),
    Open(Instant),
    ClosingCheckClearance(Instant),
    Closing(Instant),
    RaiseBarriers(Instant),
    Fault(FaultReason),
}

impl BridgeState {
    pub fn next(
        &self,
        sensors: &SharedSensors,
        reed_trigger_pos: &mut Option<i32>,
        now: Instant,
    ) -> BridgeState {
        let mut next_state = *self;

        match *self {
            BridgeState::Startup => {
                if sensors.boat_detected && sensors.obstacle_detected {
                    error!("Invalid startup position: multiple sensors blocked!");
                    next_state = BridgeState::Fault(FaultReason::InvalidStartupState);
                } else {
                    info!("[STARTUP] -> Homing");
                    next_state = BridgeState::Homing(now);
                }
            }

            BridgeState::Homing(start_time) => {
                if sensors.reed_closed {
                    if reed_trigger_pos.is_none() {
                        *reed_trigger_pos = Some(sensors.stepper_pos);
                        info!(
                            "[HOMING] Reed triggered at {}. Seating bridge for {} more steps...",
                            sensors.stepper_pos, HOMING_EXTRA_STEPS
                        );
                    }
                    if sensors.stepper_pos <= reed_trigger_pos.unwrap() - HOMING_EXTRA_STEPS {
                        info!(
                            "[HOMING] Reed closed and seated! Home reached after {}ms",
                            now.duration_since(start_time).as_millis()
                        );
                        next_state = BridgeState::IdleClosed;
                        *reed_trigger_pos = None;
                    }
                } else {
                    *reed_trigger_pos = None;
                    if now.duration_since(start_time) >= HOMING_TIMEOUT {
                        error!(
                            "[HOMING] Timeout after {}ms! reed_closed={}",
                            now.duration_since(start_time).as_millis(),
                            sensors.reed_closed
                        );
                        next_state = BridgeState::Fault(FaultReason::HomingTimeout);
                    }
                }
            }

            BridgeState::IdleClosed => {
                if sensors.boat_detected {
                    info!("Boat detected!");
                    next_state = BridgeState::BoatDetected(now);
                } else if !sensors.reed_closed {
                    warn!("[IDLE] Reed opened unexpectedly! Homing...");
                    next_state = BridgeState::Homing(now);
                }
            }

            BridgeState::BoatDetected(start_time) => {
                if !sensors.boat_detected {
                    info!("Boat disappeared, returning to Idle.");
                    next_state = BridgeState::IdleClosed;
                } else if now.duration_since(start_time) >= BOAT_DETECTION_CONFIRMATION {
                    next_state = BridgeState::WarningRoadTraffic(now);
                }
            }

            BridgeState::WarningRoadTraffic(start_time) => {
                if now.duration_since(start_time) >= WARNING_DURATION {
                    info!("Lowering barriers...");
                    next_state = BridgeState::LowerBarriers(now);
                }
            }

            BridgeState::LowerBarriers(start_time) => {
                if now.duration_since(start_time) >= BARRIER_MOVE_DURATION {
                    info!("Barriers closed. Checking for cars on bridge...");
                    next_state = BridgeState::WaitBridgeClear(now);
                }
            }

            BridgeState::WaitBridgeClear(start_time) => {
                if !sensors.car_detected {
                    info!("Bridge clear! Preparing water lights.");
                    next_state = BridgeState::WaterPrepRedGreen(now);
                } else if now.duration_since(start_time) >= Duration::from_secs(30) {
                    error!("Bridge blocked by weight for too long!");
                    next_state = BridgeState::Fault(FaultReason::SafetyCheckFailed);
                }
            }

            BridgeState::WaterPrepRedGreen(start_time) => {
                if now.duration_since(start_time) >= WATER_PREP_DURATION {
                    info!("Opening bridge...");
                    next_state = BridgeState::Opening(now);
                }
            }

            BridgeState::Opening(start_time) => {
                if now.duration_since(start_time) >= BRIDGE_TIMEOUT {
                    next_state = BridgeState::Fault(FaultReason::OpeningTimeout);
                } else if sensors.stepper_pos >= FULL_ROTATION {
                    info!("Bridge open! stepper_pos={}", sensors.stepper_pos);
                    next_state = BridgeState::Open(now);
                }
            }

            BridgeState::Open(start_time) => {
                if sensors.boat_detected || sensors.obstacle_detected {
                    if now.duration_since(start_time) >= Duration::from_millis(500) {
                        info!(
                            "[FSM] Resetting Open wait because: boat={}, obs={}",
                            sensors.boat_detected, sensors.obstacle_detected
                        );
                        next_state = BridgeState::Open(now);
                    }
                } else if now.duration_since(start_time) >= BRIDGE_WAIT_DURATION {
                    info!("Checking clearance for closing...");
                    next_state = BridgeState::ClosingCheckClearance(now);
                }
            }

            BridgeState::ClosingCheckClearance(start_time) => {
                if sensors.boat_detected || sensors.obstacle_detected {
                    info!("[FSM] Boat/Obstacle during clearance check, re-opening wait.");
                    next_state = BridgeState::Open(now);
                } else if now.duration_since(start_time) >= CLEARANCE_CHECK_DURATION {
                    info!("Closing bridge...");
                    next_state = BridgeState::Closing(now);
                }
            }

            BridgeState::Closing(start_time) => {
                if sensors.obstacle_detected {
                    info!("OBSTACLE DETECTED while closing! Re-opening.");
                    next_state = BridgeState::Opening(now);
                } else if now.duration_since(start_time) >= BRIDGE_TIMEOUT {
                    next_state = BridgeState::Fault(FaultReason::ClosingTimeout);
                } else if sensors.reed_closed {
                    info!("Bridge seated! Raising barriers.");
                    next_state = BridgeState::RaiseBarriers(now);
                }
            }

            BridgeState::RaiseBarriers(start_time) => {
                if now.duration_since(start_time) >= BARRIER_MOVE_DURATION {
                    info!("Barriers raised. Idle.");
                    next_state = BridgeState::IdleClosed;
                }
            }

            BridgeState::Fault(_) => {
                if sensors.encoder_sw_pressed {
                    info!("Reset button pressed, homing...");
                    next_state = BridgeState::Homing(now);
                }
            }
        }

        next_state
    }
}
