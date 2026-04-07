# Realise: City Hub Bus Prototype Implementation

**Author:** Rocco Reus – Embedded & Robotics Engineer  
**Date:** April 4, 2026  
**Version:** 1.0

---

## 1. Context of the Evidence

This evidence represents the realization of a small-scale City Hub prototype.

The goal is to validate the core architectural concepts of the Smart City system before full integration.

Specifically, this prototype focuses on:

- shared bus communication (I2C)
- safe voltage interfacing (5V ↔ 3.3V)
- Rust-based hardware interaction

---

## 2. Who Created the Evidence

- Author: Rocco Reus
- Role: Embedded & Robotics Engineer
- Contribution: Design and implementation of the City Hub bus prototype

---

## 3. Goal of the Evidence

The goal of this evidence is to demonstrate that:

- multiple devices can share a single communication bus
- 5V devices can safely interact with a 3.3V MCU using a logic level shifter
- Rust (Embassy) can reliably communicate with multiple devices
- the system is stable under real-world conditions

---

## 4. Introduction

This prototype serves as a proof-of-concept for the City Hub architecture.

Instead of connecting all devices directly via GPIO, a shared communication bus is used to reduce pin usage and improve scalability.

---

## 5. Implementation Overview

### Hardware Setup

The prototype consists of:

- ESP32-S3
- Logic Level Shifter (TXS0108E)
- I2C bus (SDA / SCL)
- 2–3 devices:
    - example: Wii Nunchuck (I2C)
    - example: 5V Ultrasonic sensor
    - optional: IO expander / sensor module

---

### Software Setup

The system is implemented in Rust using the Embassy framework.

Key features:

- shared-bus implementation
- asynchronous task execution
- I2C communication layer
- device scanning and reading

---

## 6. Implementation Process

### Step 1 – Bus Setup

- SDA and SCL configured
- pull-up resistors applied
- bus initialized in Rust

---

### Step 2 – Logic Level Shifting

- LLS connected between ESP32 and 5V devices
- verified safe voltage translation

---

### Step 3 – Device Integration

- multiple devices connected to same bus
- unique I2C addresses used

---

## 7. Results

---

### 7.1 Bus Detection (Scanner)

#### 🎥 What am I watching?

This video shows the I2C bus scanner detecting connected devices.

<video controls width="70%">
  <source src="PLACEHOLDER_bus_scanner.mp4" type="video/mp4">
</video>

---

#### 🎬 What to film

1. Start system
2. Open serial monitor
3. Show detected I2C addresses
4. Connect/disconnect device → show change

---

#### Expected behavior

- All connected devices are detected
- No address conflicts

---

#### Observed behavior

The system successfully detects all connected devices on the bus.

---

## 7.2 Sensor Communication

#### 🎥 What am I watching?

This video shows real-time data being read from a sensor via the I2C bus.

<video controls width="70%">
  <source src="PLACEHOLDER_sensor_reading.mp4" type="video/mp4">
</video>

---

#### 🎬 What to film

1. Sensor connected via LLS
2. Show live readings in terminal
3. Interact with sensor (move object etc.)

---

#### Expected behavior

- Stable sensor readings
- No crashes or invalid values

---

#### Observed behavior

Sensor data is read correctly through the shared bus.

---

## 7.3 Voltage Safety Validation

#### 🎥 What am I watching?

This video shows a 5V sensor safely interacting with the ESP32 through the logic level shifter.

<video controls width="70%">
  <source src="PLACEHOLDER_lls_test.mp4" type="video/mp4">
</video>

---

#### 🎬 What to film

1. Show wiring (LLS clearly visible)
2. Show 5V device connected
3. Show working communication

---

#### Expected behavior

- No MCU resets
- No unstable behavior

---

#### Observed behavior

The system operates safely with mixed voltage levels.

---

## 7.4 Error / Panic Handling

#### What is shown?

This section documents issues encountered during development.

---

### Example issue

- Problem: I2C bus locked when device disconnected during operation
- Cause: incomplete error handling
- Solution: reinitialize bus / add retry logic

---

## 8. Validation of Design

The prototype confirms that:

- I2C reduces GPIO usage significantly
- multiple devices can share the same bus
- LLS enables safe voltage translation
- Rust is suitable for embedded bus control

---

## 9. Reflection

Key insights:

- bus-based systems scale better than direct wiring
- hardware errors must be handled in software
- asynchronous execution improves responsiveness

---

## 10. Next Steps (Transfer)

- integrate multiple tiles into one system
- combine Rust + C++
- expand address mapping strategy

---

## 11. Conclusion

The City Hub prototype demonstrates that a shared bus architecture is feasible and safe.

This validates the core design decisions for the Smart City system.