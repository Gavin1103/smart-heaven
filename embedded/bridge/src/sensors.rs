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
    pin: PinDriver<'d, AnyIOPin, Input>, // Changed to AnyIOPin
}

impl<'d> ObstacleSensor<'d> {
    pub fn new(pin: PinDriver<'d, AnyIOPin, Input>) -> Self { // Changed here too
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

pub struct Hx711<'d> {
    data: PinDriver<'d, AnyInputPin, Input>,
    sclk: PinDriver<'d, AnyOutputPin, Output>,
}

impl<'d> Hx711<'d> {
    pub fn new(data: PinDriver<'d, AnyInputPin, Input>, mut sclk: PinDriver<'d, AnyOutputPin, Output>) -> Result<Self> {
        sclk.set_low()?;
        Ok(Self { data, sclk })
    }

    pub async fn read(&mut self) -> Result<i32> {
        let mut value: i32 = 0;
        // Wait for data to go low (ready)
        let t0 = Instant::now();
        while self.data.is_high() {
            if t0.elapsed() > Duration::from_millis(100) { return Ok(0); }
            Timer::after_micros(10).await;
        }

        for _ in 0..24 {
            self.sclk.set_high()?;
            Timer::after_micros(1).await;
            value <<= 1;
            if self.data.is_high() { value |= 1; }
            self.sclk.set_low()?;
            Timer::after_micros(1).await;
        }

        // 25th pulse sets gain to 128 for next read
        self.sclk.set_high()?;
        Timer::after_micros(1).await;
        self.sclk.set_low()?;

        // Sign extend 24-bit to 32-bit
        if (value & 0x800000) != 0 { value |= !0xffffff; }
        Ok(value)
    }

    pub async fn read_weight(&mut self) -> Result<f32> {
        // These are the numbers we just calculated
        const OFFSET: f32 = -798915.0;
        const SCALE: f32 = 2.932;

        match self.read().await {
            Ok(raw) => {
                // Your bridge pulls more negative as weight is added
                // So we take the difference and get the absolute value
                let diff = (raw as f32 - OFFSET).abs();
                Ok(diff / SCALE)
            }
            Err(e) => Err(e),
        }
    }
}