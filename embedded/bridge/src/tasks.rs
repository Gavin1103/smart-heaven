use anyhow::Result;
use esp_idf_hal::gpio::Pin;
use embassy_sync::blocking_mutex::raw::CriticalSectionRawMutex;
use embassy_sync::mutex::Mutex;
use embassy_time::{Duration, Instant, Timer};
use log::{info, error};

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
    mut reed: ReedSensor<'_>,
    mut obstacle: ObstacleSensor<'_>,
    mut ds1: DistanceSensor<'_, impl esp_idf_hal::gpio::Pin, impl esp_idf_hal::gpio::Pin>,
    mut ds2: DistanceSensor<'_, impl esp_idf_hal::gpio::Pin, impl esp_idf_hal::gpio::Pin>,
    mut hx711: Hx711<'_>,
    shared: &SharedState,
) -> Result<()> {

    let mut baseline: f32 = 0.0;
    let mut samples = 0;
    while samples < 30 {
        if let Ok(val) = hx711.read().await {
            if val != 0 && val != -1 && val != 8388607 {
                baseline += val as f32;
                samples += 1;
            }
        }
        Timer::after(Duration::from_millis(10)).await;
    }
    baseline /= 30.0;
    let mut car_counter = 0;
    const CAR_THRESHOLD: f32 = 90.0;
    const SCALE_FACTOR: f32 = 0.76;

    let mut reed_samples: u8 = 0;
    loop {
        let obs_blocked = obstacle.is_blocked();
        let current_reed = reed.is_closed();
        if current_reed {
            reed_samples = reed_samples.saturating_add(1);
        } else {
            reed_samples = 0;
        }
        let reed_is_closed = reed_samples >= 2;

        let mut boat_detected = false;

        if let Some(dist) = ds1.measure_distance_mm().await? {
            if dist > 0 && dist < BOAT_DETECTION_DISTANCE_MM {
                boat_detected = true;
            }
        }
        if !boat_detected {
            if let Some(dist) = ds2.measure_distance_mm().await? {
                if dist > 0 && dist < BOAT_DETECTION_DISTANCE_MM {
                    boat_detected = true;
                }
            }
        }

        let mut car_detected = false;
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

    loop {
        encoder.update();
        let enc_pos = encoder.get_position();

        let state = { *shared.bridge_state.lock().await };

        if state != last_state {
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
                seq_idx = if seq_idx == 0 { 7 } else { seq_idx - 1 };
                let mut s = shared.sensors.lock().await;
                s.stepper_pos -= 1;
                barriers.stop()?;
            }
            BridgeState::Opening(_) => {
                stepper.apply_step(&STEP_SEQUENCE[seq_idx])?;
                seq_idx = (seq_idx + 1) % 8;
                let mut s = shared.sensors.lock().await;
                s.stepper_pos += 1;
                barriers.stop()?;
            }
            BridgeState::Closing(_) => {
                stepper.apply_step(&STEP_SEQUENCE[seq_idx])?;
                seq_idx = if seq_idx == 0 { 7 } else { seq_idx - 1 };
                let mut s = shared.sensors.lock().await;
                s.stepper_pos -= 1;
                barriers.stop()?;
            }
            BridgeState::LowerBarriers(_) => {
                stepper.stop()?;
                barriers.close()?;
            }
            BridgeState::RaiseBarriers(_) => {
                stepper.stop()?;
                barriers.open()?;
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
    loop {
        let (sensors, current_state) = {
            let s = shared.sensors.lock().await;
            let st = shared.bridge_state.lock().await;
            (*s, *st)
        };

        let mut next_state = current_state;

        // Global fault check: sensor read timeout
        if sensors.last_sensor_update.elapsed() > SENSOR_READ_TIMEOUT {
            if !matches!(current_state, BridgeState::Fault(FaultReason::SensorReadTimeout)) {
                error!("SENSOR READ TIMEOUT! Entering fault state.");
                next_state = BridgeState::Fault(FaultReason::SensorReadTimeout);
            }
        }

        match current_state {
            BridgeState::Startup => {
                info!("Bridge starting up...");
                // Check for invalid startup position
                if sensors.boat_detected && sensors.obstacle_detected {
                    error!("Invalid startup position: multiple sensors blocked!");
                    next_state = BridgeState::Fault(FaultReason::InvalidStartupState);
                } else {
                    next_state = BridgeState::Homing(Instant::now());
                }
            }

            BridgeState::IdleClosed => {
                if sensors.boat_detected {
                    info!("Boat detected!");
                    next_state = BridgeState::BoatDetected(Instant::now());
                } else if !sensors.reed_closed {
                    info!("Safety check failed: Bridge not closed! Homing...");
                    next_state = BridgeState::Homing(Instant::now());
                }
            }

            BridgeState::Homing(start_time) => {
                if sensors.reed_closed {
                    info!("Home reached!");
                    next_state = BridgeState::IdleClosed;
                } else if start_time.elapsed() >= HOMING_TIMEOUT {
                    next_state = BridgeState::Fault(FaultReason::HomingTimeout);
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
                } else if sensors.stepper_pos < FULL_ROTATION {
                    // Stall detection
                    let expected_encoder = (sensors.stepper_pos * ENCODER_FULL_ROTATION) / FULL_ROTATION;
                    if (sensors.encoder_pos - expected_encoder).abs() > ENCODER_STALL_THRESHOLD {
                        next_state = BridgeState::Fault(FaultReason::StallDuringOpening);
                    }
                } else {
                    info!("Bridge open!");
                    next_state = BridgeState::Open(Instant::now());
                }
            }

            BridgeState::Open(start_time) => {
                if sensors.boat_detected || sensors.obstacle_detected {
                    next_state = BridgeState::Open(Instant::now()); // Reset wait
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
                } else if start_time.elapsed() >= BRIDGE_TIMEOUT {
                    next_state = BridgeState::Fault(FaultReason::ClosingTimeout);
                } else if !sensors.reed_closed {
                    // Stall detection
                    let expected_encoder = (sensors.stepper_pos * ENCODER_FULL_ROTATION) / FULL_ROTATION;
                    if (sensors.encoder_pos - expected_encoder).abs() > ENCODER_STALL_THRESHOLD {
                        next_state = BridgeState::Fault(FaultReason::StallDuringClosing);
                    }
                } else {
                    info!("Bridge closed (Reed triggered).");
                    next_state = BridgeState::RaiseBarriers(Instant::now());
                }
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
        }

        Timer::after(Duration::from_millis(50)).await;
    }
}
