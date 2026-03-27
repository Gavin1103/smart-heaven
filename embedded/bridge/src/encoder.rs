use esp_idf_hal::gpio::*;
pub struct Encoder<'d> {
    clk: PinDriver<'d, AnyIOPin, Input>, // Changed
    dt: PinDriver<'d, AnyIOPin, Input>,  // Changed
    sw: PinDriver<'d, AnyIOPin, Input>,  // Changed
    last_clk: bool,
    position: i32,
}

impl<'d> Encoder<'d> {
    pub fn new(
        clk: PinDriver<'d, AnyIOPin, Input>, // Changed
        dt: PinDriver<'d, AnyIOPin, Input>,  // Changed
        sw: PinDriver<'d, AnyIOPin, Input>,  // Changed
    ) -> Self {
        let last_clk = clk.is_high();
        Self {
            clk,
            dt,
            sw,
            last_clk,
            position: 0,
        }
    }

    pub fn reset_position(&mut self, pos: i32) {
        self.position = pos;
    }

    pub fn update(&mut self) -> bool {
        let current_clk = self.clk.is_high();
        let mut changed = false;
        if current_clk != self.last_clk {
            if self.dt.is_high() != current_clk {
                self.position += 1;
            } else {
                self.position -= 1;
            }
            changed = true;
        }
        self.last_clk = current_clk;
        changed
    }

    pub fn get_position(&self) -> i32 {
        self.position
    }

    pub fn get_angle(&self, counts_per_90_deg: i32) -> f32 {
        (self.position as f32 / counts_per_90_deg as f32) * 90.0
    }

    pub fn is_pressed(&self) -> bool {
        self.sw.is_low()
    }
}
