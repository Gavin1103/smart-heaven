# Feature: Smart Drawbridge (Ophaalbrug)

A high-precision automated bridge using feedback-loop sensors to manage boat and road traffic safely.

## Status
- **Owner:** Rocco Reus
- **Tile:** T2 (Bridge / Canal)
- **Build stage:** Prototyping / Software Development
- **Last updated:** 12-3-2026

---

## Goal
To simulate a Dutch "Ophaalbrug" that uses a feedback-loop (Rotary Encoder) and safety interlocks (IR/Reed) to ensure 100% reliable movement.

**Success looks like:**
- [ ] Bridge position is tracked via **KY-040 Encoder** to prevent motor stall.
- [ ] **KY-025 Reed Sensor** confirms "Safe-to-Drive" closed state for cars.
- [ ] **KY-032 Obstacle Sensor** prevents closing on boats.
- [ ] Full "Red + Green" preparation sequence for waterway traffic.

---

## Bill of materials

| Part | Quantity | Purpose | GPIO (ESP32-S3) |
| :--- | :--- | :--- | :--- |
| **ESP32-S3** | 1 | Main Controller | - |
| **28BYJ-48 Stepper** | 1 | Lift Mechanism | 15, 16, 17, 18 |
| **MG90S Servo** | 2 | Road Barriers | 5, 10 |
| **HC-SR04** | 2 | Approach Detection | 21, 4 / 39 |
| **KY-040 Rotary Encoder** | 1 | Position Feedback | 1, 2 |
| **KY-025 Reed Module** | 1 | "Home" Limit Switch | 40 |
| **KY-032 IR Obstacle** | 1 | Under-bridge Clearance | 11 |
| **Nautical/Car LEDs** | 8 | Traffic UI | 6, 7, 8, 9 |
| **Active Buzzer** | 1 | Warning Alarm | 12 |

---

## Software (Rust / Embassy)
**Behavior/state machine:**
- **Idle:** Road open. Bridge deck verified "Closed" via **KY-025**.
- **Warning:** Boat detected. Car signals flash.
- **Securing:** Barriers drop. Boat light: **Red + Green**.
- **Opening:** Stepper raises deck; **KY-040** confirms the exact angle.
- **Open:** Boat light: **Green**. 30s timer.
- **Closing:** Checks **KY-032** for clearance. If clear, lowers until **KY-025** triggers.

---

## Test plan (demo-ready)
- [ ] **Encoder Test:** Manually push bridge; Stepper must correct or stop.
- [ ] **Reed Test:** Bridge stops precisely when the magnet hits the sensor.
- [ ] **Obstacle Test:** Block the bridge path; movement must halt immediately.