use crate::stepper::StepperPins;
use crate::servo_barrier::ServoBarrier;
use crate::sensors::{DistanceSensor, ObstacleSensor, ReedSensor};
use crate::lights::{TrafficLights, ROAD_RED, ROAD_GREEN, ROAD_WARNING, BOAT_RED, BOAT_GREEN};
use crate::buzzer::Buzzer;
use crate::encoder::Encoder;
use embassy_time::Timer;
use log::info;
use anyhow::Result;

async fn wait_for_user(encoder: &mut Encoder<'_>, prompt: &str) -> Result<()> {
    info!("{}", prompt);
    info!("  (Press encoder button to continue...)");
    loop {
        if encoder.is_pressed() {
            break;
        }
        Timer::after_millis(100).await;
    }
    // Wait for release
    while encoder.is_pressed() {
        Timer::after_millis(100).await;
    }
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
) -> Result<()> {
    info!("--- Starting Phase 2 Hardware Validation ---");

    // 1. Buzzer Test
    info!("Testing Buzzer (200ms chirp)...");
    buzzer.set_on(true)?;
    Timer::after_millis(200).await;
    buzzer.set_on(false)?;

    // 2. Lights Test
    info!("Testing LEDs (Shift Register)...");
    for i in 0..8 {
        info!("  Toggling Bit {} (Shift Register Q{})", i, i);
        lights.set_state(1 << i)?;
        Timer::after_millis(300).await;
    }
    
    info!("  Testing Specific Signals:");
    info!("  Road Red");
    lights.set_state(ROAD_RED)?;
    Timer::after_secs(1).await;
    info!("  Road Green");
    lights.set_state(ROAD_GREEN)?;
    Timer::after_secs(1).await;
    info!("  Road Warning");
    lights.set_state(ROAD_WARNING)?;
    Timer::after_secs(1).await;
    info!("  Boat Red");
    lights.set_state(BOAT_RED)?;
    Timer::after_secs(1).await;
    info!("  Boat Green");
    lights.set_state(BOAT_GREEN)?;
    Timer::after_secs(1).await;
    
    info!("  Clearing all LEDs.");
    lights.set_state(0)?;
    Timer::after_secs(1).await;

    // 3. Servo Test
    info!("Testing Barrier Servos (Note: Pins 5 and 10)...");
    info!("  Barriers Open");
    barriers.open()?;
    Timer::after_secs(1).await;
    info!("  Barriers Close");
    barriers.close()?;
    Timer::after_secs(1).await;
    barriers.stop()?;
    info!("  Barriers Stopped (PWM duty 0).");

    // 4. Stepper Test
    info!("Testing Stepper Motor (Small movement, approx 1/4 turn)...");
    for _ in 0..25 {
        for step in crate::stepper::STEP_SEQUENCE.iter() {
            stepper.apply_step(step)?;
            Timer::after_millis(3).await;
        }
    }
    stepper.stop()?;
    info!("  Stepper stopped.");

    // 5. Interactive Sensor Tests
    info!("--- SENSOR TEST PHASE ---");

    // 5.1 HC-SR04 Sensor 1
    wait_for_user(&mut encoder, "STEP 1: Test Ultrasonic Sensor 1 (HC-SR04)").await?;
    info!("Testing Ultrasonic Sensor 1...");
    info!("  Pins: Trig=21, Echo=4");
    info!("  ACTION: Move something in front of Sensor 1.");
    info!("  (Monitoring... Press encoder button to STOP this sensor test)");
    loop {
        if let Some(d) = sensor1.measure_distance_mm().await? {
            info!("  Dist 1: {}mm", d);
        } else {
            info!("  Dist 1: Timeout/No reading");
        }
        Timer::after_millis(500).await;
        if encoder.is_pressed() { break; }
    }
    while encoder.is_pressed() { Timer::after_millis(100).await; }

    // 5.2 HC-SR04 Sensor 2
    wait_for_user(&mut encoder, "STEP 2: Test Ultrasonic Sensor 2 (HC-SR04)").await?;
    info!("Testing Ultrasonic Sensor 2...");
    info!("  Pins: Trig=38, Echo=39");
    info!("  ACTION: Move something in front of Sensor 2.");
    info!("  (Monitoring... Press encoder button to STOP this sensor test)");
    loop {
        if let Some(d) = sensor2.measure_distance_mm().await? {
            info!("  Dist 2: {}mm", d);
        } else {
            info!("  Dist 2: Timeout/No reading");
        }
        Timer::after_millis(500).await;
        if encoder.is_pressed() { break; }
    }
    while encoder.is_pressed() { Timer::after_millis(100).await; }

    // 5.3 Encoder (Stepper Checker)
    wait_for_user(&mut encoder, "STEP 3: Test Encoder (Stepper Position Tracker)").await?;
    info!("Testing Encoder...");
    info!("  ACTION: Turn the encoder knob.");
    info!("  (Monitoring... Press encoder button to STOP this sensor test)");
    loop {
        if encoder.update() {
            info!("  Encoder Position: {}", encoder.get_position());
        }
        Timer::after_millis(100).await;
        if encoder.is_pressed() { break; }
    }
    while encoder.is_pressed() { Timer::after_millis(100).await; }

    // 5.4 Obstacle (Laser) Sensor
    wait_for_user(&mut encoder, "STEP 4: Test Obstacle Sensor (IR/Laser)").await?;
    info!("Testing Obstacle Sensor...");
    info!("  ACTION: Block the obstacle sensor.");
    info!("  (Monitoring... Press encoder button to STOP this sensor test)");
    loop {
        info!("  Obstacle blocked: {} (Raw level: {})", obstacle.is_blocked(), if obstacle.is_low() { "LOW" } else { "HIGH" });
        Timer::after_millis(500).await;
        if encoder.is_pressed() { break; }
    }
    while encoder.is_pressed() { Timer::after_millis(100).await; }

    // 5.5 Reed Sensor
    wait_for_user(&mut encoder, "STEP 5: Test Reed Sensor (Magnetic)").await?;
    info!("Testing Reed Sensor...");
    info!("  ACTION: Bring a magnet near the reed sensor.");
    info!("  (Monitoring... Press encoder button to FINISH sensor tests)");
    loop {
        info!("  Reed closed: {} (Raw level: {})", reed.is_closed(), if reed.is_low() { "LOW" } else { "HIGH" });
        Timer::after_millis(500).await;
        if encoder.is_pressed() { break; }
    }
    while encoder.is_pressed() { Timer::after_millis(100).await; }

    info!("--- Hardware Validation Complete ---");
    lights.set_state(0)?;
    barriers.stop()?;
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_hardware_connection_failing() {
        // This test is designed to fail as requested by the user, 
        // because the hardware is not connected.
        // In a real scenario, this might check for a specific hardware ID or response.
        let hardware_connected = false; 
        assert!(hardware_connected, "Hardware is not connected! Phase 2 validation failed.");
    }

    #[test]
    fn test_stepper_pins_config() {
        assert_ne!(crate::config::STEPPER_IN1_PIN, 0);
    }
}
