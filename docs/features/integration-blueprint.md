# Design: Smart City Physical & Electrical Integration Blueprint

**Author:** Rocco Reus – Embedded & Robotics Engineer  
**Date:** May 28, 2026  
**Version:** 1.0 <br>
**Classification:** Internal <br>
**Company:** Smart Heaven B.V.

---

## Table of Contents

<!-- TOC -->

* [1. Introduction](#1-introduction)
    * [1.1 Target Audience](#11-target-audience)
* [2. Design Requirements and Constraints](#2-design-requirements-and-constraints)
    * [2.1 Requirement Traceability](#21-requirement-traceability)
    * [2.2 Derived Design Requirements](#22-derived-design-requirements)
* [3. System Integration Topology](#3-system-integration-topology)
    * [3.1 Figure 1 – System Integration Topology](#31-figure-1--system-integration-topology)
* [4. Electrical Wiring Schematic](#4-electrical-wiring-schematic)
    * [4.1 Figure 2 – Electrical Wiring Schematic](#41-figure-2--electrical-wiring-schematic)
    * [4.2 Master Pin Map](#42-master-pin-map)
    * [4.3 5 V Echo Protection and the Shared Trigger](#43-5-v-echo-protection-and-the-shared-trigger)
* [5. Power Distribution and Safety](#5-power-distribution-and-safety)
    * [5.1 Figure 3 – Power & Communication Distribution](#51-figure-3--power--communication-distribution)
    * [5.2 Table 2: Rail Current Budget](#52-table-2-rail-current-budget)
* [6. City Infrastructure and Communication Layout](#6-city-infrastructure-and-communication-layout)
    * [6.1 Figure 4 – Infrastructure Layout](#61-figure-4--infrastructure-layout)
    * [6.2 Table 3: Per-Tile Connector and Harness Plan](#62-table-3-per-tile-connector-and-harness-plan)
* [7. Bus Integrity and Collision Avoidance](#7-bus-integrity-and-collision-avoidance)
    * [7.1 Table 4: I²C Address Map](#71-table-4-ic-address-map)
* [8. Maintenance and Swappability](#8-maintenance-and-swappability)
* [9. Design Validation](#9-design-validation)
* [10. Verification Plan](#10-verification-plan)
    * [10.1 Table 5: Hardware Bring-Up Checklist](#101-table-5-hardware-bring-up-checklist)
* [11. References](#11-references)

<!-- TOC -->

---

## 1. Introduction

The Smart Heaven city simulation has reached its final integration sprint. Until now, each infrastructure subsystem —
the parking lot, the railway crossing, the traffic-light crossing, and the modular bridge — was built and tested in
isolation on its own breadboard. This document is the **Integration Blueprint**: the single physical and electrical
design that consolidates those isolated prototypes into one unified, breadboard-free city, wiring every module into the
central ESP32-S3 master bus and the shared power rails.

The blueprint operationalises the [Multi-Subsystem Pin & Power Resource Audit](./subsystem-pin-power-audit.md) (Reus,
2026c): the audit established *what* fits (a collision-free 25-pin map with one shared sonar trigger, on a 500
mA-limited
5 V rail), and this design specifies *how* it is physically realised — the topology, the wiring schematic, the power
distribution, and the physical mounting and cable routing. It also extends the modular bus architecture defined in the
earlier City Hub design (Reus, 2026d), now applied to the real, fully-populated city.

### 1.1 Target Audience

This document is written primarily for the Smart Heaven embedded project group (Rocco, Bram and Hugo), who will execute
the physical wiring and assembly. Project evaluators and instructors act as secondary reviewers of the design.

---

## 2. Design Requirements and Constraints

The Smart Heaven city is subject to requirements originating from the project assignment, sprint objectives, and
city-wide integration decisions. These high-level requirements are translated into concrete engineering requirements
that guide the physical and electrical integration design.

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

The requirement traceability analysis demonstrates how the original project and sprint objectives are translated into
concrete engineering constraints. These derived requirements form the acceptance criteria for the remainder of the
integration blueprint and are used to evaluate the topology, wiring, power distribution and verification strategy
presented in the following sections.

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
a 3.3 V logic rail and a 5 V actuator rail. The ESP32-S3 master drives three directly-wired subsystems (traffic,
railway, parking) and acts as I²C master to **three Bridge nodes** (tiles E/F/G, each an MCP23017 + PCA9685) and the
parking OLED, all on the same two-wire bus. A single shared sonar trigger line fans out to all seven HC-SR04 sensors.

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
  <img src="../assets/images/rocco/integration_figure2_schematic_v2.png" width="700"/>
</p>

**Figure 2:** Full electrical schematic of the integrated city, drawn from the master pin map (§4.1). Each HC-SR04 echo
returns through a 1 kΩ series resistor into the MCU; the shared trigger drives all sensors from GPIO4; the 595 shift
registers fan out the LEDs; the servos take PWM on GPIO1/2; all grounds tie to a single star point.

### 4.2 Master Pin Map

Authoritative pin assignment for the merged firmware, carried over from audit §8.3. Reserved/untouched: GPIO 26–37
(flash + octal PSRAM), 43/44 (UART0 debug), 19/20 (native USB — **preserved**), 46/3/0 (strapping). Exactly one
strapping pin (GPIO45) is used; it disappears if the parking 595 is daisy-chained (§4.2).

| GPIO | Assignment                    | GPIO | Assignment                    |
|------|-------------------------------|------|-------------------------------|
| 1    | Railway servo 1               | 16   | Traffic crossing green        |
| 2    | Railway servo 2               | 17   | Traffic crossing orange       |
| 4    | **Shared sonar TRIG (all 7)** | 18   | Traffic crossing red          |
| 5    | Traffic crossing 595 data     | 21   | Railway sonar echo 2          |
| 6    | Traffic crossing 595 latch    | 38   | Railway signal 1 LED A        |
| 7    | Traffic crossing 595 clock    | 39   | Railway signal 1 LED B        |
| 8    | I²C SDA (shared)              | 40   | Railway signal 2 LED A        |
| 9    | I²C SCL (shared)              | 41   | Railway signal 2 LED B        |
| 10   | Parking 595 data              | 42   | Parking 595 latch             |
| 11   | Traffic crossing echo T2      | 47   | Parking sonar echo 1          |
| 12   | Traffic crossing echo T3      | 48   | Parking sonar echo 2          |
| 13   | Traffic crossing echo T1      | 45 † | Parking 595 clock (strapping) |
| 14   | Railway sonar echo 1          | 15   | Traffic crossing buzzer       |

> ⚠️ **Design Note on GPIO45.** The parking lot's shift-register clock is mapped to GPIO45, which is an ESP32-S3
> bootstrapping pin controlling internal flash voltage. While functional in simulation, to ensure absolute electrical
> stability during a real unified master boot, the recommended production path is to execute the optional 595 chain
> optimization (§4.3) — daisy-chaining Tile D's shift register directly off Tile A's shift register — to free this pin
> completely.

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

Figure 3 details how the single power input is conditioned into the two rails and how grounding is handled. The
governing fact (audit §10) is that the railway's two SG90 servos can pull ~1200 mA combined inrush against a 500 mA
rail — so rail separation and sequential actuation are not optional.

### 5.1 Figure 3 – Power & Communication Distribution

<p align="center">
  <img src="../assets/images/rocco/integration_figure3_power_v2.png" width="600"/>
</p>

Figure 3 illustrates the city-wide power and communication architecture. The ESP32-S3 Control Hub distributes the 5 V
actuator rail, 3.3 V logic rail, I²C bus and shared trigger network across all city tiles. The diagram demonstrates how
the independently developed subsystems are integrated into a single scalable platform.

### 5.2 Table 2: Rail Current Budget

| Rail         | Major loads                                     | Peak estimate                     | Limit / note                           |
|--------------|-------------------------------------------------|-----------------------------------|----------------------------------------|
| 5 V actuator | 2× SG90 servo (railway), 7× HC-SR04             | ~1200 mA (servo inrush dominates) | **500 mA rail** → sequence servos (R6) |
| 3.3 V logic  | ESP32-S3 (Wi-Fi), 595s + all LEDs, buzzer, OLED | ~315 mA + ~240–350 mA MCU         | Keep within regulator rating           |
| Ground       | Single star-ground common to all of the above   | —                                 | Mandatory shared reference (R5)        |

Power source and the per-tile reality. The primary source is USB-C 5 V. In deployment each tile carries its own power
and its own components, so the shared 500 mA rail above is the unified-model worst case — it bounds the design as if
every load sat on one supply, which is what keeps the firmware valid (cf. the pin-map model, audit §2). If a combined
bench bring-up does exceed the USB-C budget — most likely the railway's ~1200 mA servo inrush (R6) — the 9 V battery → 5
V buck → 3.3 V regulator path shown in the schematic is the fallback supply. Either way, the dual-rail split and single
star-ground (R5) are unchanged.

---

## 6. City Infrastructure and Communication Layout

Figure 4 presents the physical infrastructure layout of the Smart Heaven city. The figure identifies the location of all
major infrastructure components, including traffic-light systems, movement sensors, parking facilities, bridge
districts, the bus stop and the central ESP32-S3 Control Hub. The layout serves as the reference model for assembly,
deployment and maintenance activities.

### 6.1 Figure 4 – Infrastructure Layout

<p align="center">
  <img src="../assets/images/rocco/integration_figure4_layout_v2.png" width="700"/>
</p>

Figure 4 provides a physical overview of the Smart Heaven city. The figure identifies the placement of traffic lights,
movement sensors, barriers, bridge modules, parking facilities and the central ESP32-S3 Control Hub. This layout serves
as the reference model during assembly and deployment.

### 6.2 Table 3: Per-Tile Connector and Harness Plan

| Tile | Subsystem           | Signals to central board                          | Power rail(s)       | Connector       |
|:-----|:--------------------|:--------------------------------------------------|:--------------------|:----------------|
| A    | Traffic crossing    | TRIG (shared), 3× echo, 595 + R/Y/G, buzzer       | 5 V + 3.3 V + GND   | J-TRAF          |
| D    | Parking lot #1      | TRIG (shared), 2× echo, 595 + 2× RGB, I²C OLED    | 5 V + 3.3 V + GND   | J-PARK-1        |
| C    | Control Hub         | ESP32-S3 master + power entry (the hub itself)    | source + both rails | Power + MCU hub |
| E    | Bridge District #1  | I²C (SDA/SCL) only — MCP23017 0x20 + PCA9685 0x40 | 5 V + 3.3 V + GND   | J-BRDG-1        |
| F    | Bridge District #2  | I²C (SDA/SCL) only — MCP23017 0x21 + PCA9685 0x41 | 5 V + 3.3 V + GND   | J-BRDG-2        |
| H    | Bus stop district   | Shared trigger routing, sensor local connections  | 5 V + 3.3 V + GND   | J-BUS           |
| K    | Traffic District #2 | Secondary expansion lines, shared trigger network | 5 V + 3.3 V + GND   | J-TRAF-2        |
| G    | Bridge District #3  | I²C (SDA/SCL) only — MCP23017 0x22 + PCA9685 0x42 | 5 V + 3.3 V + GND   | J-BRDG-3        |
| L    | Parking lot #2      | Secondary auxiliary parking bay connections       | 5 V + 3.3 V + GND   | J-PARK-2        |

Tile IDs and connectors are taken from the physical layout shown in Figure 4. The city consists of multiple
infrastructure tiles connected through the central Control Hub (Tile C), which acts as the single integration point for
power distribution and communication. The three Bridge nodes (Tiles E, F and G) require no direct GPIO connections
because they operate exclusively through the shared I²C bus, reducing pressure on the ESP32-S3 pin budget.

---

## 7. Bus Integrity and Collision Avoidance

Two collision classes must be designed out (R1, R7): **GPIO-number collisions** on the direct pins (resolved by the
single master pin map in §4.1) and **address collisions** on the shared I²C bus. The bus is a 2-wire multidrop bus
(SDA=GPIO8, SCL=GPIO9) with one master (ESP32-S3) and several addressed slaves. Each physical device must hold a unique
7-bit address, the bus needs correct pull-ups, and total bus capacitance must stay within the I²C specification.

### 7.1 Table 4: I²C Address Map

| Physical device (chip)      | Address | Role                        | Set by                        |
|-----------------------------|---------|-----------------------------|-------------------------------|
| Bridge #1 (Tile E) MCP23017 | 0x20    | GPIO expander               | address pins / jumpers (base) |
| Bridge #1 (Tile E) PCA9685  | 0x40    | PWM driver                  | address pins / jumpers (base) |
| Bridge #2 (Tile F) MCP23017 | 0x21    | GPIO expander               | address pins / jumpers        |
| Bridge #2 (Tile F) PCA9685  | 0x41    | PWM driver                  | address pins / jumpers        |
| Bridge #3 (Tile G) MCP23017 | 0x22    | GPIO expander               | address pins / jumpers        |
| Bridge #3 (Tile G) PCA9685  | 0x42    | PWM driver                  | address pins / jumpers        |
| Parking OLED (Tile D)       | 0x3C    | Display (SSD1306, 0x3D alt) | fixed / solder bridge         |

Three bridge nodes share the bus, so each MCP23017 and each PCA9685 must hold a **distinct** address. The MCP23017's
three address pins give 0x20–0x27 and the PCA9685's six give 0x40–0x7F, so the scheme above (MCP 0x20/0x21/0x22, PCA
0x40/0x41/0x42) is collision-free with plenty of room. These physical chip addresses are separate from the *logical*
node-ID ranges defined in `city_config.h` (bridge 0x10–0x1F, traffic 0x20–0x2F, parking 0x30–0x3F, railway 0x40–0x4F),
which the firmware uses to identify nodes — do not confuse the two layers.

The address allocation strategy eliminates the possibility of I²C address collisions while preserving sufficient address
space for future expansion. Combined with the collision-free GPIO allocation described in Section 4, this ensures
reliable communication throughout the integrated city.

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

Together, these measures ensure that the city remains maintainable throughout its lifecycle. By standardising
connectors, cable routing and configuration management, faults can be isolated quickly and infrastructure modules can be
replaced without affecting the remainder of the city.

---

## 9. Design Validation

Before implementation, the complete integration blueprint was reviewed with the Smart Heaven embedded team (Rocco Reus,
Bram and Hugo). The review focused on:

* GPIO allocation and collision avoidance
* Power distribution and rail separation
* I²C bus architecture and address allocation
* Physical tile integration
* Maintainability and scalability

The review confirmed that the proposed architecture satisfies the city-wide requirements for integration, scalability
and maintainability. No blocking design issues were identified. Any implementation risks identified during the review
are mitigated through the verification plan described in Section 10.

The design review provided confidence that the proposed architecture satisfies the project requirements before
implementation begins. The verification activities described in the next section convert this qualitative review into
measurable evidence during the Realise phase.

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

Successful completion of the verification plan provides objective evidence that the integration blueprint has been
implemented correctly. The checklist also serves as the acceptance procedure during final city assembly.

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
