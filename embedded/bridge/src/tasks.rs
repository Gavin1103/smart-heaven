use anyhow::Result;
use embassy_sync::blocking_mutex::raw::CriticalSectionRawMutex;
use embassy_sync::mutex::Mutex;
use embassy_time::{Duration, Instant, Timer};
use log::{info, error, debug, warn};

use crate::state_machine::{BridgeState, FaultReason};
use crate::sensors::{DistanceSensor, ObstacleSensor, ReedSensor, Hx711};
use crate::encoder::Encoder;
use crate::stepper::{StepperPins, STEP_SEQUENCE};
use crate::servo_barrier::BarrierPair;
use crate::lights::TrafficLights;
use crate::buzzer::Buzzer;
use crate::config::*;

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

pub struct SharedState {
    pub sensors: Mutex<CriticalSectionRawMutex, SharedSensors>,
    pub bridge_state: Mutex<CriticalSectionRawMutex, BridgeState>,
}

pub async fn sensor_task(
    reed: ReedSensor<'_>,
    obstacle: ObstacleSensor<'_>,
    mut ds1: DistanceSensor<'_>,
    mut ds2: DistanceSensor<'_>,
    mut hx711: Hx711<'_>,
    shared: &SharedState,
) -> Result<()> {

    {
        let mut sensors = shared.sensors.lock().await;
        sensors.last_sensor_update = Instant::now();
    }

    let mut baseline: f32 = 0.0;
    let mut baseline_calibrated = false;

    let mut car_counter = 0;
    const CAR_THRESHOLD: f32 = 90.0;
    const SCALE_FACTOR: f32 = 0.76;

    let mut reed_samples: u8 = 0;
    let mut boat_samples: u8 = 0;
    let mut obs_samples: u8 = 0;
    let mut loop_counter: u32 = 0;
    loop {
        loop_counter += 1;
        if loop_counter % 20 == 0 {
            info!("[SENSOR LOOP] iteration {}", loop_counter);
        }

        let current_state = { *shared.bridge_state.lock().await };

        if !baseline_calibrated && matches!(current_state, BridgeState::IdleClosed) {
            info!("[HX711] Bridge closed. Starting baseline calibration...");
            let mut samples = 0;
            let calibration_start = Instant::now();
            while samples < 30 {
                    // Timeout after 5 seconds to prevent infinite blocking
                    if calibration_start.elapsed() > Duration::from_secs(5) {
                        warn!("[HX711] Calibration timeout! Using default baseline.");
                        baseline = 0.0;
                        break;
                    }
                    if let Ok(val) = hx711.read().await {
                        if val != 0 && val != -1 && val != 8388607 {
                            baseline += val as f32;
                            samples += 1;
                        }
                    }
                    // Keep sensor timestamp alive during calibration
                    {
                        let mut sensors = shared.sensors.lock().await;
                        sensors.last_sensor_update = Instant::now();
                    }
                    Timer::after(Duration::from_millis(10)).await;
                }
                if samples > 0 {
                    baseline /= samples as f32;
                }
            baseline_calibrated = true;
            info!("[HX711] Baseline calibrated: {} ({} samples)", baseline, samples);
        }

        let obs_blocked_this_cycle = obstacle.is_blocked();
        if obs_blocked_this_cycle {
            obs_samples = obs_samples.saturating_add(1);
        } else {
            obs_samples = obs_samples.saturating_sub(1);
        }
        let obs_blocked = obs_samples >= 2;

        let current_reed = reed.is_closed();
        if current_reed {
            reed_samples = reed_samples.saturating_add(1);
        } else {
            reed_samples = 0;
        }
        let reed_is_closed = reed_samples >= 2;

        let is_moving = matches!(current_state,
            BridgeState::Homing(_) |
            BridgeState::Opening(_) |
            BridgeState::Closing(_) |
            BridgeState::LowerBarriers(_) |
            BridgeState::RaiseBarriers(_)
        );

        if !is_moving {
            let dist1 = ds1.measure_distance_mm().await?;
            let dist2 = ds2.measure_distance_mm().await?;

            if loop_counter % 20 == 0 {
                info!("[SENSOR] ds1={:?}mm, ds2={:?}mm, obs={}", dist1, dist2, obs_blocked);
            }

            let boat_this_cycle =
                dist1.map(|d| d > 0 && d < BOAT_DETECTION_DISTANCE_MM).unwrap_or(false) ||
                    dist2.map(|d| d > 0 && d < BOAT_DETECTION_DISTANCE_MM).unwrap_or(false);

            // Debounce boat detection (require 2 consecutive readings)
            if boat_this_cycle {
                boat_samples = boat_samples.saturating_add(1);
            } else {
                boat_samples = boat_samples.saturating_sub(1);  // Slow decay instead of immediate reset
            }
        } else if loop_counter % 20 == 0 {
            info!("[SENSOR] Skipping HC-SR04 due to power constraints (state: {:?})", current_state);
        }

        let boat_detected = boat_samples >= 2;

        let mut car_detected = false;
        if baseline_calibrated {
            if let Ok(val) = hx711.read().await {
                if val != 0 && val != -1 && val != 8388607 {
                    let current_raw = val as f32;
                    let diff = (current_raw - baseline).abs();
                    let grams = diff / SCALE_FACTOR;

                    if grams > CAR_THRESHOLD {
                        car_counter += 1;
                    } else {
                        car_counter = 0;
                        // The Drift Killer: constantly pull baseline to current if empty
                        baseline = (baseline * 0.8) + (current_raw * 0.2);
                    }

                    if car_counter >= 3 {
                        car_detected = true;
                    }
                }
            }
        }

        {
            let mut sensors = shared.sensors.lock().await;
            sensors.boat_detected = boat_detected;
            sensors.obstacle_detected = obs_blocked;
            sensors.reed_closed = reed_is_closed;
            sensors.car_detected = car_detected;
            sensors.last_sensor_update = Instant::now();
        }

        Timer::after(Duration::from_millis(50)).await;
    }
}

