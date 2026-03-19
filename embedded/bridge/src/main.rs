use anyhow::Result;
use embassy_time::{Duration, Instant, Timer};
use esp_idf_hal::ledc::*;
use esp_idf_hal::prelude::*;
use esp_idf_hal::gpio::*;
use esp_idf_hal::peripherals::Peripherals;
use esp_idf_svc::hal::task::block_on;
use esp_idf_hal::ledc::config::TimerConfig;
use log::info;

struct StepperPins<'d> {
    in1: PinDriver<'d, AnyOutputPin, Output>,
    in2: PinDriver<'d, AnyOutputPin, Output>,
    in3: PinDriver<'d, AnyOutputPin, Output>,
    in4: PinDriver<'d, AnyOutputPin, Output>,
}

enum State {
    Idle,
    RaisingBarrier(Instant),
    Warning(Instant),
    Opening,
    Waiting(Instant),
    Closing,
}

fn main() {
    esp_idf_svc::sys::link_patches();
    esp_idf_svc::log::EspLogger::initialize_default();

    block_on(async {
        if let Err(e) = bridge_loop().await {
            log::error!("Bridge error: {:?}", e);
        }
    });
}

async fn bridge_loop() -> Result<()> {
    let peripherals = Peripherals::take().unwrap();

    // --- PIN INITIALIZATION ---
    let mut stepper = StepperPins {
        in1: PinDriver::output(peripherals.pins.gpio15.downgrade_output())?,
        in2: PinDriver::output(peripherals.pins.gpio16.downgrade_output())?,
        in3: PinDriver::output(peripherals.pins.gpio17.downgrade_output())?,
        in4: PinDriver::output(peripherals.pins.gpio18.downgrade_output())?,
    };

    let mut car_lights = PinDriver::output(peripherals.pins.gpio6)?;
    let mut boat_lights = PinDriver::output(peripherals.pins.gpio7)?;

    let mut echo = PinDriver::input(peripherals.pins.gpio4)?;
    let mut trig = PinDriver::output(peripherals.pins.gpio21)?;

    // --- CONFIGURATION ---
    let seq = [
        [true,  false, false, false], [true,  true,  false, false],
        [false, true,  false, false], [false, true,  true,  false],
        [false, false, true,  false], [false, false, true,  true],
        [false, false, false, true],  [true,  false, false, true],
    ];

    use esp_idf_hal::ledc::Resolution;

    let timer_driver = LedcTimerDriver::new(
        peripherals.ledc.timer0,
        &TimerConfig::new()
            .frequency(50_u32.Hz().into())
            .resolution(Resolution::Bits14),
    )?;
    let mut servo = LedcDriver::new(
        peripherals.ledc.channel0,
        timer_driver,
        peripherals.pins.gpio5, // The Signal pin
    )?;

    let mut state = State::Idle;
    let mut current_pos: i32 = 0;
    let mut seq_idx: usize = 0;
    const FULL_ROTATION: i32 = 7096;
    let mut step_counter: u32 = 0;
    let mut boat_detected = false;

    set_servo_angle(&mut servo, 90)?;

    loop {
        // 1. FLASHING LOGIC
        // This creates a "tick-tock" boolean that flips every 250ms
        let should_be_on = (Instant::now().as_millis() / 250) % 2 == 0;

        // 2. SENSOR LOGIC
        if matches!(state, State::Idle | State::Waiting(_)) || step_counter % 50 == 0 {
            if let Some(dist) = measure_distance_mm(&mut trig, &mut echo).await? {
                boat_detected = dist > 0 && dist < 200;
            }
        }

        // 3. STATE MACHINE
        match state {
            State::Idle => {
                car_lights.set_low()?;
                boat_lights.set_high()?;
                apply_step(&mut stepper, &[false, false, false, false])?;

                if boat_detected {
                    info!("Boat detected! Raising barrier...");
                    set_servo_angle(&mut servo, 0)?;
                    Timer::after(Duration::from_millis(200)).await;
                    set_servo_angle(&mut servo, 90)?;
                    state = State::RaisingBarrier(Instant::now());
                }
            }

            State::RaisingBarrier(start_time) => {
                if should_be_on { car_lights.set_high()?; } else { car_lights.set_low()?; }
                boat_lights.set_high()?;

                // Adjust this duration to get exactly 90° of rotation
                if start_time.elapsed() >= Duration::from_millis(200) {
                    set_servo_angle(&mut servo, 90)?; // STOP
                    info!("Barrier up. Warning...");
                    state = State::Warning(Instant::now());
                }
            }

            State::Warning(start_time) => {
                if should_be_on { car_lights.set_high()?; } else { car_lights.set_low()?; }
                boat_lights.set_high()?;
                // Servo is already stopped, just flash lights for a bit

                if start_time.elapsed() >= Duration::from_secs(3) {
                    state = State::Opening;
                }
            }

            State::Opening => {
                if should_be_on { car_lights.set_high()?; } else { car_lights.set_low()?; }
                boat_lights.set_high()?;

                if current_pos < FULL_ROTATION {
                    apply_step(&mut stepper, &seq[seq_idx])?;
                    seq_idx = (seq_idx + 1) % 8;
                    current_pos += 1;
                    step_counter += 1;
                } else {
                    info!("Bridge open!");
                    boat_lights.set_low()?; // Water clear
                    state = State::Waiting(Instant::now());
                }
            }

            State::Waiting(start_time) => {
                if should_be_on { car_lights.set_high()?; } else { car_lights.set_low()?; }
                boat_lights.set_low()?;
                // If a boat is detected, we "reset" the timer so it stays open longer
                if boat_detected {
                    state = State::Waiting(Instant::now());
                } else if start_time.elapsed() >= Duration::from_secs(5) {
                    info!("Clear. Closing...");
                    boat_lights.set_high()?; // Block water
                    state = State::Closing;
                }
            }

            State::Closing => {
                if boat_detected {
                    info!("Safety Trigger! Re-opening...");
                    boat_lights.set_high()?;
                    state = State::Opening;
                } else if current_pos > 0 {
                    if should_be_on { car_lights.set_high()?; } else { car_lights.set_low()?; }
                    apply_step(&mut stepper, &seq[seq_idx])?;
                    seq_idx = if seq_idx == 0 { 7 } else { seq_idx - 1 };
                    current_pos -= 1;
                    step_counter += 1;
                } else {
                    // Lower the barrier arm (spin "down") for a fixed time
                    set_servo_angle(&mut servo, 180)?;  // opposite direction!
                    Timer::after(Duration::from_millis(200)).await; // adjust timing for 90°
                    set_servo_angle(&mut servo, 90)?;
                    info!("Closed safely.");
                    state = State::Idle;
                }
            }
        }

        Timer::after(Duration::from_millis(2)).await;
    }
}

