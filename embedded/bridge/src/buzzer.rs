use esp_idf_hal::gpio::*;
use anyhow::Result;

pub struct Buzzer<'d> {
    pin: PinDriver<'d, AnyOutputPin, Output>,
}

impl<'d> Buzzer<'d> {
    pub fn new(mut pin: PinDriver<'d, AnyOutputPin, Output>) -> Result<Self> {
        pin.set_high()?; // Assuming active low, set high to turn off initially
        Ok(Self { pin })
    }

    pub fn set_on(&mut self, on: bool) -> Result<()> {
        if on {
            self.pin.set_high()?; // KY-012: High = ON
        } else {
            self.pin.set_low()?;  // KY-012: Low = OFF
        }
        Ok(())
    }
}
