use esp_idf_hal::ledc::*;
use anyhow::Result;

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
}

impl<'d> BarrierPair<'d> {
    pub fn new(left: ServoBarrier<'d>, right: ServoBarrier<'d>) -> Self {
        Self { left, right }
    }

    pub fn open(&mut self) -> Result<()> {
        self.left.open()?;
        self.right.open()?;
        Ok(())
    }

    pub fn close(&mut self) -> Result<()> {
        self.left.close()?;
        self.right.close()?;
        Ok(())
    }

    pub fn stop(&mut self) -> Result<()> {
        self.left.stop()?;
        self.right.stop()?;
        Ok(())
    }
}