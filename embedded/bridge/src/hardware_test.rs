use crate::buzzer::Buzzer;
use crate::encoder::Encoder;
use crate::config::STEP_SEQUENCE;
use crate::lights::{TrafficLights, ROAD_GREEN, ROAD_RED, ROAD_WARNING, BOAT_GREEN, BOAT_RED};
use crate::sensors::{DistanceSensor, Hx711, ObstacleSensor, ReedSensor};
use crate::stepper::StepperPins;
use crate::traits::*;
use anyhow::Result;
use embassy_time::Timer;
use log::info;

async fn wait_for_user(encoder: &mut Encoder<'_>, prompt: &str) -> Result<()> {
    info!("--------------------------------------------------");
    info!("{}", prompt);
    info!("  >>> Press encoder button to START this test <<<");
    info!("--------------------------------------------------");

    // Wait for press
    loop {
        if encoder.is_pressed() {
            break;
        }
        Timer::after_millis(50).await;
    }
    // Wait for release so we don't accidentally skip the next test
    while encoder.is_pressed() {
        Timer::after_millis(50).await;
    }
    info!("Starting...");
    Ok(())
}

pub struct HardwareDevices<'d> {
    pub stepper: StepperPins<'d>,
    pub barriers: crate::servo_barrier::BarrierPair<'d>,
    pub sensor1: DistanceSensor<'d>,
    pub sensor2: DistanceSensor<'d>,
    pub reed: ReedSensor<'d>,
    pub obstacle: ObstacleSensor<'d>,
    pub encoder: Encoder<'d>,
    pub lights: TrafficLights<'d>,
    pub buzzer: Buzzer<'d>,
    pub hx711: Hx711<'d>,
}

