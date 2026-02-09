# Bridge

> One-liner: A small moving bridge that safely opens/closes with clear signals.

## Status
- Owner: TBD
- Tile: T4 (suggested)
- Build stage: Designing
- Last updated: YYYY-MM-DD

---

## Goal
Demonstrate a safe, visible bridge opening/closing sequence with limit detection and road blocking when raised.

**Success looks like:**
- [ ] Smooth movement with limit detection (no grinding)
- [ ] Road blocks/signals when bridge opens
- [ ] Reset returns to safe closed position

---

## Demo experience
**Trigger:** button press or timed event

**What happens:**
1. Warning lights/buzzer activate, road blocks drop
2. Bridge raises to open position, holds, then lowers
3. Road blocks lift, normal operation resumes

**Fail-safe behavior:**
- Stop movement immediately on obstruction/limit fault; stay blocked until reset

---

## Inputs (sensors / events)
| Input | Type | Purpose | Notes |
|------|------|---------|------|
| btn_open | button | manual trigger | on tile edge |
| lim_open | reed/limit switch | detect fully open | mount at hinge |
| lim_closed | reed/limit switch | detect fully closed | mount under deck |

---

## Outputs (actuators / UI)
| Output | Type | Purpose | Notes |
|------|------|---------|------|
| bridge_motor | servo/gear motor | raise/lower bridge | define angle range |
| road_block | servo/LED gate | block traffic when opening | both approaches |
| warn_lights | LEDs/buzzer | warn users during motion | flashing pattern |

---

## Hardware (BOM)
Microcontroller: ESP32 (TBD)  
Power: 5–12V depending on motor  
Parts:
- 1× servo or geared DC motor + driver
- 2× limit switches (open/closed)
- 2× small gates or LEDs for road block
- Buzzer (optional), wiring, mounts

Mounting & mechanics:
- Hinge mechanism with hard stops; conceal wiring through hinge channel

Wiring notes:
- Use separate supply for motor if noisy; common ground

---

## Software
Behavior/state machine:
- Idle → Warn/Block → Raise → Hold → Lower → Clear → Idle

Communication:
- Local initially; optional topic later: `sh/bridge/{tile}/state`

Config values:
- raise/lower speeds, hold time, debounce for limit switches

---

## Physical design (3D print / laser)
Files:
- CAD/STL folder: TBD

Design constraints:
- Safe finger gaps; protected pinch points

---

## Placement on tile
- Location: spans the road; ensure clearance for vehicles when closed
- Cable routing: under tile; strain relief at hinge

---

## Test plan (demo-ready)
Basic tests
- [ ] 10× open/close cycles without fault
- [ ] Limit switches reliably detect ends

Failure tests
- [ ] Power loss mid‑movement recovers to safe state
- [ ] Obstruction stops movement and keeps road blocked

Reset procedure
1. Power off; manually move to closed if safe
2. Power on; controller homes to closed via limit switch
3. Verify gates open and warning off

---

## Risks & open questions
Risks
- Motor torque and stall → size correctly; add current limits

Open questions
- [ ] Exact deck size/hinge placement