pub async fn motion_task(
    mut stepper: StepperPins<'_>,
    mut barriers: BarrierPair<'_>,
    mut encoder: Encoder<'_>,
    shared: &SharedState,
) -> Result<()> {
    let mut seq_idx: usize = 0;
    let mut last_state = BridgeState::Startup;
    let mut step_counter: u32 = 0;

    loop {
        encoder.update();
        let enc_pos = encoder.get_position();

        let state = { *shared.bridge_state.lock().await };

        if state != last_state {
            info!("[MOTION] State changed to: {:?}", state);
            // Handle state transitions for internal vars
            if matches!(last_state, BridgeState::Homing(_)) && matches!(state, BridgeState::IdleClosed) {
                encoder.reset_position(0);
                let mut s = shared.sensors.lock().await;
                s.stepper_pos = 0;
            }
            if matches!(last_state, BridgeState::Closing(_)) && matches!(state, BridgeState::RaiseBarriers(_)) {
                encoder.reset_position(0);
                let mut s = shared.sensors.lock().await;
                s.stepper_pos = 0;
            }
            last_state = state;
        }

        match state {
            BridgeState::Homing(_) => {
                stepper.apply_step(&STEP_SEQUENCE[seq_idx])?;
                seq_idx = (seq_idx + 1) % 8;  // FORWARD = closing
                let mut s = shared.sensors.lock().await;
                s.stepper_pos -= 1;
                step_counter += 1;
                if step_counter % 1000 == 0 {
                    info!("[MOTION] Homing: {} steps, stepper_pos={}", step_counter, s.stepper_pos);
                }
                barriers.stop()?;
            }
            BridgeState::Opening(_) => {
                stepper.apply_step(&STEP_SEQUENCE[seq_idx])?;
                seq_idx = if seq_idx == 0 { 7 } else { seq_idx - 1 };  // REVERSED = opening
                let mut s = shared.sensors.lock().await;
                s.stepper_pos += 1;
                step_counter += 1;
                if step_counter % 1000 == 0 {
                    info!("[MOTION] Opening: {} steps, stepper_pos={}", step_counter, s.stepper_pos);
                }
                barriers.stop()?;
            }
            BridgeState::Closing(_) => {
                stepper.apply_step(&STEP_SEQUENCE[seq_idx])?;
                seq_idx = (seq_idx + 1) % 8;  // FORWARD = closing
                let mut s = shared.sensors.lock().await;
                s.stepper_pos -= 1;
                barriers.stop()?;
            }
            BridgeState::LowerBarriers(_) => {
                stepper.stop()?;
                barriers.close().await?;
            }
            BridgeState::RaiseBarriers(_) => {
                stepper.stop()?;
                barriers.open().await?;
            }
            BridgeState::IdleClosed | BridgeState::BoatDetected(_) => {
                // Bridge closed, barriers should be UP (open) to allow road traffic
                stepper.stop()?;
                barriers.open().await?;
            }
            _ => {
                stepper.stop()?;
                barriers.stop()?;
            }
        }

        {
            let mut s = shared.sensors.lock().await;
            s.encoder_pos = enc_pos;
            s.encoder_sw_pressed = encoder.is_pressed();
        }

        Timer::after(STEP_INTERVAL).await;
    }
}

