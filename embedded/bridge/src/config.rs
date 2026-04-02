use embassy_time::Duration;

// TODO
pub const STEPPER_IN1_PIN: u32 = 15;
pub const STEPPER_IN2_PIN: u32 = 16;
pub const STEPPER_IN3_PIN: u32 = 17;
pub const STEPPER_IN4_PIN: u32 = 18;

// LEDs are now connected to a shift register
pub const SHIFT_REGISTER_SER_PIN: u32 = 6;
pub const SHIFT_REGISTER_SRCLK_PIN: u32 = 7;
pub const SHIFT_REGISTER_RCLK_PIN: u32 = 8;

pub const SHIFT_REGISTER_OE_PIN: u32 = 9;

// HC-SR04 ultrasonic sensors
pub const TRIG1_PIN: u32 = 21;
pub const ECHO1_PIN: u32 = 4;
pub const TRIG2_PIN: u32 = 38; // 38 is a common GPIO, docs say "4 / 39", I'll use 38 and 39
pub const ECHO2_PIN: u32 = 39;

// MG90S Servos
pub const SERVO1_PIN: u32 = 5;
pub const SERVO2_PIN: u32 = 10;

// KY-040 Rotary Encoder
pub const ENCODER_CLK_PIN: u32 = 1;
pub const ENCODER_DT_PIN: u32 = 2;
pub const ENCODER_SW_PIN: u32 = 3;

// KY-025 Reed Module
pub const REED_PIN: u32 = 40;

// KY-032 IR Obstacle
pub const OBSTACLE_PIN: u32 = 11;

// Active Buzzer
pub const BUZZER_PIN: u32 = 12;

// HX711 Load Cell
pub const HX711_DATA_PIN: u32 = 41;
pub const HX711_SCLK_PIN: u32 = 42;

pub const FULL_ROTATION: i32 = 6400;

// TODO calibrate following placeholder to actual bridge opening value.

pub const ENCODER_FULL_ROTATION: i32 = 400; // Placeholder value for calibration
pub const ENCODER_STALL_THRESHOLD: i32 = 20; // Max allowed deviation in encoder counts

pub const FLASH_TICK_MS: u64 = 250;
pub const BARRIER_MOVE_DURATION: Duration = Duration::from_millis(2000);
pub const WARNING_DURATION: Duration = Duration::from_secs(3);
pub const BRIDGE_WAIT_DURATION: Duration = Duration::from_secs(5);
pub const STEP_INTERVAL: Duration = Duration::from_millis(5);

pub const BOAT_DETECTION_DISTANCE_MM: u32 = 50;
pub const BOAT_DETECTION_CONFIRMATION: Duration = Duration::from_millis(1000);
pub const WATER_PREP_DURATION: Duration = Duration::from_millis(2000);
pub const CLEARANCE_CHECK_DURATION: Duration = Duration::from_millis(2000);
pub const BRIDGE_TIMEOUT: Duration = Duration::from_secs(40);
pub const HOMING_TIMEOUT: Duration = Duration::from_secs(30);
pub const SENSOR_READ_TIMEOUT: Duration = Duration::from_secs(2);

pub const HOMING_EXTRA_STEPS: i32 = 200; // Extra steps after reed triggers to fully seat the bridge