fn set_servo_angle(driver: &mut LedcDriver, angle: u32) -> Result<()> {
    let max_duty = driver.get_max_duty();
    // For a CONTINUOUS ROTATION servo:
    // ~1.5ms pulse (7.5% duty) = STOP
    // ~1.0ms pulse (5% duty)   = full speed one direction
    // ~2.0ms pulse (10% duty)  = full speed other direction
    let duty = if angle == 0 {
        // Rotate "down" (one direction) at moderate speed
        (max_duty * 50) / 1000  // ~5% = 1.0ms
    } else if angle == 90 {
        // STOP the servo
        (max_duty * 75) / 1000  // ~7.5% = 1.5ms
    } else {
        // Rotate "up" (other direction) at moderate speed
        (max_duty * 100) / 1000 // ~10% = 2.0ms
    };
    driver.set_duty(duty)?;
    Ok(())
}

// Helper to set the 4 pins at once
fn apply_step(pins: &mut StepperPins, step: &[bool; 4]) -> Result<()> {
    if step[0] { pins.in1.set_high()? } else { pins.in1.set_low()? };
    if step[1] { pins.in2.set_high()? } else { pins.in2.set_low()? };
    if step[2] { pins.in3.set_high()? } else { pins.in3.set_low()? };
    if step[3] { pins.in4.set_high()? } else { pins.in4.set_low()? };
    Ok(())
}

async fn measure_distance_mm<'d, TTrig, TEcho>(
    trig: &mut PinDriver<'d, TTrig, Output>,
    echo: &mut PinDriver<'d, TEcho, Input>,
) -> Result<Option<u32>>
where
    TTrig: Pin,
    TEcho: Pin,
{
    trig.set_low()?;
    Timer::after(Duration::from_micros(2)).await;
    trig.set_high()?;
    Timer::after(Duration::from_micros(10)).await;
    trig.set_low()?;

    let t0 = Instant::now();
    while echo.is_low() {
        if t0.elapsed() > Duration::from_millis(30) { return Ok(None); }
        Timer::after(Duration::from_micros(20)).await;
    }

    let start = Instant::now();
    while echo.is_high() {
        if start.elapsed() > Duration::from_millis(30) { return Ok(None); }
        Timer::after(Duration::from_micros(20)).await;
    }
    let pulse_us = start.elapsed().as_micros();
    Ok(Some((pulse_us as u32 * 343) / 2000))
}