use crate::stepper::StepperPins;
use crate::servo_barrier::ServoBarrier;
use crate::sensors::{DistanceSensor, ObstacleSensor, ReedSensor, Hx711};
use crate::lights::{TrafficLights, ROAD_RED, ROAD_GREEN, ROAD_WARNING, BOAT_RED, BOAT_GREEN};
use crate::buzzer::Buzzer;
use crate::encoder::Encoder;
use embassy_time::Timer;
use log::info;
use anyhow::Result;

async fn wait_for_user(encoder: &mut Encoder<'_>, prompt: &str) -> Result<()> {
    info!("--------------------------------------------------");
    info!("{}", prompt);
    info!("  >>> Press encoder button to START this test <<<");
    info!("--------------------------------------------------");

    // Wait for press
    loop {
        if encoder.is_pressed() { break; }
        Timer::after_millis(50).await;
    }
    // Wait for release so we don't accidentally skip the next test
    while encoder.is_pressed() {
        Timer::after_millis(50).await;
    }
    info!("Starting...");
    Ok(())
}

pub async fn run_hardware_tests(
    mut stepper: StepperPins<'static>,
    mut barriers: crate::servo_barrier::BarrierPair<'static>,
    mut sensor1: DistanceSensor<'static, impl esp_idf_hal::gpio::Pin, impl esp_idf_hal::gpio::Pin>,
    mut sensor2: DistanceSensor<'static, impl esp_idf_hal::gpio::Pin, impl esp_idf_hal::gpio::Pin>,
    reed: ReedSensor<'static>,
    obstacle: ObstacleSensor<'static>,
    mut encoder: Encoder<'static>,
    mut lights: TrafficLights<'static>,
    mut buzzer: Buzzer<'static>,
    mut hx711: Hx711<'static>,
) -> Result<()> {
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
    wait_for_user(&mut encoder, "TEST 3: LEFT Servo (Will open, close, then power off)").await?;
    barriers.left.open()?;
    Timer::after_secs(1).await;
    barriers.left.close()?;
    Timer::after_secs(1).await;
    barriers.left.stop()?; // Isolate power

    wait_for_user(&mut encoder, "TEST 4: RIGHT Servo (Will open, close, then power off)").await?;
    barriers.right.open()?;
    Timer::after_secs(1).await;
    barriers.right.close()?;
    Timer::after_secs(1).await;
    barriers.right.stop()?; // Isolate power

    wait_for_user(&mut encoder, "TEST 5: Stepper Motor (Will rotate briefly)").await?;
    barriers.stop()?; // Double check servos are off
    for _ in 0..100 {
        for step in crate::stepper::STEP_SEQUENCE.iter() {
            stepper.apply_step(step)?;
            Timer::after_millis(5).await;
        }
    }
    stepper.stop()?; // Isolate power

    wait_for_user(&mut encoder, "TEST 6: Ultrasonic Sensor 1 (East) - Press button to STOP").await?;
    loop {
        if let Some(d) = sensor1.measure_distance_mm().await? { info!("  Dist 1: {}mm", d); }
        else { info!("  Dist 1: Timeout"); }
        Timer::after_millis(500).await;
        if encoder.is_pressed() { break; }
    }
    while encoder.is_pressed() { Timer::after_millis(50).await; } // Debounce

    wait_for_user(&mut encoder, "TEST 7: Ultrasonic Sensor 2 (West) - Press button to STOP").await?;
    loop {
        if let Some(d) = sensor2.measure_distance_mm().await? { info!("  Dist 2: {}mm", d); }
        else { info!("  Dist 2: Timeout"); }
        Timer::after_millis(500).await;
        if encoder.is_pressed() { break; }
    }
    while encoder.is_pressed() { Timer::after_millis(50).await; }

    wait_for_user(&mut encoder, "TEST 8: Obstacle Laser (IR) - Press button to STOP").await?;
    loop {
        info!("  Obstacle blocked: {}", obstacle.is_blocked());
        Timer::after_millis(500).await;
        if encoder.is_pressed() { break; }
    }
    while encoder.is_pressed() { Timer::after_millis(50).await; }

    // wait_for_user(&mut encoder, "TEST 9: Reed Switch (Magnet) - Press button to STOP").await?;
    // loop {
    //     info!("  Reed closed (Magnet near): {}", reed.is_closed());
    //     Timer::after_millis(500).await;
    //     if encoder.is_pressed() { break; }
    // }
    // while encoder.is_pressed() { Timer::after_millis(50).await; }

    wait_for_user(&mut encoder, "TEST 10: Rotary Encoder Tracking - Turn knob, press button to STOP").await?;
    loop {
        if encoder.update() {
            info!("  Encoder Position: {}", encoder.get_position());
        }
        Timer::after_millis(50).await; // Faster poll for smooth encoder reads
        if encoder.is_pressed() { break; }
    }
    while encoder.is_pressed() { Timer::after_millis(50).await; }

    wait_for_user(&mut encoder, "TEST 11: HX711 Load Cell (Weight) - Press button to FINISH").await?;
    loop {
        match hx711.read().await {
            Ok(val) => info!("  Raw Weight Reading: {}", val),
            Err(e) => info!("  HX711 Error: {:?}", e),
        }
        Timer::after_millis(500).await;
        if encoder.is_pressed() { break; }
    }

    info!("=== ALL HARDWARE TESTS COMPLETED SUCCESSFULLY ===");
    Ok(())
}