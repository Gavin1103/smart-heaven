#![allow(dead_code)]
use anyhow::Result;

pub trait DistanceSensorTrait {
    async fn measure_distance_mm(&mut self) -> Result<Option<u32>>;
}

pub trait ObstacleSensorTrait {
    fn is_blocked(&self) -> bool;
}

pub trait ReedSensorTrait {
    fn is_closed(&self) -> bool;
}

pub trait WeightSensorTrait {
    async fn read(&mut self) -> Result<i32>;
}

pub trait StepperTrait {
    fn apply_step(&mut self, step: &[bool; 4]) -> Result<()>;
    fn stop(&mut self) -> Result<()>;
}

pub trait TrafficLightsTrait {
    fn set_state(&mut self, mask: u8) -> Result<()>;
    fn set_idle(&mut self) -> Result<()>;
    fn set_warning(&mut self, flashing_on: bool) -> Result<()>;
    fn set_prep(&mut self) -> Result<()>;
    fn set_open(&mut self, flashing_on: bool) -> Result<()>;
}

pub trait BuzzerTrait {
    fn set_on(&mut self, on: bool) -> Result<()>;
    #[cfg(feature = "hil")]
    fn set_frequency(&mut self, freq: u32) -> Result<()>;
    #[cfg(feature = "hil")]
    fn turn_off(&mut self) -> Result<()>;
}

pub trait BarrierPairTrait {
    async fn open(&mut self) -> Result<()>;
    async fn close(&mut self) -> Result<()>;
    fn stop(&mut self) -> Result<()>;

    fn open_left(&mut self) -> Result<()>;
    fn close_left(&mut self) -> Result<()>;
    fn stop_left(&mut self) -> Result<()>;
    fn open_right(&mut self) -> Result<()>;
    fn close_right(&mut self) -> Result<()>;
    fn stop_right(&mut self) -> Result<()>;
}

pub trait EncoderTrait {
    fn update(&mut self) -> bool;
    fn get_position(&self) -> i32;
    fn reset(&mut self);
    fn is_pressed(&self) -> bool;
}
