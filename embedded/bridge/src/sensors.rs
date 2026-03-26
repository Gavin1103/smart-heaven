use esp_idf_hal::gpio::*;
use embassy_time::{Duration, Instant, Timer};
use anyhow::Result;

pub struct DistanceSensor<'d, TTrig, TEcho>
where
    TTrig: Pin,
    TEcho: Pin,
{
    trig: PinDriver<'d, TTrig, Output>,
    echo: PinDriver<'d, TEcho, Input>,
}

impl<'d, TTrig, TEcho> DistanceSensor<'d, TTrig, TEcho>
where
    TTrig: Pin,
    TEcho: Pin,
{
    pub fn new(trig: PinDriver<'d, TTrig, Output>, echo: PinDriver<'d, TEcho, Input>) -> Self {
        Self { trig, echo }
    }

    pub async fn measure_distance_mm(&mut self) -> Result<Option<u32>> {
        self.trig.set_low()?;
        Timer::after(Duration::from_micros(2)).await;
        self.trig.set_high()?;
        Timer::after(Duration::from_micros(10)).await;
        self.trig.set_low()?;

        let t0 = Instant::now();
        while self.echo.is_low() {
            if t0.elapsed() > Duration::from_millis(30) { return Ok(None); }
            Timer::after(Duration::from_micros(20)).await;
        }

        let start = Instant::now();
        while self.echo.is_high() {
            if start.elapsed() > Duration::from_millis(30) { return Ok(None); }
            Timer::after(Duration::from_micros(20)).await;
        }
        let pulse_us = start.elapsed().as_micros();
        Ok(Some((pulse_us as u32 * 343) / 2000))
    }
}

pub struct ObstacleSensor<'d> {
    pin: PinDriver<'d, AnyInputPin, Input>,
}

impl<'d> ObstacleSensor<'d> {
    pub fn new(pin: PinDriver<'d, AnyInputPin, Input>) -> Self {
        Self { pin }
    }

    pub fn is_blocked(&self) -> bool {
        self.pin.is_low()
    }

    pub fn is_low(&self) -> bool {
        self.pin.is_low()
    }
}

pub struct ReedSensor<'d> {
    pin: PinDriver<'d, AnyInputPin, Input>,
}

impl<'d> ReedSensor<'d> {
    pub fn new(pin: PinDriver<'d, AnyInputPin, Input>) -> Self {
        Self { pin }
    }

    pub fn is_closed(&self) -> bool {
        self.pin.is_low()
    }

    pub fn is_low(&self) -> bool {
        self.pin.is_low()
    }
}

pub struct SensorSnapshot {
    pub boat_detected: bool,
    pub distance_mm: Option<u32>,
    pub bridge_closed: bool,
    pub obstacle_detected: bool,
}
