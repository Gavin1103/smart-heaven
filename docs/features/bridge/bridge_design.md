# Feature: Smart Drawbridge (Ophaalbrug)

A smart automated bridge that detects boats from both directions, manages road traffic with dual barriers/lights, and lifts the deck using a winch system.

## Status
- **Owner:** Rocco Reus
- **Tile:** T2 (Bridge / Canal)
- **Build stage:** Prototyping / Software Development
- **Last updated:** 12-3-2026

---

## Goal
To simulate a Dutch "Ophaalbrug" using asynchronous Rust (Embassy) to manage multi-sensor inputs and coordinated actuator outputs for a 360-degree safety perimeter.

**Success looks like:**
- Boats detected from both East and West directions via ultrasonic sensors.
- Dual road barriers (North/South) synchronized to block car traffic.
- Under-bridge clearance check via IR beam prevents deck movement while a boat is underneath.
- Status LEDs reflect Dutch nautical signal standards (Red, Red+Green, Green).

---

## Demo experience
People will see a bridge with a red light. When a boat approaches from either side of the canal, a buzzer sounds and road lights flash. Two barrier arms drop to block cars. The boat light changes to Red+Green as the bridge deck rises. Once fully open, the boat light turns Green.

# Bill of materials

| Part                  | Quantity | Purpose                         | GPIO (ESP32-S3)        |
|:----------------------|:---------|:--------------------------------|:-----------------------|
| **ESP32-S3 DevKit**   | 1        | Main Controller                 | -                      |
| **28BYJ-48 Stepper**  | 1        | Main Bridge Lift (shared axle)  | 15, 16, 17, 18         |
| **MG90S Micro Servo** | 2        | Road Barriers (North & South)   | 5, 10                  |
| **HC-SR04 Sensor**    | 2        | Boat Detection (East & West)    | Trig: 21, Echo: 4 / 39 |
| **IR Beam Break**     | 1 set    | Under-bridge clearance safety   | 11                     |
| **Nautical LEDs**     | 4        | Red/Green sets (Boat signals)   | 7, 8                   |
| **Traffic LEDs**      | 4        | Red/Yellow sets (Car signals)   | 6, 9                   |
| **Active Buzzer**     | 1        | Audible warning for pedestrians | 12                     |

---

## Software (Rust / Embassy)
**Behavior/state machine:**
- **State: Idle** -> Road open (Servos 90°). Boat light: **Red**.
- **State: Warning** -> Boat detected. Car lights flash, Buzzer starts.
- **State: Securing Road** -> Servos rotate to 0° (Barriers down).
- **State: Preparing** -> Boat lights: **Red + Green**. Logic checks IR Beam; if clear, proceed.
- **State: Opening** -> Stepper rotates deck to `FULL_ROTATION`.
- **State: Open (Pass)** -> Boat lights: **Green**. Waits 30s. If any sensor (E, W, or IR) is active, timer resets.
- **State: Closing** -> Checks IR Beam. If clear, Stepper reverses.
- **Fail-safe:** If IR beam breaks during `Closing`, immediately return to `Opening`.

---

## Placement on tile
- **Location:** Central canal crossing.
- **Sensors:** HC-SR04s mounted on canal banks at 45° angles. IR Beam mounted 2cm above water level between pillars.
- **Cable routing:** Routed through a central channel under the tile to the main controller.

---

## Test plan (demo-ready)
**Basic test**
- [ ] Boat detected from East triggers sequence.
- [ ] Boat detected from West triggers sequence.
- [ ] Both barriers drop simultaneously.
- [ ] Red + Green light shows during lift.

**Failure tests**
- [ ] Break IR beam during closure: Bridge must re-open.
- [ ] Sensor blocked: Bridge stays in safe (closed) state.