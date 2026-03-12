# Smart Drawbridge (Ophaalbrug)

> One-liner: An automated Dutch ophaalbrug that uses dual-side detection and IR safety interlocks to balance boat and road traffic.

## Status
- Owner: Rocco Reus
- Tile: T2 (Canal / Road Crossing)
- Build stage: Prototyping (Rust/Embassy)
- Last updated: 2026-03-12

---

## Goal
Demonstrate a safe, fully autonomous bridge sequence that handles multi-directional boat traffic and ensures waterway clearance before closing.

**Success looks like:**
- [ ] Reliable boat detection from both directions (East/West)
- [ ] Safe "Red + Green" signal sequence and road blocking (North/South)
- [ ] IR Beam interlock prevents closing on vessels under the deck
- [ ] Smooth stepper-driven lift mechanism with precise positioning

---

## Demo experience
**Trigger:** HC-SR04 ultrasonic sensors (boat approach)

**What happens:**
1. **Warning:** Road lights flash and buzzer sounds.
2. **Block:** Dual servos drop barrier arms (North/South).
3. **Prepare:** Boat lights switch to **Red + Green**; system checks IR clearance beam.
4. **Open:** Stepper motor lifts the bridge deck to `FULL_ROTATION`.
5. **Pass:** Boat lights switch to **Green** for 30 seconds (resets if sensors remain active).
6. **Close:** System verifies IR beam is clear, then lowers the deck. Normal road traffic resumes.

**Fail-safe behavior:**
- **Obstruction:** If the IR beam is broken during the "Closing" phase, the bridge immediately halts and returns to the fully open state.
- **Lost Logic:** System defaults to "Bridge Closed / Road Open" on reboot.

---

## Inputs (sensors / events)
| Input | Type | Purpose | Notes |
|------|------|---------|------|
| sonar_east | HC-SR04 | Boat approach | Mounted at 45° on east bank |
| sonar_west | HC-SR04 | Boat approach | Mounted at 45° on west bank |
| ir_clearance| IR Beam Break| Under-bridge safety| Mounted 2cm above water line |
| stepper_home| Limit Switch | Calibration | Ensures deck is at 0° on startup |

---

## Outputs (actuators / UI)
| Output | Type | Purpose | Notes |
|------|------|---------|------|
| lift_motor | 28BYJ-48 Stepper| Raise/lower deck | Precise step counting (7096 steps) |
| road_barriers| 2× MG90S Servos | Block traffic | North and South road approaches |
| boat_signals | 4× Red/Green LEDs| Nautical signals | Follows Dutch standards |
| road_signals | 4× Red/Yellow LEDs| Car signals | Flashing warning pattern |
| alarm_buzzer | Active Buzzer | Audible warning | Safety alert during movement |

---

## Hardware (BOM)
Microcontroller: **ESP32-S3** (supports async Rust/Embassy)  
Power: 5V (USB or External MB-102 supply)

**Parts:**
- 1× 28BYJ-48 Stepper Motor + ULN2003 Driver
- 2× MG90S Micro Servos
- 2× HC-SR04 Ultrasonic Sensors
- 1× IR Beam Break Sensor (Transmitter/Receiver)
- 8× LEDs (Assorted colors), 1× Buzzer, Jumper wires

---

## Software
**Behavior/state machine (Rust/Embassy):**
- **Idle:** Road Open / Water Blocked (Red).
- **Warning/Securing:** Road Flashing / Servos dropping barriers.
- **Preparing:** Water Red+Green / Motors engaged.
- **Opening/Open:** Water Green / Bridge raised.
- **Closing:** Safety check IR / Reverse Stepper.

**Config values:**
- `FULL_ROTATION`: 7096 steps
- `BOAT_THRESHOLD`: 200mm
- `CLEARANCE_TIMEOUT`: 30s

---

## Physical design (3D print / laser)
- **Mechanism:** Ophaalbrug (Drawbridge) style with a top-mounted winch or pivot-axle stepper.
- **Constraints:** Max height 200mm; Deck width 100mm.
- **Safety:** Hidden wiring through hollow bridge pillars.

---

## Placement on tile
- **Location:** Spans a central canal (T2); road runs North-South, water East-West.
- **Cable routing:** All sensor/actuator cables routed through sub-tile channels.

---

## Test plan (demo-ready)
**Basic tests**
- [ ] 10× successful triggers from both East and West sonar.
- [ ] Servos sync perfectly to block both road lanes.

**Failure tests**
- [ ] IR beam break during closure triggers immediate re-opening.
- [ ] Stepper motor skips: Limit switch recalibrates position on next cycle.

**Reset procedure**
1. Ensure no boats are under the bridge.
2. Power on; Stepper will "home" to the closed position.
3. Verify Servos lift barriers and LEDs return to Idle (Red for water).