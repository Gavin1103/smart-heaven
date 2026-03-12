# Feature: Busstop

A digital bus stop that detects an approaching bus and displays bus arrival information on an OLED screen.

## Status
- **Owner:** Denzel
- **Tile:** T1
- **Build stage:** Idea / research
- **Last updated:** 5-3-2026

---

## Goal
The goal of this feature is to simulate a smart bus stop that can detect when a bus is approaching and display information to passengers.

**Success looks like:**
-  Bus is detected using a distance sensor
-  OLED screen displays bus arrival information
-  System runs continuously without errors

---

## Demo experience
People will see a bus stop with a small digital display that updates when a bus approaches.

# Bill of materials

- ESP32 S3
- OLED Display 2x
- HC-SR04 Ultrasonic sensor
- Breadboard
- Jumper wires
- Power supply


| Part number| Manufacturer | Description| Quantity | Price (incl VAT) | Subtotal (incl VAT) | Example url:
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| ESP32-S3-DevKitC-1 | Espressif Systems | ESP32-S3 DevKitC-1 WiFi & Bluetooth development board | 1 | euro 12,50 | euro 12,50 |[ESP32-S3](https://www.tinytronics.nl/en/development-boards/microcontroller-boards/with-wi-fi/espressif-esp32-s3-devkitc-1-n32r16v-32mb-flash-16mb-psram) |
| SSD1306-0.96-I2C | Solomon Systech | 0.96 inch OLED display module 128x64 I2C SSD1306| 2 | euro 5,95 | euro 5,95 | [OLED-Display](https://www.tinytronics.nl/en/displays/oled/oled-display-0.96-inch-i2c)|
| HC-SR04 | ElecFreaks | HC-SR04 ultrasonic distance sensor module | 1 | euro 3,50 | euro 3,50 |[Sensor](https://www.tinytronics.nl/en/sensors/distance/ultrasonic-distance-sensor-hc-sr04) |
| MB-102 | HW Group | MB-102 solderless breadboard power supply module | 1 | euro 4,25 | euro 4,25 | [Breadboard](https://www.tinytronics.nl/en/power/power-supplies/breadboard-power-supply-mb102) |
| DUPONT-MM-20 | SparkFun | Dupont jumper wires male-to-male 20 cm | ~10 | euro 0,15 | euro 1,50 | [Jumpwires](https://www.sparkfun.com/jumper-wires-standard-7-m-m-30-awg-30-pack.html) |


**Trigger:**
- button press / sensor detects / timer / remote command

**What happens:**
1. step 1
2. step 2
3. step 3 

**Fail-safe beha1vior:**
- describe what it does if something goes wrong

---

## Inputs (sensors / events)
| Input | Type | Purpose | Notes |
|------|------|---------|------|
| name | IR / ultrasonic / LDR / reed switch / button | why | mounting / placement |

---

## Outputs (actuators / UI)
| Output | Type | Purpose | Notes |
|------|------|---------|------|
| name | LED / servo / motor / display / buzzer | why | movement range / brightness |

---

## Hardware (BOM)
**Microcontroller:** ESP32 / Arduino / Raspberry Pi Pico / etc.  
**Power:** 5V / 12V / USB (+ estimated current)  
**Parts list:**
- part 1
- part 2
- part 3

**Mounting & mechanics:**
- how it attaches to the tile
- moving parts + safety stops / limit switches

**Wiring notes:**
- connector type, cable length limits, label scheme

---

## Software
**Behavior/state machine (short):**
- State A: ...
- State B: ...
- State C: ...

**Communication (if any):**
- Local only / Serial / MQTT / HTTP
- Topic/endpoint naming (if used): `example/topic`

**Config values:**
- timing: ms/s
- thresholds: sensor threshold
- servo angles: min/max

---

## Physical design (3D print / laser)
**Files:**
- CAD: link or folder path
- STL/DXF: link or folder path

**Design constraints:**
- max footprint: mm x mm
- max height: mm
- tolerances: e.g. 0.2mm
- material: PLA/PETG/wood/acrylic

---

## Placement on tile
- **Location:** near road / corner / center
- **Green space impact:** still ≥10%? yes/no
- **Cable routing:** under tile / channel / edge

---

## Test plan (demo-ready)
**Basic test**
- [ ] Trigger works 10 times in a row
- [ ] Output behaves correctly
- [ ] No loose wires / no snagging parts

**Failure tests**
- [ ] Sensor blocked / noisy input
- [ ] Power unplug/replug
- [ ] Movement hits limit safely

**Reset procedure (IMPORTANT)**
1. describe how to reset to safe state
2. describe how to restart software
3. describe how to verify it’s ready

---

## Risks & open questions
**Risks**
- risk 1 + mitigation
- risk 2 + mitigation

**Open questions**
- [ ] question 1
- [ ] question 2

---

## Notes / decisions
Add anything important so we don’t forget later.
