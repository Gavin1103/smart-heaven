#pragma once

// ── I2C bus pins (ESP32-S3 DevKit) ────────────────────────────────────────
#define I2C_SDA_PIN  8
#define I2C_SCL_PIN  9

// ── I2C address ranges ───────────────────────────────────
#define ADDR_BRIDGE_MIN    0x10
#define ADDR_BRIDGE_MAX    0x1F

#define ADDR_TRAFFIC_MIN   0x20
#define ADDR_TRAFFIC_MAX   0x2F

#define ADDR_PARKING_MIN   0x30
#define ADDR_PARKING_MAX   0x3F
