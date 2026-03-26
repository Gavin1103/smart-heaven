use crate::shift_register::ShiftRegister;
use anyhow::Result;

pub struct TrafficLights<'d> {
    register: ShiftRegister<'d>,
}

pub const ROAD_RED: u8 = 1 << 0;
pub const ROAD_GREEN: u8 = 1 << 1;
pub const ROAD_WARNING: u8 = 1 << 2;
pub const BOAT_RED: u8 = 1 << 3;
pub const BOAT_GREEN: u8 = 1 << 4;

impl<'d> TrafficLights<'d> {
    pub fn new(register: ShiftRegister<'d>) -> Self {
        Self { register }
    }

    pub fn set_state(&mut self, mask: u8) -> Result<()> {
        self.register.write_byte(mask)
    }

    pub fn set_idle(&mut self) -> Result<()> {
        self.set_state(ROAD_GREEN | BOAT_RED)
    }

    pub fn set_warning(&mut self, flashing_on: bool) -> Result<()> {
        let mut mask = BOAT_RED;
        if flashing_on {
            mask |= ROAD_WARNING;
        } else {
            mask |= ROAD_RED;
        }
        self.set_state(mask)
    }

    pub fn set_prep(&mut self) -> Result<()> {
        self.set_state(ROAD_RED | BOAT_RED | BOAT_GREEN)
    }

    pub fn set_open(&mut self, flashing_on: bool) -> Result<()> {
        let mut mask = ROAD_RED;
        if flashing_on {
            mask |= BOAT_GREEN;
        }
        self.set_state(mask)
    }
}