pub async fn light_task(
    mut lights: TrafficLights<'_>,
    shared: &SharedState,
) -> Result<()> {
    loop {
        let state = { *shared.bridge_state.lock().await };
        let should_be_on = (Instant::now().as_millis() / FLASH_TICK_MS) % 2 == 0;
        let fast_flash = (Instant::now().as_millis() / (FLASH_TICK_MS / 2)) % 2 == 0;

        match state {
            BridgeState::Startup | BridgeState::IdleClosed | BridgeState::BoatDetected(_) => {
                lights.set_idle()?;
            }
            BridgeState::Homing(_) | BridgeState::WarningRoadTraffic(_) | BridgeState::LowerBarriers(_) |
            BridgeState::WaitBridgeClear(_) |
            BridgeState::Opening(_) | BridgeState::ClosingCheckClearance(_) | BridgeState::Closing(_) | 
            BridgeState::RaiseBarriers(_) => {
                lights.set_warning(should_be_on)?;
            }
            BridgeState::Fault(_) => {
                lights.set_warning(fast_flash)?;
            }
            BridgeState::WaterPrepRedGreen(_) => {
                lights.set_prep()?;
            }
            BridgeState::Open(_) => {
                lights.set_open(should_be_on)?;
            }
        }

        Timer::after(Duration::from_millis(100)).await;
    }
}

pub async fn buzzer_task(
    mut buzzer: Buzzer<'_>,
    shared: &SharedState,
) -> Result<()> {
    loop {
        let state = { *shared.bridge_state.lock().await };
        let should_be_on = (Instant::now().as_millis() / FLASH_TICK_MS) % 2 == 0;

        match state {
            BridgeState::WarningRoadTraffic(_) | BridgeState::LowerBarriers(_) | BridgeState::WaitBridgeClear(_) => {
                buzzer.set_on(should_be_on)?;
            }
            BridgeState::Fault(_) => {
                buzzer.set_on(true)?;
                Timer::after(Duration::from_millis(50)).await;
                buzzer.set_on(false)?;
                Timer::after(Duration::from_millis(50)).await;
                buzzer.set_on(true)?;
                Timer::after(Duration::from_millis(50)).await;
                buzzer.set_on(false)?;
                Timer::after(Duration::from_millis(300)).await;
            }
            _ => {
                buzzer.set_on(false)?;
            }
        }

        Timer::after(Duration::from_millis(100)).await;
    }
}

