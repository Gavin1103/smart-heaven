use anyhow::Result;
use embassy_time::Timer;
use esp_idf_hal::prelude::*;
use esp_idf_hal::gpio::*;
use esp_idf_hal::peripherals::Peripherals;
use esp_idf_svc::hal::task::block_on;
use esp_idf_hal::ledc::*;
use esp_idf_hal::ledc::config::TimerConfig;
use log::info;

// Import local modules by using the library or declaring them here if needed.
// Since this is a separate binary, it doesn't automatically see the modules in src/
// unless they are part of a library. Cargo.toml doesn't show a [lib] section,
// so src/main.rs defines the modules.
// To use them in a bin, we might need to declare them or refactor into a lib.
// Alternatively, we can just define them as modules in this bin too if they don't have too many dependencies.
// But better to check if we can make a lib.

// Let's check if we can just use the existing hardware_test.rs by declaring it.
mod config;
mod state_machine;
mod stepper;
mod servo_barrier;
mod sensors;
mod lights;
mod buzzer;
mod encoder;
mod shift_register;
mod hardware_test;
mod tasks;

use crate::stepper::StepperPins;
use crate::servo_barrier::ServoBarrier;
use crate::sensors::{DistanceSensor, ObstacleSensor, ReedSensor};
use crate::lights::TrafficLights;
use crate::shift_register::ShiftRegister;
use crate::buzzer::Buzzer;
use crate::tasks::{SharedState, SharedSensors};
use crate::encoder::Encoder;

fn main() -> Result<()> {
    esp_idf_svc::sys::link_patches();
    esp_idf_svc::log::EspLogger::initialize_default();

    block_on(async {
        info!("Starting Hardware Test Binary...");
        run_test().await
    })
}

async fn run_test() -> Result<()> {
    let peripherals = Peripherals::take().unwrap();

    // --- PIN INITIALIZATION ---
    // Shift Register Output Enable (OE)
    let mut oe = PinDriver::output(peripherals.pins.gpio9)?;
    oe.set_low()?;

    let stepper = StepperPins {
        in1: PinDriver::output(peripherals.pins.gpio15.downgrade_output())?,
        in2: PinDriver::output(peripherals.pins.gpio16.downgrade_output())?,
        in3: PinDriver::output(peripherals.pins.gpio17.downgrade_output())?,
        in4: PinDriver::output(peripherals.pins.gpio18.downgrade_output())?,
    };

    let shift_reg = ShiftRegister::new(
        PinDriver::output(peripherals.pins.gpio6.downgrade_output())?,
        PinDriver::output(peripherals.pins.gpio7.downgrade_output())?,
        PinDriver::output(peripherals.pins.gpio8.downgrade_output())?,
    );
    let lights = TrafficLights::new(shift_reg);

    let distance_sensor1 = DistanceSensor::new(
        PinDriver::output(peripherals.pins.gpio21.downgrade_output())?,
        PinDriver::input(peripherals.pins.gpio4.downgrade_input())?,
    );

    let distance_sensor2 = DistanceSensor::new(
        PinDriver::output(peripherals.pins.gpio38.downgrade_output())?,
        PinDriver::input(peripherals.pins.gpio39.downgrade_input())?,
    );

    let mut reed_pin = PinDriver::input(peripherals.pins.gpio40.downgrade_input())?;
    reed_pin.set_pull(Pull::Up)?;
    let reed = ReedSensor::new(reed_pin);

    let mut obs_pin = PinDriver::input(peripherals.pins.gpio11.downgrade())?; // Changed downgrade_input() to downgrade()
    obs_pin.set_pull(esp_idf_hal::gpio::Pull::Up)?;
    let obstacle = ObstacleSensor::new(obs_pin);

    let buzzer = Buzzer::new(PinDriver::output(peripherals.pins.gpio12.downgrade_output())?)?;

    let mut sw_pin = PinDriver::input(peripherals.pins.gpio3.downgrade())?; // Changed
    sw_pin.set_pull(esp_idf_hal::gpio::Pull::Up)?;

    let encoder = Encoder::new(
        PinDriver::input(peripherals.pins.gpio1.downgrade())?, // Changed
        PinDriver::input(peripherals.pins.gpio2.downgrade())?, // Changed
        sw_pin,
    );

    // --- SERVO INITIALIZATION ---
    use esp_idf_hal::ledc::Resolution;
    let timer_driver = LedcTimerDriver::new(
        peripherals.ledc.timer0,
        &TimerConfig::new()
            .frequency(50_u32.Hz().into())
            .resolution(Resolution::Bits14),
    )?;
    
    let barriers = crate::servo_barrier::BarrierPair::new(
        ServoBarrier::new(
            LedcDriver::new(
                peripherals.ledc.channel0,
                &timer_driver,
                peripherals.pins.gpio5,
            )?,
            crate::servo_barrier::BarrierCalibration::default(),
        ),
        ServoBarrier::new(
            LedcDriver::new(
                peripherals.ledc.channel1,
                &timer_driver,
                peripherals.pins.gpio10,
            )?,
            crate::servo_barrier::BarrierCalibration::default(),
        ),
    );

    let hx711 = crate::sensors::Hx711::new(
        PinDriver::input(peripherals.pins.gpio41.downgrade_input())?,
        PinDriver::output(peripherals.pins.gpio42.downgrade_output())?,
    )?;

    crate::hardware_test::run_hardware_tests(
        stepper, barriers, distance_sensor1, distance_sensor2, reed, obstacle, encoder, lights, buzzer, hx711
    ).await?;

    info!("Hardware test finished successfully!");
    Ok(())
}
