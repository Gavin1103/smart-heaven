#![cfg(all(not(feature = "hil"), not(feature = "hardware_tests")))]
use anyhow::Result;
use embassy_sync::blocking_mutex::raw::CriticalSectionRawMutex;
use embassy_sync::mutex::Mutex;
use embassy_time::{Duration, Instant, Timer};
use log::{debug, error, info, warn};

use crate::config::*;
use crate::state_machine::{BridgeState, FaultReason, SharedSensors};

impl Default for SharedState {
    fn default() -> Self {
        Self {
            sensors: Mutex::new(SharedSensors::default()),
            bridge_state: Mutex::new(BridgeState::Startup),
        }
    }
}

pub struct SharedState {
    pub sensors: Mutex<CriticalSectionRawMutex, SharedSensors>,
    pub bridge_state: Mutex<CriticalSectionRawMutex, BridgeState>,
}

use crate::traits::*;

/// Continuous task to sample all sensors and update the shared state.
pub async fn sensor_task<R, O, D1, D2, W>(
    reed: R,
    obstacle: O,
    mut ds1: D1,
    mut ds2: D2,
    mut hx711: W,
    shared: &SharedState,
) -> Result<()>
where
    R: ReedSensorTrait,
    O: ObstacleSensorTrait,
    D1: DistanceSensorTrait,
    D2: DistanceSensorTrait,
    W: WeightSensorTrait,
{
    {
        let mut sensors = shared.sensors.lock().await;
        sensors.last_sensor_update = Instant::now();
    }

    // --- WEIGHT SENSOR CALIBRATION ---
    // Calibrate the bridge's empty weight (baseline) only when the bridge is idle and closed.
    let mut baseline: f32 = 0.0;
    let mut baseline_calibrated = false;

    // TODO: Move these to config.rs
    let mut car_counter = 0;
    const CAR_THRESHOLD: f32 = 90.0; // In grams? (depends on SCALE_FACTOR)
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
                    // 8388607 is the maximum positive 24-bit value for HX711 (0x7FFFFF).
                    // We filter it out along with 0 and -1 as potential invalid/stuck readings.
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
            info!(
                "[HX711] Baseline calibrated: {} ({} samples)",
                baseline, samples
            );
        }

        // Debounce obstacle sensor: requires 2 consecutive blocked readings to trigger.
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

        let is_moving = matches!(
            current_state,
            BridgeState::Homing(_)
                | BridgeState::Opening(_)
                | BridgeState::Closing(_)
                | BridgeState::LowerBarriers(_)
                | BridgeState::RaiseBarriers(_)
        );

        if !is_moving {
            let dist1 = ds1.measure_distance_mm().await?;
            let dist2 = ds2.measure_distance_mm().await?;

            if loop_counter % 20 == 0 {
                info!(
                    "[SENSOR] ds1={:?}mm, ds2={:?}mm, obs={}",
                    dist1, dist2, obs_blocked
                );
            }

            let boat_this_cycle = dist1
                .map(|d| d > 0 && d < BOAT_DETECTION_DISTANCE_MM)
                .unwrap_or(false)
                || dist2
                    .map(|d| d > 0 && d < BOAT_DETECTION_DISTANCE_MM)
                    .unwrap_or(false);

            // Debounce boat detection (require 2 consecutive readings)
            if boat_this_cycle {
                boat_samples = boat_samples.saturating_add(1);
            } else {
                boat_samples = boat_samples.saturating_sub(1); // Slow decay instead of immediate reset
            }
        } else if loop_counter % 20 == 0 {
            info!(
                "[SENSOR] Skipping HC-SR04 due to power constraints (state: {:?})",
                current_state
            );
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
                        // The Drift Killer: slowly adjusts the baseline to follow
                        // ambient weight changes (temperature, moisture etc.) when bridge is empty.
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

/// Moves actuators (stepper, barriers) based on the current system state.
pub async fn motion_task<S, B, E>(
    mut stepper: S,
    mut barriers: B,
    mut encoder: E,
    shared: &SharedState,
) -> Result<()>
where
    S: StepperTrait,
    B: BarrierPairTrait,
    E: EncoderTrait,
{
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
            if matches!(last_state, BridgeState::Homing(_))
                && matches!(state, BridgeState::IdleClosed)
            {
                encoder.reset();
                let mut s = shared.sensors.lock().await;
                s.stepper_pos = 0;
            }
            if matches!(last_state, BridgeState::Closing(_))
                && matches!(state, BridgeState::RaiseBarriers(_))
            {
                encoder.reset();
                let mut s = shared.sensors.lock().await;
                s.stepper_pos = 0;
            }
            last_state = state;
        }

        match state {
            BridgeState::Homing(_) => {
                stepper.apply_step(&STEP_SEQUENCE[seq_idx])?;
                seq_idx = (seq_idx + 1) % 8; // FORWARD = closing
                let mut s = shared.sensors.lock().await;
                s.stepper_pos -= 1;
                step_counter += 1;
                if step_counter % 1000 == 0 {
                    info!(
                        "[MOTION] Homing: {} steps, stepper_pos={}",
                        step_counter, s.stepper_pos
                    );
                }
                barriers.stop()?;
            }
            BridgeState::Opening(_) => {
                stepper.apply_step(&STEP_SEQUENCE[seq_idx])?;
                seq_idx = if seq_idx == 0 { 7 } else { seq_idx - 1 }; // REVERSED = opening
                let mut s = shared.sensors.lock().await;
                s.stepper_pos += 1;
                step_counter += 1;
                if step_counter % 1000 == 0 {
                    info!(
                        "[MOTION] Opening: {} steps, stepper_pos={}",
                        step_counter, s.stepper_pos
                    );
                }
                barriers.stop()?;
            }
            BridgeState::Closing(_) => {
                stepper.apply_step(&STEP_SEQUENCE[seq_idx])?;
                seq_idx = (seq_idx + 1) % 8; // FORWARD = closing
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

pub async fn light_task<L>(mut lights: L, shared: &SharedState) -> Result<()>
where
    L: TrafficLightsTrait,
{
    loop {
        let state = { *shared.bridge_state.lock().await };
        let should_be_on = (Instant::now().as_millis() / FLASH_TICK_MS) % 2 == 0;
        let fast_flash = (Instant::now().as_millis() / (FLASH_TICK_MS / 2)) % 2 == 0;

        match state {
            BridgeState::Startup | BridgeState::IdleClosed | BridgeState::BoatDetected(_) => {
                lights.set_idle()?;
            }
            BridgeState::Homing(_)
            | BridgeState::WarningRoadTraffic(_)
            | BridgeState::LowerBarriers(_)
            | BridgeState::WaitBridgeClear(_)
            | BridgeState::Opening(_)
            | BridgeState::ClosingCheckClearance(_)
            | BridgeState::Closing(_)
            | BridgeState::RaiseBarriers(_) => {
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

pub async fn buzzer_task<B>(mut buzzer: B, shared: &SharedState) -> Result<()>
where
    B: BuzzerTrait,
{
    loop {
        let state = { *shared.bridge_state.lock().await };
        let should_be_on = (Instant::now().as_millis() / FLASH_TICK_MS) % 2 == 0;

        match state {
            BridgeState::WarningRoadTraffic(_)
            | BridgeState::LowerBarriers(_)
            | BridgeState::WaitBridgeClear(_) => {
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

/// Periodically triggers the state machine transition logic and updates the shared state.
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

        let next_state = if !matches!(current_state, BridgeState::Startup | BridgeState::Homing(_))
            && sensors.last_sensor_update.elapsed() > SENSOR_READ_TIMEOUT
            && !matches!(
                current_state,
                BridgeState::Fault(FaultReason::SensorReadTimeout)
            ) {
            error!(
                "SENSOR READ TIMEOUT! last_update was {}ms ago. Entering fault state.",
                sensors.last_sensor_update.elapsed().as_millis()
            );
            BridgeState::Fault(FaultReason::SensorReadTimeout)
        } else {
            current_state.next(&sensors, &mut reed_trigger_pos, Instant::now())
        };

        if next_state != current_state {
            let mut st = shared.bridge_state.lock().await;
            *st = next_state;
        }

        Timer::after(Duration::from_millis(50)).await;
    }
}
