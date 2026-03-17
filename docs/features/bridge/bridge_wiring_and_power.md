# Wiring and Power Design

## 1. Electrical Strategy

To ensure the Smart Drawbridge is reliable and safe, the wiring is organized into three isolated domains: **Logic**,
**Sensing**, and **Actuation**. This separation prevents high-current motor noise from interfering with sensitive sensor
readings or causing the MCU to reset.

---

## 2. Power Architecture

The system utilizes a dual-rail power design to handle different load requirements.

### 2.1 Separate Power Rails

- **Logic Rail (3.3 V):** Powered by the ESP32-S3 internal regulator or the 3.3 V part of the power module for the MCU
  and logic-level chips (Shift Register, Encoder).
- **Actuator Rail (5 V):** Powered by the power module 5 V side to handle high-current spikes from the Stepper Motor,
  Servos, and Buzzer.

### 2.2 Shared Ground (Common GND)

All grounds from the power module, the ESP32, and every sensor/actuator are tied together. This ensures a stable reference
point for all control signals (PWM, Serial, and Digital I/O).

### 2.3 Protection & Stability

- **Voltage Dividers:** Essential for the HC-SR04 Echo pins to protect the 3.3V ESP32 pins from 5V signals.
- **Decoupling Capacitors:** A 100uF–470uF capacitor is placed across the 5V rail to smooth out voltage drops caused by
  sudden servo movements.

---

## 3. Signal Integrity

Because the bridge uses multiple sensor types, cable management and signal shielding are prioritized:

- **Analog Safety:** The HX711 (Weight Pads) wiring is kept as short as possible and routed away from the Stepper Motor
  wires to avoid electromagnetic interference (EMI).
- **I/O Expansion:** The **SN74HC595N Shift Register** is located close to the LED arrays to minimize long-run digital
  signal lines.

---

## 4. Hardware Verification (POST)

To ensure the wiring is correct before operation, the system performs a **Power-On Self-Test**:

1. **LED Sweep:** Cycles all traffic lights via the shift register.
2. **Servo Home:** Moves barriers to the open position to verify PWM signal.
3. **Buzzer Chirp:** Confirms the audible alarm circuit is closed.

---

## 5. Wiring Diagrams

For detailed pin-to-pin mapping, refer to the **[Technical Specs](./bridge_components_list.md)**.

![Fritzing wiring diagram](../../assets/images/rocco/fritzing-wiring-diagram.png)
![Simplified wiring diagram](../../assets/images/rocco/simplified_wiring_diagram.png)
