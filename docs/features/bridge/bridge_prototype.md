# Smart Drawbridge Prototype Integration

## 1. Context of the Evidence

This evidence represents the final realization phase of the Smart Drawbridge project for "Smart Heaven City." It
demonstrates the transition from a breadboard concept to a fully functional physical prototype using an ESP32-S3
microcontroller and the Rust (Embassy) asynchronous framework. The project bridges the gap between software
state-machine logic and physical mechatronics, including 3D-printed components and high-density wiring.

## 2. Who Created the Evidence

- Author: Rocco Reus
- Role: Embedded & Robotics Engineer
- Date: April 1, 2026

## 3. What is the Goal of the Evidence

The goal is to prove that the bridge system is "Timing-Safe" and reliable under real-world conditions. Specifically,
this evidence validates:

- **Physical Integration:** That the 3D-printed deck and barriers operate without mechanical stalling.
- **Safety Interlocks:** That the system correctly uses "Layered Trust" (weight sensors, IR beams, and encoders) to
  prevent accidents.
- **Power Management:** That the software successfully manages high-current actuators (servos and steppers) within the
  500mA hardware limit through sequential activation.

## 4. What am I Watching in this Evidence?

<video src="../../assets/bridge_prototype.mp4" width="100%" controls></video>

In the demonstration video, you are observing the following sequence of events:

1. **Power-On Self-Test (POST):** The system performs an LED sweep via the SN74HC595 shift register and moves the servos
   to "Home" to verify wiring integrity.
2. **Homing Sequence:** The stepper motor moves the deck until the KY-025 magnetic reed switch confirms the bridge is in
   the "Safe Closed" position.
3. **Boat Detection & Safety Check:** An ultrasonic sensor detects an approaching vessel. Before opening, the system
   checks the HX711 load cells to ensure the deck is clear of cars (>0kg blocks opening).
4. **Opening Sequence:** The road barriers (servos) lower first, followed by the bridge deck (stepper) lifting once the
   barrier limits are reached.
5. **Re-open on Interruption:** During the closing phase, the KY-032 IR beam is intentionally broken, triggering an
   immediate safety re-opening to prevent "trapping" a vessel.

## 5. Additional Supporting Evidence

### A. Requirements & Acceptance Criteria (AC)

The following safety requirements were used to verify the prototype's success:

- **AC-01:** Deck must not open if weight is detected (100% success rate).
- **AC-02:** Bridge must reopen if IR beam breaks during closing.
- **AC-04:** Barrier arms must fully lower before stepper motion begins.

### B. Technical Design & Architecture

- **Finite State Machine (FSM):** The logic is governed by a strict state machine to prevent "illegal" transitions.
- **Layered Trust Model:** The software does not trust single sensors; it uses a rotary encoder to verify that the
  stepper motor actually moved, preventing "Lost Logic" during a stall.
- **Wiring Strategy:** To maintain signal integrity, the build uses a common ground and isolated 3.3V/5V rails.

### C. Power Usage Analysis

- Detailed calculations were performed to identify a peak demand of **~1460mA**, which exceeds the **500mA** power
  module limit.
- **Mitigation:** The Rust code implements "Sequential Activation Guards" to ensure servos and steppers never draw peak
  current simultaneously.

### D. Peer Review of Code

TODO add peer review notes and links here.

### E. Unit Tests & Linting Evidence

- **Linting:** The project utilizes cargo clippy to ensure idiomatic and safe Rust code.
    ![cargo clippy](../../assets/images/rocco/clippy-output.png)
- **Tests:** Startup tests were performed to ensure the HC-SR04 distance stability and HX711 calibration.