pub async fn coordinator_task(shared: &SharedState) -> Result<()> {
    let mut last_logged_state: Option<BridgeState> = None;
    let mut log_counter: u32 = 0;
    let mut reed_trigger_pos: Option<i32> = None;

    loop {
        let (sensors, current_state) = {
            let s = shared.sensors.lock().await;
            let st = shared.bridge_state.lock().await;
            (*s, *st)
        };

        let mut next_state = current_state;

        if last_logged_state != Some(current_state) {
            info!("[FSM] State changed to: {:?}", current_state);
            last_logged_state = Some(current_state);
        }

        log_counter += 1;
        if log_counter >= 20 {
            log_counter = 0;
            debug!(
                "[SENSORS] boat={}, obstacle={}, reed={}, car={}, enc={}, step={}, last_update={}ms ago",
                sensors.boat_detected,
                sensors.obstacle_detected,
                sensors.reed_closed,
                sensors.car_detected,
                sensors.encoder_pos,
                sensors.stepper_pos,
                sensors.last_sensor_update.elapsed().as_millis()
            );
        }

        if !matches!(current_state, BridgeState::Startup | BridgeState::Homing(_)) {
            if sensors.last_sensor_update.elapsed() > SENSOR_READ_TIMEOUT {
                if !matches!(current_state, BridgeState::Fault(FaultReason::SensorReadTimeout)) {
                    error!(
                        "SENSOR READ TIMEOUT! last_update was {}ms ago. Entering fault state.",
                        sensors.last_sensor_update.elapsed().as_millis()
                    );
                    next_state = BridgeState::Fault(FaultReason::SensorReadTimeout);
                }
            }
        }

        match current_state {
            BridgeState::Startup => {
                info!("Bridge starting up...");
                info!(
                    "[STARTUP] boat={}, obstacle={}, reed={}",
                    sensors.boat_detected, sensors.obstacle_detected, sensors.reed_closed
                );
                // Check for invalid startup position
                if sensors.boat_detected && sensors.obstacle_detected {
                    error!("Invalid startup position: multiple sensors blocked!");
                    next_state = BridgeState::Fault(FaultReason::InvalidStartupState);
                } else {
                    info!("[STARTUP] -> Homing");
                    next_state = BridgeState::Homing(Instant::now());
                }
            }

            BridgeState::Homing(start_time) => {
                if sensors.reed_closed {
                    if reed_trigger_pos.is_none() {
                        reed_trigger_pos = Some(sensors.stepper_pos);
                        info!("[HOMING] Reed triggered at {}. Seating bridge for {} more steps...", sensors.stepper_pos, HOMING_EXTRA_STEPS);
                    }
                    // Continue stepping a bit more to fully seat the bridge
                    if sensors.stepper_pos > reed_trigger_pos.unwrap() - HOMING_EXTRA_STEPS {
                        // Still settling, don't transition yet
                    } else {
                        info!("[HOMING] Reed closed and seated! Home reached after {}ms", start_time.elapsed().as_millis());
                        next_state = BridgeState::IdleClosed;
                        reed_trigger_pos = None;
                    }
                } else {
                    reed_trigger_pos = None;
                    if start_time.elapsed() >= HOMING_TIMEOUT {
                        error!("[HOMING] Timeout after {}ms! reed_closed={}", start_time.elapsed().as_millis(), sensors.reed_closed);
                        next_state = BridgeState::Fault(FaultReason::HomingTimeout);
                    }
                }
            }
            BridgeState::IdleClosed => {
                if sensors.boat_detected {
                    info!("Boat detected!");
                    next_state = BridgeState::BoatDetected(Instant::now());
                } else if !sensors.reed_closed {
                    warn!("[IDLE] Reed opened unexpectedly! Homing...");
                    next_state = BridgeState::Homing(Instant::now());
                }
            }

            BridgeState::BoatDetected(start_time) => {
                if !sensors.boat_detected {
                    info!("Boat disappeared, returning to Idle.");
                    next_state = BridgeState::IdleClosed;
                } else if start_time.elapsed() >= BOAT_DETECTION_CONFIRMATION {
                    next_state = BridgeState::WarningRoadTraffic(Instant::now());
                }
            }

            BridgeState::WarningRoadTraffic(start_time) => {
                if start_time.elapsed() >= WARNING_DURATION {
                    info!("Lowering barriers...");
                    next_state = BridgeState::LowerBarriers(Instant::now());
                }
            }

            BridgeState::LowerBarriers(start_time) => {
                if start_time.elapsed() >= BARRIER_MOVE_DURATION {
                    info!("Barriers closed. Checking for cars on bridge...");
                    next_state = BridgeState::WaitBridgeClear(Instant::now());
                }
            }

            BridgeState::WaitBridgeClear(start_time) => {
                if !sensors.car_detected {
                    info!("Bridge clear! Preparing water lights.");
                    next_state = BridgeState::WaterPrepRedGreen(Instant::now());
                } else if start_time.elapsed() >= Duration::from_secs(30) {
                    // Fail-safe: If a car is stuck for 30s, go to fault
                    error!("Bridge blocked by weight for too long!");
                    next_state = BridgeState::Fault(FaultReason::SafetyCheckFailed);
                }
            }

            BridgeState::WaterPrepRedGreen(start_time) => {
                if start_time.elapsed() >= WATER_PREP_DURATION {
                    info!("Opening bridge...");
                    next_state = BridgeState::Opening(Instant::now());
                }
            }

            BridgeState::Opening(start_time) => {
                if start_time.elapsed() >= BRIDGE_TIMEOUT {
                    next_state = BridgeState::Fault(FaultReason::OpeningTimeout);
                } else if sensors.stepper_pos >= FULL_ROTATION {
                    info!("Bridge open! stepper_pos={}", sensors.stepper_pos);
                    next_state = BridgeState::Open(Instant::now());
                }
                // TEMPORARILY DISABLED: Stall detection needs encoder calibration
                // else {
                //     let expected_encoder = (sensors.stepper_pos * ENCODER_FULL_ROTATION) / FULL_ROTATION;
                //     if (sensors.encoder_pos - expected_encoder).abs() > ENCODER_STALL_THRESHOLD {
                //         next_state = BridgeState::Fault(FaultReason::StallDuringOpening);
                //     }
                // }
            }

            BridgeState::Open(start_time) => {
                if sensors.boat_detected || sensors.obstacle_detected {
                    // Only reset timer if we've already been waiting for a while
                    // This prevents spamming state changes while boat/obstacle persists
                    if start_time.elapsed() >= Duration::from_millis(500) {
                        info!("[FSM] Resetting Open wait because: boat={}, obs={}", sensors.boat_detected, sensors.obstacle_detected);
                        next_state = BridgeState::Open(Instant::now()); // Reset wait
                    }
                    // Otherwise, stay in current state without resetting
                } else if start_time.elapsed() >= BRIDGE_WAIT_DURATION {
                    info!("Clear. Checking clearance...");
                    next_state = BridgeState::ClosingCheckClearance(Instant::now());
                }
            }

            BridgeState::ClosingCheckClearance(start_time) => {
                if sensors.obstacle_detected {
                    next_state = BridgeState::Open(Instant::now());
                } else if start_time.elapsed() >= CLEARANCE_CHECK_DURATION {
                    info!("Clearance OK. Closing...");
                    next_state = BridgeState::Closing(Instant::now());
                }
            }

            BridgeState::Closing(start_time) => {
                if sensors.boat_detected || sensors.obstacle_detected {
                    info!("Safety Trigger! Re-opening...");
                    next_state = BridgeState::Opening(Instant::now());
                    reed_trigger_pos = None;
                } else if start_time.elapsed() >= BRIDGE_TIMEOUT {
                    next_state = BridgeState::Fault(FaultReason::ClosingTimeout);
                    reed_trigger_pos = None;
                } else if sensors.reed_closed {
                    if reed_trigger_pos.is_none() {
                        reed_trigger_pos = Some(sensors.stepper_pos);
                        info!("[CLOSING] Reed triggered at {}. Seating bridge for {} more steps...", sensors.stepper_pos, HOMING_EXTRA_STEPS);
                    }
                    if sensors.stepper_pos > reed_trigger_pos.unwrap() - HOMING_EXTRA_STEPS {
                        // Still settling
                    } else {
                        info!("Bridge closed and seated.");
                        next_state = BridgeState::RaiseBarriers(Instant::now());
                        reed_trigger_pos = None;
                    }
                } else {
                    reed_trigger_pos = None;
                }
                // TEMPORARILY DISABLED: Stall detection needs encoder calibration
                // else {
                //     let expected_encoder = (sensors.stepper_pos * ENCODER_FULL_ROTATION) / FULL_ROTATION;
                //     if (sensors.encoder_pos - expected_encoder).abs() > ENCODER_STALL_THRESHOLD {
                //         next_state = BridgeState::Fault(FaultReason::StallDuringClosing);
                //     }
                // }
            }

            BridgeState::RaiseBarriers(start_time) => {
                if start_time.elapsed() >= BARRIER_MOVE_DURATION {
                    info!("Barriers open. Returning to Idle.");
                    next_state = BridgeState::IdleClosed;
                }
            }

            BridgeState::Fault(ref reason) => {
                // In a real system, we might stay here until a reset button is pressed.
                if sensors.encoder_sw_pressed {
                    info!("Reset button pressed. Recovering from fault: {:?}", reason);
                    next_state = BridgeState::Startup;
                    // Debounce wait
                    Timer::after(Duration::from_millis(500)).await;
                }
            }
        }

        if next_state != current_state {
            let mut st = shared.bridge_state.lock().await;
            *st = next_state;
            reed_trigger_pos = None;
        }

        Timer::after(Duration::from_millis(50)).await;
    }
}
