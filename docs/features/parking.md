# Parking

> One-liner: Smart parking bays that detect occupancy and display availability.

## Status
- Owner: TBD
- Tile: T2 (suggested)
- Build stage: Designing
- Last updated: YYYY-MM-DD

---

## Goal
Detect when parking spots are taken and show availability locally (LED) and later on the dashboard.

**Success looks like:**
- [ ] Accurate detection for each bay
- [ ] Clear local indicator (green=free, red=occupied)
- [ ] Reset procedure returns all indicators to known state

---

## Demo experience
**Trigger:** car model placed/removed from bay or button to simulate

**What happens:**
1. Sensor detects occupancy
2. Bay indicator changes color
3. Optional message emitted for dashboard

**Fail-safe behavior:**
- If sensor noisy, default to free and log blink pattern until stable

---

## Inputs (sensors / events)
| Input | Type | Purpose | Notes |
|------|------|---------|------|
| bay1_detect | IR/ultrasonic/reed | detect vehicle in bay 1 | mount under/side |
| bay2_detect | IR/ultrasonic/reed | detect vehicle in bay 2 | mount under/side |

---

## Outputs (actuators / UI)
| Output | Type | Purpose | Notes |
|------|------|---------|------|
| bay1_led | RGB LED | show bay 1 status | G=free, R=occupied |
| bay2_led | RGB LED | show bay 2 status | G=free, R=occupied |
| sign_led | LED matrix (opt.) | show total free | optional |

---

## Hardware (BOM)
Microcontroller: ESP32 (TBD)  
Power: 5V (USB)  
Parts:
- 2× sensors (pick type) + mounts
- 3× LED indicators (or small matrix)
- Resistors, wiring, headers

Mounting & mechanics:
- Bays marked with paint/engraving; sensors protected from accidental hits

Wiring notes:
- Label per bay; keep connectors accessible from tile edge

---

## Software
Behavior/state machine:
- Per-bay debounce → set status → update indicators → emit (optional)

Communication:
- Local only initially; later MQTT/HTTP topic naming: `sh/parking/{tile}/bay/{n}`

Config values:
- debounce times, sensor thresholds

---

## Physical design (3D print / laser)
Files:
- CAD/STL folder: TBD

Design constraints:
- Indicators visible from audience; avoid glare

---

## Placement on tile
- Location: roadside parking along the main street
- Cable routing: under tile; strain relief near edge

---

## Test plan (demo-ready)
Basic tests
- [ ] 10× place/remove cycles per bay without false readings
- [ ] Indicators always match sensor state

Failure tests
- [ ] Sensor blocked produces safe default
- [ ] Power cycle restores last known safe defaults

Reset procedure
1. Long-press button to clear all bays to free
2. Power-cycle controller
3. Verify indicators show correct start state

---

## Risks & open questions
Risks
- Sensor cross-talk between adjacent bays → add shielding/threshold tuning

Open questions
- [ ] Number of bays and spacing