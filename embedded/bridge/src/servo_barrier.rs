use esp_idf_hal::ledc::*;
use anyhow::Result;
use embassy_time::{Duration, Timer};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum BarrierPosition {
    Open,
    Closed,
    Stopped,
    Unknown,
}

#[derive(Clone, Copy)]
pub struct BarrierCalibration {
    pub open_duty: u32,
    pub closed_duty: u32,
}

impl BarrierCalibration {
    pub const fn new(open_duty: u32, closed_duty: u32) -> Self {
        Self {
            open_duty,
            closed_duty,
        }
    }
}

impl Default for BarrierCalibration {
    fn default() -> Self {
        Self {
            open_duty: 819,    // starting point
            closed_duty: 1638,  // starting point
        }
    }
}


pub struct ServoBarrier<'d> {
    driver: LedcDriver<'d>,
    calibration: BarrierCalibration,
}

impl<'d> ServoBarrier<'d> {
    pub fn new(driver: LedcDriver<'d>, calibration: BarrierCalibration) -> Self {
        Self { driver, calibration }
    }

    pub fn set_angle(&mut self, angle: u32) -> Result<()> {
        let open = self.calibration.open_duty as f32;
        let closed = self.calibration.closed_duty as f32;

        let duty = open + (closed - open) * (angle as f32 / 180.0);
        self.driver.set_duty(duty as u32)?;
        Ok(())
    }

    pub fn open(&mut self) -> Result<()> {
        self.driver.set_duty(self.calibration.open_duty)?;
        Ok(())
    }

    pub fn close(&mut self) -> Result<()> {
        self.driver.set_duty(self.calibration.closed_duty)?;
        Ok(())
    }

    pub fn stop(&mut self) -> Result<()> {
        self.driver.set_duty(0)?;
        Ok(())
    }
}

pub struct BarrierPair<'d> {
    pub left: ServoBarrier<'d>,
    pub right: ServoBarrier<'d>,
    current_pos: BarrierPosition,
}

impl<'d> BarrierPair<'d> {
    pub fn new(left: ServoBarrier<'d>, right: ServoBarrier<'d>) -> Self {
        Self { 
            left, 
            right, 
            current_pos: BarrierPosition::Unknown 
        }
    }

    pub async fn open(&mut self) -> Result<()> {
        if self.current_pos == BarrierPosition::Open {
            return Ok(());
        }

        self.left.open()?;
        Timer::after(Duration::from_millis(800)).await;
        self.left.stop()?;
        
        Timer::after(Duration::from_millis(200)).await;
        
        self.right.open()?;
        Timer::after(Duration::from_millis(800)).await;
        self.right.stop()?;
        
        self.current_pos = BarrierPosition::Open;
        Ok(())
    }

    pub async fn close(&mut self) -> Result<()> {
        if self.current_pos == BarrierPosition::Closed {
            return Ok(());
        }

        self.left.close()?;
        Timer::after(Duration::from_millis(800)).await;
        self.left.stop()?;
        
        Timer::after(Duration::from_millis(200)).await;
        
        self.right.close()?;
        Timer::after(Duration::from_millis(800)).await;
        self.right.stop()?;
        
        self.current_pos = BarrierPosition::Closed;
        Ok(())
    }

    pub fn stop(&mut self) -> Result<()> {
        self.left.stop()?;
        self.right.stop()?;
        self.current_pos = BarrierPosition::Stopped;
        Ok(())
    }
}