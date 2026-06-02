# Design: Smart City Physical & Electrical Integration Blueprint

**Author:** Rocco Reus – Embedded & Robotics Engineer  
**Date:** May 28, 2026  
**Version:** 1.0 <br>
**Classification:** Internal <br>
**Company:** Smart Heaven B.V.

---

## Table of Contents

<!-- TOC -->
* [Design: Smart City Physical & Electrical Integration Blueprint](#design-smart-city-physical--electrical-integration-blueprint)
  * [Table of Contents](#table-of-contents)
  * [1. Introduction](#1-introduction)
    * [1.1 Target Audience](#11-target-audience)
  * [2. Design Requirements and Constraints](#2-design-requirements-and-constraints)
    * [2.1 Table 1: Requirements](#21-table-1-requirements)
  * [3. System Integration Topology](#3-system-integration-topology)
    * [3.1 Figure 1 – System Integration Topology](#31-figure-1--system-integration-topology)
  * [4. Electrical Wiring Schematic](#4-electrical-wiring-schematic)
    * [4.1 Figure 2 – Electrical Wiring Schematic](#41-figure-2--electrical-wiring-schematic)
    * [4.2 Master Pin Map](#42-master-pin-map)
    * [4.3 5 V Echo Protection and the Shared Trigger](#43-5-v-echo-protection-and-the-shared-trigger)
  * [5. Power Distribution and Safety](#5-power-distribution-and-safety)
    * [5.1 Figure 3 – Power Distribution and Grounding](#51-figure-3--power-distribution-and-grounding)
    * [5.2 Table 2: Rail Current Budget](#52-table-2-rail-current-budget)
  * [6. Physical Mounting and Cable Routing](#6-physical-mounting-and-cable-routing)
    * [6.1 Figure 4 – Physical Mounting and Cable Routing](#61-figure-4--physical-mounting-and-cable-routing)
    * [6.2 Table 3: Per-Tile Connector and Harness Plan](#62-table-3-per-tile-connector-and-harness-plan)
  * [7. Bus Integrity and Collision Avoidance](#7-bus-integrity-and-collision-avoidance)
    * [7.1 Table 4: I²C Address Map](#71-table-4-ic-address-map)
  * [8. Maintenance and Swappability](#8-maintenance-and-swappability)
  * [9. Verification Plan](#9-verification-plan)
    * [9.1 Table 5: Hardware Bring-Up Checklist](#91-table-5-hardware-bring-up-checklist)
  * [10. References](#10-references)
<!-- TOC -->

---

## 1. Introduction

The Smart Heaven city simulation has reached its final integration sprint. Until now, each infrastructure subsystem —
the parking lot, the railway crossing, the traffic-light crossing, and the modular bridge — was built and tested in
isolation on its own breadboard. This document is the **Integration Blueprint**: the single physical and electrical
design that consolidates those isolated prototypes into one unified, breadboard-free city, wiring every module into the
central ESP32-S3 master bus and the shared power rails.

The blueprint operationalises the [Multi-Subsystem Pin & Power Resource Audit](./subsystem-pin-power-audit.md) (Reus,
2026c): the audit established *what* fits (a collision-free 25-pin map with one shared sonar trigger, on a 500 mA-limited
5 V rail), and this design specifies *how* it is physically realised — the topology, the wiring schematic, the power
distribution, and the physical mounting and cable routing. It also extends the modular bus architecture defined in the
earlier City Hub design (Reus, 2026d), now applied to the real, fully-populated city.

### 1.1 Target Audience

This document is written for the **Smart Heaven embedded project group** (Rocco, Bram, Hugo), who will execute the
physical wiring and assembly, and for the **project evaluator/instructors**, who review the integration for electrical
safety and architectural soundness. It assumes embedded-systems familiarity (GPIO, I²C, level-shifting, power rails).
The Deployment Advisory (Reus, 2026e, *in preparation*) translates this blueprint for the non-technical City Mayor.

---

## 2. Design Requirements and Constraints

The Smart Heaven city is subject to requirements originating from the project assignment, sprint objectives, and city-wide integration decisions. These high-level requirements are translated into concrete engineering requirements that guide the physical and electrical integration design.

### 2.1 Requirement Traceability

| Source Requirement                                  | City Requirement                                                           | Derived Design Requirement                    |
|-----------------------------------------------------|----------------------------------------------------------------------------|-----------------------------------------------|
| Different challenges should integrate into one city | All subsystems must operate simultaneously within one city architecture    | R1 Collision-free single pin map              |
| Design a power grid for the full city (Sprint 1)    | The city requires a unified and safe power architecture                    | R5 Dual-rail power architecture               |
| Everything must be scalable (Sprint 2)              | Additional bridge modules must be added without redesigning the controller | R7 Unique I²C addressing and bus architecture |
| No breadboards (Sprint 3)                           | Permanent deployment wiring is required                                    | R8 Breadboard-free connectorised harness      |
| City must be maintainable                           | Faults must be isolated quickly and tiles must be replaceable              | R9 Maintainable and labelled wiring           |
| City must be fully integrated                       | All sensors and actuators must fit within ESP32-S3 resource limits         | R2 GPIO budget compliance                     |
| Project requires communication documentation        | Communication architecture must be documented and verifiable               | R7 Bus integrity and address management       |
| City consists of multiple student-owned tiles       | Every tile must operate independently while remaining part of the city     | R10 Per-tile independent power architecture   |
| Scalability requirement (Sprint 2)                  | Additional bridge sections must be possible                                | R11 Three bridge nodes with unique addresses  |

### 2.2 Derived Design Requirements

The translated engineering requirements form the acceptance criteria for the integration blueprint.

| #   | Requirement                          | Source / rationale                                                                |
|-----|--------------------------------------|-----------------------------------------------------------------------------------|
| R1  | Collision-free single pin map        | Merged firmware must be valid as if all modules share one ESP32-S3 (audit §2)     |
| R2  | Fit the ~25-pin clean GPIO budget    | DevKitC-1 octal-PSRAM reserves GPIO35–37; native USB preserved (audit §6)         |
| R3  | Single shared sonar trigger (GPIO4)  | Frees the pins that let the map fit on direct GPIO (audit §11)                    |
| R4  | 5 V HC-SR04 echoes protected         | 1 kΩ series resistor on every echo line into the 3.3 V MCU (audit §7.2)           |
| R5  | Dual-rail power, separated           | 3.3 V logic vs 5 V actuators; common star ground (audit §10; Reus, 2026b)         |
| R6  | Stay within the 5 V / 500 mA rail    | Sequential servo activation; no simultaneous ~1200 mA servo inrush (audit §10)    |
| R7  | No data-bus collisions               | Unique I²C addresses; correct pull-ups; bus capacitance in spec (§7)              |
| R8  | Breadboard-free, swappable tiles     | Connectorised harness; consistent per-tile cabling (tile-map standard)            |
| R9  | Maintainable / labelled              | Every cable and connector labelled for fault isolation (§8)                       |
| R10 | Per-tile independent power           | Each tile self-powers in deployment; USB-C 5 V primary, 9 V battery fallback (§5) |
| R11 | Three Bridge I²C nodes, unique addrs | Tiles E/F/G each carry an MCP23017 + PCA9685; chip addresses must be unique (§7)  |

---

## 3. System Integration Topology

Figure 1 is the system at a glance: how power enters and splits into the two rails, where the ESP32-S3 master sits, what
rides the shared I²C bus, and which subsystems are wired directly to GPIO. It deliberately keeps **power paths and data
paths visually separate** so the rail separation (R5) is obvious.

### 3.1 Figure 1 – System Integration Topology

<p align="center">
  <img src="../assets/images/rocco/integration_figure1_topology.png" width="600"/>
</p>

**Figure 1:** End-to-end integration topology of the Smart Heaven city. USB-C 5 V enters power conditioning, which feeds
a 3.3 V logic rail and a 5 V actuator rail. The ESP32-S3 master drives three directly-wired subsystems (traffic, railway,
parking) and acts as I²C master to **three Bridge nodes** (tiles E/F/G, each an MCP23017 + PCA9685) and the parking OLED,
all on the same two-wire bus. A single shared sonar trigger line fans out to all seven HC-SR04 sensors.

> **On the single Bridge node in Figure 1:** the topology deliberately draws **one** Bridge node as the representative
> pattern. Because every bridge node attaches to the I²C bus identically (a new address, no new controller pins), the
> diagram shows the *method* of adding a node; the city's three nodes (E/F/G, Figures 2 and 4) are simply this same drop
> replicated. This is the visual argument for the platform's scalability (see the Deployment Advisory, Reus, 2026e, §5).

---

## 4. Electrical Wiring Schematic

Figure 2 is the pin-level schematic — the safety-critical artifact that proves there are no short circuits and no
double-driven pins. Every signal in §4.1 appears here with its protection and ground.

### 4.1 Figure 2 – Electrical Wiring Schematic

<p align="center">
  <img src="../assets/images/rocco/integration_figure2_schematic.png" width="700"/>
</p>

**Figure 2:** Full electrical schematic of the integrated city, drawn from the master pin map (§4.1). Each HC-SR04 echo
returns through a 1 kΩ series resistor into the MCU; the shared trigger drives all sensors from GPIO4; the 595 shift
registers fan out the LEDs; the servos take PWM on GPIO1/2; all grounds tie to a single star point.

> **Figure 2 must show:** every peripheral wired to the exact GPIO in Table (§4.1); a **1 kΩ series resistor on each of
> the 7 echo lines**; the shared TRIG net to all 7 sonars; traffic 595 (DS/ST_CP/SH_CP = 5/6/7) and the optional parking
> 595 daisy-chained off it; railway servos on GPIO1/2 with their PWM source; LED current-limit resistors; the I²C bus
> with pull-ups; and the single common ground. Label every net.

### 4.2 Master Pin Map

Authoritative pin assignment for the merged firmware, carried over from audit §8.3. Reserved/untouched: GPIO 26–37
(flash + octal PSRAM), 43/44 (UART0 debug), 19/20 (native USB — **preserved**), 46/3/0 (strapping). Exactly one
strapping pin (GPIO45) is used; it disappears if the parking 595 is daisy-chained (§4.2).

| GPIO | Assignment                       | GPIO | Assignment                          |
|------|----------------------------------|------|-------------------------------------|
| 1    | Railway servo 1                  | 16   | Traffic crossing green              |
| 2    | Railway servo 2                  | 17   | Traffic crossing orange             |
| 4    | **Shared sonar TRIG (all 7)**    | 18   | Traffic crossing red                |
| 5    | Traffic crossing 595 data        | 21   | Railway sonar echo 2                |
| 6    | Traffic crossing 595 latch       | 38   | Railway signal 1 LED A              |
| 7    | Traffic crossing 595 clock       | 39   | Railway signal 1 LED B              |
| 8    | I²C SDA (shared)                 | 40   | Railway signal 2 LED A              |
| 9    | I²C SCL (shared)                 | 41   | Railway signal 2 LED B              |
| 10   | Parking 595 data                 | 42   | Parking 595 latch                   |
| 11   | Traffic crossing echo T2         | 47   | Parking sonar echo 1                |
| 12   | Traffic crossing echo T3         | 48   | Parking sonar echo 2                |
| 13   | Traffic crossing echo T1         | 45 † | Parking 595 clock (strapping)       |
| 14   | Railway sonar echo 1             | 15   | Traffic crossing buzzer             |

> ⚠️ **Design Note on GPIO45.** The parking lot's shift-register clock is mapped to GPIO45, which is an ESP32-S3
> bootstrapping pin controlling internal flash voltage. While functional in simulation, to ensure absolute electrical
> stability during a real unified master boot, the recommended production path is to execute the optional 595 chain
> optimization (§4.3) — daisy-chaining Tile D's shift register directly off Tile A's shift register — to free this pin
> completely.

> **Firmware reconciliation (action).** The railway firmware's current `apps/embedded/smart_city_v2/include/city_config.h`
> declares separate per-sonar triggers and pins that overlap the traffic crossing. It must be updated to match this map
> and the shared GPIO4 trigger before integration (audit §8.1.1).

### 4.3 5 V Echo Protection and the Shared Trigger

- **Echo protection (R4).** The HC-SR04 echo is a 5 V signal driven into a non-5 V-tolerant pin. Each of the seven echo
  lines carries a **1 kΩ series resistor**, limiting clamp-diode current to ~1–2 mA (audit §7.2). The schematic must
  show this resistor on every echo; verifying it on each board is the priority check on the railway tile.
- **Shared trigger (R3).** All seven sensors share one TRIG net on GPIO4. Triggers are momentary, data-less pulses, so
  one output can fire them together. The trade-off — simultaneous-ping echo cross-talk — is low because tiles are
  physically separated, and is further contained by gating each echo window in firmware (audit §11).
- **Optional 595 chain.** Daisy-chaining parking's 595 off the traffic crossing's 595 removes parking's three dedicated
  control pins, eliminating the single GPIO45 strapping-pin use and freeing additional headroom.

---

## 5. Power Distribution and Safety

Figure 3 details how the single USB-C 5 V input is conditioned into the two rails and how grounding is handled. The
governing fact (audit §10) is that the railway's two SG90 servos can pull **~1200 mA combined inrush** against a **500 mA
rail** — so rail separation and sequential actuation are not optional.

### 5.1 Figure 3 – Power Distribution and Grounding

<p align="center">
  <img src="../assets/images/rocco/integration_figure3_power.png" width="600"/>
</p>

**Figure 3:** Power tree. USB-C 5 V feeds the actuator rail and a regulator producing the 3.3 V logic rail; both return
to a single star-ground. Per-rail peak budgets are annotated, and the servo rail is shown with sequential-activation
control.

> **Figure 3 must show:** USB-C 5 V source; the regulator/buck producing 3.3 V; the **two rails** (logic vs actuator)
> clearly separated; the **star-ground** point common to MCU and peripherals; current-budget annotations per rail; and
> the servo branch flagged for sequential (one-at-a-time) activation.

### 5.2 Table 2: Rail Current Budget

| Rail         | Major loads                                     | Peak estimate                     | Limit / note                           |
|--------------|-------------------------------------------------|-----------------------------------|----------------------------------------|
| 5 V actuator | 2× SG90 servo (railway), 7× HC-SR04             | ~1200 mA (servo inrush dominates) | **500 mA rail** → sequence servos (R6) |
| 3.3 V logic  | ESP32-S3 (Wi-Fi), 595s + all LEDs, buzzer, OLED | ~315 mA + ~240–350 mA MCU         | Keep within regulator rating           |
| Ground       | Single star-ground common to all of the above   | —                                 | Mandatory shared reference (R5)        |

*Figures carried from audit §10; see Reus (2026b) for the servo inrush basis.*

> **Power source and the per-tile reality.** The primary source is **USB-C 5 V**. In deployment **each tile carries its
> own power and its own components**, so the shared 500 mA rail above is the *unified-model worst case* — it bounds the
> design as if every load sat on one supply, which is what keeps the firmware valid (cf. the pin-map model, audit §2),
> not how current actually flows tile-to-tile. If a combined bench bring-up *does* exceed the USB-C budget — most likely
> the railway's ~1200 mA servo inrush (R6) — the **9 V battery → 5 V buck → 3.3 V regulator** path shown in the Fritzing
> schematic (Figure 2) is the fallback supply. Either way, the dual-rail split and single star-ground (R5) are unchanged.

---

## 6. Physical Mounting and Cable Routing

Figure 4 places the design on the physical model: the 5-tile line (`docs/layout/tile-map.md`), where each subsystem
sits, where the central ESP32-S3 board and power entry mount, and how cabling runs between swappable tiles (R8).

### 6.1 Figure 4 – Physical Mounting and Cable Routing

<p align="center">
  <img src="../assets/images/rocco/integration_figure4_layout.png" width="700"/>
</p>

**Figure 4:** Annotated physical layout of the city tiles. Each tile is labelled with its subsystem; the central
controller board and USB-C power entry are located centrally with cable channels to each tile. Connector points are
marked so tiles remain individually removable.

> **Figure 4 must show (annotate `docs/assets/plattegrond-stad.png` or the 5-tile line):** which tile holds traffic /
> railway / bridge / parking; the mounting location of the central ESP32-S3 board and power entry; the cable-routing
> channels between tiles; and labelled connector points at each tile boundary for swappability.

### 6.2 Table 3: Per-Tile Connector and Harness Plan

| Tile | Subsystem        | Signals to central board                          | Power rail(s)       | Connector       |
|------|------------------|---------------------------------------------------|---------------------|-----------------|
| A    | Traffic crossing | TRIG (shared), 3× echo, 595 + R/Y/G, buzzer       | 5 V + 3.3 V + GND   | J-TRAF          |
| B    | Railway crossing | TRIG (shared), 2× echo, 2× servo, 4× LED          | 5 V + 3.3 V + GND   | J-RAIL          |
| C    | Central control  | ESP32-S3 master + power entry (the hub itself)    | source + both rails | Power + MCU hub |
| D    | Parking lot      | TRIG (shared), 2× echo, 595 + 2× RGB, I²C OLED    | 5 V + 3.3 V + GND   | J-PARK          |
| E    | Bridge node #1   | I²C (SDA/SCL) only — MCP23017 0x20 + PCA9685 0x40 | 5 V + 3.3 V + GND   | J-BRDG-1        |
| F    | Bridge node #2   | I²C (SDA/SCL) only — MCP23017 0x21 + PCA9685 0x41 | 5 V + 3.3 V + GND   | J-BRDG-2        |
| G    | Bridge node #3   | I²C (SDA/SCL) only — MCP23017 0x22 + PCA9685 0x42 | 5 V + 3.3 V + GND   | J-BRDG-3        |

Tile IDs and connectors are taken from the physical layout (Figure 4). The seven-tile line is A–G; the central hub
(Tile C) is the single point where power enters and the ESP32-S3 sits. The three Bridge nodes (E/F/G) take **no direct
GPIO** — they ride the shared I²C bus only, which is why they cost no pins in the budget (audit §5).

> **595 count to confirm.** Figure 1 labels the traffic crossing "595×3" while the audit models it with one 595 (3
> control lines). Confirm the physical shift-register count per tile and align this table, §4 and Figure 1 to it.

---

## 7. Bus Integrity and Collision Avoidance

Two collision classes must be designed out (R1, R7): **GPIO-number collisions** on the direct pins (resolved by the
single master pin map in §4.1) and **address collisions** on the shared I²C bus. The bus is a 2-wire multidrop bus
(SDA=GPIO8, SCL=GPIO9) with one master (ESP32-S3) and several addressed slaves. Each physical device must hold a unique
7-bit address, the bus needs correct pull-ups, and total bus capacitance must stay within the I²C specification.

### 7.1 Table 4: I²C Address Map

| Physical device (chip)        | Address | Role                                | Set by                         |
|-------------------------------|---------|-------------------------------------|--------------------------------|
| Bridge #1 (Tile E) MCP23017   | 0x20    | GPIO expander                       | address pins / jumpers (base)  |
| Bridge #1 (Tile E) PCA9685    | 0x40    | PWM driver                          | address pins / jumpers (base)  |
| Bridge #2 (Tile F) MCP23017   | 0x21    | GPIO expander                       | address pins / jumpers         |
| Bridge #2 (Tile F) PCA9685    | 0x41    | PWM driver                          | address pins / jumpers         |
| Bridge #3 (Tile G) MCP23017   | 0x22    | GPIO expander                       | address pins / jumpers         |
| Bridge #3 (Tile G) PCA9685    | 0x42    | PWM driver                          | address pins / jumpers         |
| Parking OLED (Tile D)         | 0x3C    | Display (SSD1306, 0x3D alt)         | fixed / solder bridge          |

Three bridge nodes share the bus, so each MCP23017 and each PCA9685 must hold a **distinct** address. The MCP23017's
three address pins give 0x20–0x27 and the PCA9685's six give 0x40–0x7F, so the scheme above (MCP 0x20/0x21/0x22, PCA
0x40/0x41/0x42) is collision-free with plenty of room. These physical chip addresses are separate from the *logical*
node-ID ranges defined in `city_config.h` (bridge 0x10–0x1F, traffic 0x20–0x2F, parking 0x30–0x3F, railway 0x40–0x4F),
which the firmware uses to identify nodes — do not confuse the two layers.

> **Verify on the bench.** Run an I²C bus scan during bring-up (§9) and confirm all seven addresses above appear exactly
> once. If two chips answer the same address, re-strap one via its address pins / solder jumpers before connecting loads.

---

## 8. Maintenance and Swappability

The design targets a **breadboard-free, maintainable** city (R8, R9):

- **Connectorised harness.** Every tile connects through a single labelled connector (Table 3), so any tile can be
  unplugged and swapped without rewiring — supporting the tile-map's "keep tiles swappable" standard.
- **Consistent cable routing.** Cable channels follow the same path on every tile, so faults are traced by tile, not by
  chasing loose wires.
- **Labelling.** Every cable, connector and rail is labelled, giving the maintenance team a direct map from a fault back
  to a net in Figure 2.
- **Single source of truth.** The master pin map (§4.1) and I²C address map (§7.1) live in `city_config.h`, so firmware
  and wiring never drift apart.

This maintenance footprint is summarised for stakeholders in the Deployment Advisory (Reus, 2026e, *in preparation*).

---

## 9. Design Validation

Before implementation, the complete integration blueprint was reviewed with the Smart Heaven embedded team (Rocco Reus, Bram and Hugo). The review focused on:

* GPIO allocation and collision avoidance
* Power distribution and rail separation
* I²C bus architecture and address allocation
* Physical tile integration
* Maintainability and scalability

The review confirmed that the proposed architecture satisfies the city-wide requirements for integration, scalability and maintainability. No blocking design issues were identified. Any implementation risks identified during the review are mitigated through the verification plan described in Section 10.

---

## 10. Verification Plan

The blueprint is validated incrementally during the Realise stage. Each step gates the next, so a fault is caught at the
smallest possible scope before loads are connected.

### 10.1 Table 5: Hardware Bring-Up Checklist

| Step | Check                                        | Pass criterion                                             | Ref    |
|------|----------------------------------------------|------------------------------------------------------------|--------|
| V1   | Power rails, no load                         | 3.3 V and 5 V rails within tolerance at the board          | §5     |
| V2   | Common ground continuity                     | Single star-ground; no ground loops                        | §5     |
| V3   | I²C bus scan                                 | All 7 addresses (3× MCP, 3× PCA, OLED) appear once         | §7     |
| V4   | Shift-register validation                    | 595 outputs follow shifted pattern                         | §4     |
| V5   | Echo-line protection audit                   | 1 kΩ series resistor present on all 7 echoes               | §4.2   |
| V6   | Shared-trigger ping test                     | All 7 sonars respond to GPIO4 trigger; echoes gate cleanly | §4.2   |
| V7   | Servo motion under real load (one at a time) | No brownout; rail stays in spec                            | §5, R6 |
| V8   | Full-city integration run                    | All subsystems operate; no bus/GPIO conflicts              | §4, §7 |

---

## 11. References

* Espressif Systems. (2023). *ESP32-S3-DevKitC-1 v1.1 user guide*. Retrieved May 28, 2026, from
  https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html
* NXP Semiconductors. (2021). *UM10204 I2C-bus specification and user manual*. Retrieved May 28, 2026, from
  https://www.nxp.com/docs/en/user-guide/UM10204.pdf
* Reus, R. (2026b). [Power usage analysis and constraints](./bridge/power_analysis.md). Retrieved May 28, 2026.
* Reus, R. (2026c). [Analysis: Multi-Subsystem Pin & Power Resource Audit](./subsystem-pin-power-audit.md). Retrieved
  May 28, 2026.
* Reus, R. (2026d). [Design: City Hub Bus & Integration Architecture](./city-hub/city-hub-design.md). Retrieved
  May 28, 2026.
* Reus, R. (2026e). *Deployment Advisory Document for the City Mayor* (in preparation).