pub async fn run_hardware_tests(
    devices: HardwareDevices<'static>,
) -> Result<()> {
    let HardwareDevices {
        mut stepper,
        mut barriers,
        mut sensor1,
        mut sensor2,
        reed,
        obstacle,
        mut encoder,
        mut lights,
        mut buzzer,
        mut hx711,
    } = devices;
    info!("=== ENTERING INTERACTIVE HARDWARE TEST MODE ===");

    // --- PHASE 1: OUTPUTS ---
    wait_for_user(&mut encoder, "TEST 1: Buzzer (Will chirp for 500ms)").await?;
    buzzer.set_on(true)?;
    Timer::after_millis(500).await;
    buzzer.set_on(false)?;

    wait_for_user(&mut encoder, "TEST 2: Traffic Lights (Will cycle through all states)").await?;
    lights.set_state(ROAD_RED)?; Timer::after_secs(1).await;
    lights.set_state(ROAD_GREEN)?; Timer::after_secs(1).await;
    lights.set_state(ROAD_WARNING)?; Timer::after_secs(1).await;
    lights.set_state(BOAT_RED)?; Timer::after_secs(1).await;
    lights.set_state(BOAT_GREEN)?; Timer::after_secs(1).await;
    lights.set_state(0)?; // Turn off

    // --- PHASE 2: ACTUATORS (POWER SAFE) ---
    wait_for_user(&mut encoder, "TEST 3: LEFT Servo (Will open)").await?;
    barriers.open_left()?;
    wait_for_user(&mut encoder, "TEST 3: LEFT Servo (Will close)").await?;
    Timer::after_secs(1).await;
    barriers.close_left()?;
    wait_for_user(&mut encoder, "TEST 3: LEFT Servo (Will turn off.)").await?;
    Timer::after_secs(1).await;
    barriers.stop_left()?; // Isolate power

    wait_for_user(&mut encoder, "TEST 4: RIGHT Servo (Will open)").await?;
    barriers.open_right()?;
    wait_for_user(&mut encoder, "TEST 4: RIGHT Servo (Will close)").await?;
    Timer::after_secs(1).await;
    barriers.close_right()?;
    wait_for_user(&mut encoder, "TEST 4: RIGHT Servo (Will turn off.)").await?;
    Timer::after_secs(1).await;
    barriers.stop_right()?; // Isolate power

    wait_for_user(&mut encoder, "TEST 5: Stepper Motor (Will open, then close)").await?;
    barriers.stop()?; // Double check servos are off

    let loops = 800; // Tune this value for the desired opening range

    info!("  Opening bridge...");
    for _ in 0..loops {
        for step in STEP_SEQUENCE.iter().rev() {
            stepper.apply_step(step)?;
            Timer::after_millis(5).await;
        }
    }

    Timer::after_secs(1).await;

    info!("  Closing bridge...");
    for _ in 0..loops {
        for step in STEP_SEQUENCE.iter() {
            stepper.apply_step(step)?;
            Timer::after_millis(5).await;
        }
    }

    stepper.stop()?; // Isolate power

    wait_for_user(
        &mut encoder,
        "TEST 6: Ultrasonic Sensor 1 (East) - Press button to STOP",
    )
    .await?;
    loop {
        if let Some(d) = sensor1.measure_distance_mm().await? {
            info!("  Dist 1: {}mm", d);
        } else {
            info!("  Dist 1: Timeout");
        }
        Timer::after_millis(500).await;
        if encoder.is_pressed() {
            break;
        }
    }
    while encoder.is_pressed() {
        Timer::after_millis(50).await;
    } // Debounce

    wait_for_user(
        &mut encoder,
        "TEST 7: Ultrasonic Sensor 2 (West) - Press button to STOP",
    )
    .await?;
    loop {
        if let Some(d) = sensor2.measure_distance_mm().await? {
            info!("  Dist 2: {}mm", d);
        } else {
            info!("  Dist 2: Timeout");
        }
        Timer::after_millis(500).await;
        if encoder.is_pressed() {
            break;
        }
    }
    while encoder.is_pressed() {
        Timer::after_millis(50).await;
    }

    wait_for_user(
        &mut encoder,
        "TEST 8: Obstacle Laser (IR) - Press button to STOP",
    )
    .await?;
    loop {
        info!("  Obstacle blocked: {}", obstacle.is_blocked());
        Timer::after_millis(500).await;
        if encoder.is_pressed() {
            break;
        }
    }
    while encoder.is_pressed() {
        Timer::after_millis(50).await;
    }

    wait_for_user(
        &mut encoder,
        "TEST 9: Reed Switch (Magnet) - Press button to STOP",
    )
    .await?;
    loop {
        info!("  Reed closed (Magnet near): {}", reed.is_closed());
        Timer::after_millis(500).await;
        if encoder.is_pressed() {
            break;
        }
    }
    while encoder.is_pressed() {
        Timer::after_millis(50).await;
    }

    wait_for_user(&mut encoder, "TEST 11: HX711 - Taring... (STAY STILL)").await?;

    // 1. Initial Tare
    let mut baseline: f32 = 0.0;
    let mut samples = 0;
    while samples < 30 {
        // More samples for a rock-solid start
        if let Ok(val) = hx711.read().await {
            if val != 0 && val != -1 && val != 8388607 {
                baseline += val as f32;
                samples += 1;
            }
        }
        Timer::after_millis(10).await;
    }
    baseline /= 30.0;
    info!("Bridge Ready. Baseline set to: {}", baseline);

    // --- CALIBRATION CONSTANTS ---
    const CAR_THRESHOLD: f32 = 90.0; // Higher threshold to ignore the heavy drift
    const SCALE_FACTOR: f32 = 0.76;
    let mut car_counter = 0;

    loop {
        if let Ok(val) = hx711.read().await {
            // Ignore glitched readings
            if val != 0 && val != -1 && val != 8388607 {
                let current_raw = val as f32;
                let diff = (current_raw - baseline).abs();
                let grams = diff / SCALE_FACTOR;

                if grams > CAR_THRESHOLD {
                    car_counter += 1;
                    info!(
                        "  [CAR ATTEMPT] Grams: {:.1} | Counter: {}",
                        grams, car_counter
                    );
                } else {
                    car_counter = 0;

                    // --- THE DRIFT KILLER ---
                    // If weight is low (< 90g), we assume it's just drift.
                    // We pull the baseline toward the current reading very aggressively (20% change)
                    // to keep the "Grams" at 0.0.
                    baseline = (baseline * 0.8) + (current_raw * 0.2);

                    info!("  Bridge Empty: 0.0g (Stable)");
                }

                // Trigger lights/buzzer
                if car_counter >= 3 {
                    info!("  >>> RED LIGHT: CAR DETECTED! <<<");
                    let _ = lights.set_state(ROAD_RED);
                    let _ = buzzer.set_on(true);
                } else {
                    let _ = lights.set_state(ROAD_GREEN);
                    let _ = buzzer.set_on(false);
                }
            }
        }

        Timer::after_millis(150).await;
        if encoder.is_pressed() {
            break;
        }
    }

    info!("=== ALL HARDWARE TESTS COMPLETED SUCCESSFULLY ===");
    Ok(())
}
