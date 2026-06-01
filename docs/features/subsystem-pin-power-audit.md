# Analysis: Multi-Subsystem Pin & Power Resource Audit (Shared ESP32-S3)

**Author:** Rocco Reus – Embedded & Robotics Engineer  
**Date:** May 28, 2026  
**Version:** 1.7 <br>
**Classification:** Internal <br>
**Company**: Smart Heaven B.V.

---

## Table of Contents

<!-- TOC -->
* [Analysis: Multi-Subsystem Pin & Power Resource Audit (Shared ESP32-S3)](#analysis-multi-subsystem-pin--power-resource-audit-shared-esp32-s3)
  * [Table of Contents](#table-of-contents)
  * [1. Introduction](#1-introduction)
    * [1.1 Target Audience](#11-target-audience)
  * [2. Problem Statement](#2-problem-statement)
  * [3. Research Questions](#3-research-questions)
  * [4. Methodology](#4-methodology)
  * [5. Subsystem Inventory](#5-subsystem-inventory)
    * [5.1 Table 1: Subsystem GPIO and Power Catalog](#51-table-1-subsystem-gpio-and-power-catalog)
    * [5.2 Findings](#52-findings)
  * [6. ESP32-S3 GPIO Budget and Reserved Pins](#6-esp32-s3-gpio-budget-and-reserved-pins)
    * [6.1 Table 2: Reserved / Special-Function Pins on the DevKitC-1 (WROOM-1, octal PSRAM)](#61-table-2-reserved--special-function-pins-on-the-devkitc-1-wroom-1-octal-psram)
    * [6.2 Findings](#62-findings)
  * [7. Pin Mapping: Traffic-Light Crossing (Detailed)](#7-pin-mapping-traffic-light-crossing-detailed)
    * [7.1 Table 3: Declared Pin Map vs ESP32-S3 Viability](#71-table-3-declared-pin-map-vs-esp32-s3-viability)
    * [7.2 Electrical Specification Issues](#72-electrical-specification-issues)
    * [7.3 How It Should Be Connected](#73-how-it-should-be-connected)
    * [7.4 Findings](#74-findings)
  * [8. Pin Mapping: Railway Crossing and Parking Lot](#8-pin-mapping-railway-crossing-and-parking-lot)
    * [8.1 Railway Crossing (Gavin; under repair by embedded team) — 8 GPIO + shared trigger](#81-railway-crossing-gavin-under-repair-by-embedded-team--8-gpio--shared-trigger)
      * [8.1.1 Root-Cause Hypotheses for the Failure](#811-root-cause-hypotheses-for-the-failure)
    * [8.2 Parking Lot (Bram) — 6 GPIO + shared I2C](#82-parking-lot-bram--6-gpio--shared-i2c)
    * [8.3 Master Pin Map (Shared ESP32-S3 DevKitC-1)](#83-master-pin-map-shared-esp32-s3-devkitc-1)
    * [8.4 Findings](#84-findings)
  * [9. Resource Conflict Analysis](#9-resource-conflict-analysis)
    * [9.1 Table 4: Aggregate GPIO Demand on the Shared ESP32-S3](#91-table-4-aggregate-gpio-demand-on-the-shared-esp32-s3)
    * [9.2 Findings](#92-findings)
  * [10. Current Consumption and Power Bottlenecks](#10-current-consumption-and-power-bottlenecks)
    * [10.1 Table 5: Estimated Peak Current per Subsystem](#101-table-5-estimated-peak-current-per-subsystem)
    * [10.2 Findings](#102-findings)
  * [11. Fitting the Pin Map: Consolidating Shared Sonar Triggers](#11-fitting-the-pin-map-consolidating-shared-sonar-triggers)
    * [11.1 Findings](#111-findings)
  * [12. Synthesis](#12-synthesis)
    * [12.1 Next Steps](#121-next-steps)
  * [13. References](#13-references)
<!-- TOC -->

---

## 1. Introduction

The Smart Heaven city simulation integrates several independent infrastructure subsystems — a parking lot, a railway
crossing, a traffic-light pedestrian crossing, and a modular bridge. Each was built by a different student on its own
ESP32-S3, and in deployment each keeps its own board. The subsystems' codebases are now being **merged into a single
unified firmware** that is flashed to every board and activates whichever peripherals are physically connected.

For that one firmware to be valid, it must carry a **single global pin map** that is collision-free, electrically sound,
and **physically realizable on one ESP32-S3** — the code has to behave correctly as if every device could be wired to a
single controller, even though that is not how it ships. The finite number of general-purpose I/O (GPIO) pins and the
limited current capacity of the power rails therefore become hard design constraints on that merged map rather than
abstract concerns.

This analysis audits the electrical specifications, I/O pin requirements, and current consumption of every remaining
subsystem in order to identify resource conflicts and potential power bottlenecks **before** they manifest as
field failures. It also serves as the root-cause inspection record for **Gavin's railway crossing**, a non-functioning subsystem the
embedded team (Rocco, Bram, Hugo) must repair, motivating a physical inspection of its electrical and logic flows.

This work builds on the earlier I2C bridge-node architecture analysis and the system power analysis (Reus, 2026a; Reus,
2026b), reusing their addressable-node and dual-rail power strategy as candidate mitigations.

### 1.1 Target Audience

This document is written for the **Smart Heaven embedded project group** — the students integrating the city subsystems
(Rocco, Bram, Hugo) — who have to turn three independently built subsystems into one working platform. Concretely, the
group needs this audit in order to:

- **Agree a single shared pin map** — which GPIO each subsystem's signals occupy — so the merged firmware has one
  unambiguous, conflict-free assignment across every board (§8.3).
- **Merge the three codebases into one unified firmware** that is flashed to each ESP32-S3 and activates whichever
  peripherals are connected; this is only safe if that pin map is collision-free and physically fits one board
  (§9, §11).
- **Repair the railway crossing**, using the ranked root-cause hypotheses and corrected wiring as the inspection
  checklist (§8.1.1).

It assumes embedded-systems familiarity (GPIO functions, strapping pins, I2C, level-shifting) and serves as an internal
engineering reference rather than a general-audience report. The subsystem owners whose pin maps are audited here —
Hugo's traffic-light crossing, Bram's parking lot, and Gavin's railway build — are secondary readers.

---

## 2. Problem Statement

Because the merged firmware must assume **every device could be wired to one ESP32-S3** (§1), all subsystems' I/O has to
be assigned in a single global pin map — even though each subsystem keeps its own board in deployment. The ESP32-S3
exposes a generous but finite GPIO set, a meaningful fraction of which is reserved for SPI flash, PSRAM, native USB, the
debug UART, and boot-strapping (Espressif Systems, 2026). When the directly-wired pin demands of all subsystems are
summed into that single map, the total can approach or exceed the number of pins actually free to use.

Two distinct failure modes arise:

1. **Logic/resource conflicts** — two subsystems claiming the same GPIO number, or the total pin demand exceeding the
   usable budget, leaving no headroom for the I2C bus, debug UART, or native USB.
2. **Electrical/power conflicts** — peripherals whose logic levels or current draw exceed what the ESP32-S3 GPIO and the
   shared power rails can safely supply, including the 5 V echo output of HC-SR04 sensors driven into 3.3 V pins, and
   the cumulative LED/buzzer/motor current on a 500 mA-limited rail.

Both must be quantified to determine whether the unified pin map fits a single ESP32-S3 as directly wired, or whether
some I/O must be consolidated (for example onto a shared sensor-trigger line) to make it fit without abandoning direct
GPIO wiring.

---

## 3. Research Questions

**Main Research Question**  
Can a single unified pin map covering all subsystems fit one ESP32-S3 without GPIO or power conflicts, and if not, what
must be consolidated to make it fit while keeping every subsystem on direct GPIO?

**Sub-questions**

1. How many usable GPIO pins does the ESP32-S3 actually expose after reserved functions are excluded?
2. Is the declared traffic-light-crossing pin map electrically and logically valid on the ESP32-S3?
3. Does the aggregate GPIO demand of all subsystems fit within the usable budget?
4. What is the peak current demand per subsystem, and where are the power bottlenecks?
5. Can the unified pin map be made to fit on direct GPIO alone — for instance by consolidating the subsystems' sonar
   trigger lines onto a single shared line — without offloading any subsystem to the I2C bus?

Each sub-question is answered in a dedicated section, flagged by an italic lead-in at the start of that section:
SQ1 → §6, SQ2 → §7, SQ3 → §9, SQ4 → §10, SQ5 → §11.

---

## 4. Methodology

This audit is a desk-and-bench analysis: it combines documentation review, datasheet verification, physical inspection,
and arithmetic resource modelling, in that order, so every numeric claim traces back to either a datasheet or a measured
board. The method has six steps:

1. **Source and document review.** Collect the ground truth for each subsystem: Bram's parking BOM
   (`docs/features/Parking/parking.md`), Hugo's declared traffic-light pin map (firmware source), Gavin's railway
   reference build (`docs/Gavin/railway-barrier/`) and its legacy sketch, and the prior bridge analyses (Reus, 2026a;
   2026b).
2. **Datasheet verification.** Confirm pin functions and electrical limits against primary sources — the ESP32-S3
   datasheet and the DevKitC-1 hardware reference for reserved/strapping/flash/PSRAM pins (Espressif Systems, 2023;
   2026), and the HC-SR04, 74HC595, SG90 and PCF8574 datasheets for logic levels and current limits.
3. **Physical inspection.** Verify the board identity by matching the physical pin headers to the Espressif reference,
   and inspect the broken railway crossing first-hand to map its electrical and logic flows.
4. **Per-pin assignment and collision check.** Assemble a single global pin map and check each signal against the
   reserved, strapping, native-USB and flash/PSRAM pins, and against every other subsystem's claims, to surface any
   GPIO-number collision.
5. **Power summation.** Estimate the peak current of each element, sum it per rail (3.3 V logic vs 5 V peripheral), and
   compare against the 500 mA rail limit to locate bottlenecks.
6. **Root-cause ranking.** For the railway crossing, rank the plausible failure causes by probability so the physical
   repair has a prioritised inspection checklist.

**Scope and key assumption.** The analysis uses the *unified-firmware* validity model: pins are assigned **as if** all
subsystems could share one ESP32-S3, even though each ships on its own board. This is what makes one merged firmware
valid across every board; it is an analytical constraint, not a deployment topology.

---

## 5. Subsystem Inventory

The audit covers four subsystems. Three are directly wired to the shared ESP32-S3; the bridge is delivered as
**addressable I2C nodes** (three of them — tiles E/F/G) and therefore consumes bus lines plus power rather than a large
block of dedicated GPIO (Reus, 2026a).

### 5.1 Table 1: Subsystem GPIO and Power Catalog

| Subsystem              | Built by | Direct GPIO | Bus/Interface  | Primary loads                                            |
|------------------------|----------|-------------|----------------|----------------------------------------------------------|
| Parking lot            | Bram     | 6           | + I2C (shared) | 2× HC-SR04, 2× RGB LED via 74HC595, I2C LCD/OLED         |
| Railway crossing       | Gavin¹   | 9           | Direct GPIO²   | 2× SG90 servo, 2× HC-SR04, 2× signal head (4 LEDs)       |
| Traffic-light crossing | Hugo     | 11          | Direct GPIO    | 3× HC-SR04, 74HC595 + LEDs, buzzer, RYG signal           |
| Bridge ×3 nodes        | Rocco    | 0 (nodes)   | I2C (2 lines)³ | 3× (MCP23017 + PCA9685); servos/stepper/sensors via node |

¹ The railway crossing is the **broken subsystem under repair**: built by Gavin, now being debugged and fixed by the
embedded team (Rocco, Bram, Hugo). It is the primary root-cause target of this audit (see §8.1). Reference build:
`docs/Gavin/railway-barrier/`.  
² The railway crossing **stays on direct ESP32-S3 GPIO** — it is *not* offloaded to the I2C bus. The unified map is made
to fit by consolidating sonar triggers instead (§11). The per-subsystem counts above assume one shared trigger *within*
each subsystem; consolidating the triggers *across* subsystems reduces the union further (§9).  
³ The city carries **three** bridge nodes (tiles E/F/G in the integration blueprint), each an MCP23017 + PCA9685. They
all share the same two I2C lines, so they consume **no additional GPIO** beyond the bus — the budget below is unchanged.
Their chip addresses must be unique (MCP 0x20/0x21/0x22, PCA 0x40/0x41/0x42); see the integration blueprint §7.

> **Component sources & discrepancies.** The railway-crossing parts (2 servos, 2 sonars, 2 signal heads = 4 LEDs) are
> the ones Gavin built that subsystem around. Parking parts are reconciled from Bram's documented BOM
> (`docs/features/Parking/parking.md`) and his stated build intent. Three discrepancies are flagged for resolution:
> 1. The BOM lists a 0.96" **I2C OLED** (JMD0.96D-1), not a parallel LCD — I assume I2C here (no extra GPIO beyond the bus).
> 2. The BOM lists **KY-011 RG** (2-colour) LED modules; this audit follows Bram's **RGB** intent driven via the
>    74HC595 shift register.
> 3. The BOM provisions parking with its **own ESP32-C3 (bays) + ESP32-S3 (sign)**. That matches the real deployment —
>    every subsystem runs on its own board — but the unified firmware must still place parking's pins in the single
>    global map *as if* it could share one ESP32-S3, so its 6 GPIO are counted in the budget below (§9).

### 5.2 Findings

Three subsystems totalling **26 directly-wired GPIO** plus a shared 2-wire I2C bus must coexist in the unified pin map.
All three now have concrete component lists, enabling a full per-pin assignment and collision check (§8–§9) for the
single global map the merged firmware requires.

---

## 6. ESP32-S3 GPIO Budget and Reserved Pins

*Answers sub-question 1: how many usable GPIO pins does the ESP32-S3 actually expose after reserved functions are
excluded?*

**Confirmed board: ESP32-S3-DevKitC-1** carrying an **ESP32-S3-WROOM-1** module with **octal PSRAM** (the DevKitC-1
ships as the N8R8 or N32R16V variant — both octal-PSRAM). This was verified against the board's physical pin headers,
which match the official Espressif hardware reference (Espressif Systems, 2023). The ESP32-S3 die provides 45 physical
GPIOs (GPIO0–GPIO21 and GPIO26–GPIO48; GPIO22–25 do not exist on this part), but the DevKitC-1 breaks out only **36 of
them** to its two pin headers — the in-package SPI-flash lines (GPIO26–32) and GPIO33–34 are not bonded to the headers
at all. Unlike the classic ESP32, **every** ESP32-S3 GPIO supports both input and output — there are no input-only pins
(Espressif Systems, 2026).

The critical consequence of the **octal-PSRAM** module is that, among the pins that *are* broken out, **GPIO35, GPIO36
and GPIO37 are reserved for internal flash/PSRAM communication and must not be used externally** (Espressif Systems,
2023). This is a board-level resource conflict that exists before any peripheral is wired.

> **Provenance / verify:** The board identity is **confirmed by inspection** — the physical board's pin headers match
> the Espressif ESP32-S3-DevKitC-1 v1.1 hardware reference (Espressif Systems, 2023). One discrepancy remains to
> reconcile: the firmware's PlatformIO env is `esp32-s3-devkitm-1` (a **MINI-1** board, whose pad layout differs from the
> WROOM-1 actually fitted), so the build config should be aligned to the DevKitC-1. The exact flash/PSRAM suffix
> (N8R8 vs N32R16V) should still be read off the module shield, but it does not change the pin budget — both are
> octal-PSRAM, so GPIO35–37 are reserved either way.

### 6.1 Table 2: Reserved / Special-Function Pins on the DevKitC-1 (WROOM-1, octal PSRAM)

| Function                         | Pins                         | Usable for peripherals?                         |
|----------------------------------|------------------------------|-------------------------------------------------|
| SPI flash + unbonded pins        | GPIO26–GPIO34                | No (not broken out to the DevKitC-1 headers)    |
| **Octal flash/PSRAM (reserved)** | **GPIO35–GPIO37**            | **No — broken out but reserved; do not use**    |
| Native USB (USB-Serial-JTAG)     | GPIO19 (D-), GPIO20 (D+)     | Only if native USB is unused                    |
| Default UART0 (debug log)        | GPIO43 (TX), GPIO44 (RX)     | Only if serial logging is sacrificed            |
| Strapping (boot)                 | GPIO0, GPIO3, GPIO45, GPIO46 | With care; avoid for outputs that float at boot |

Excluding flash and octal-PSRAM pins, the cleanly-usable set is:
**GPIO 1, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 21, 38, 39, 40, 41, 42, 47, 48 = 25 pins.**
Native-USB (19, 20) and strapping (0, 3, 45, 46) pins can be reclaimed under tradeoffs, raising the absolute ceiling to
roughly **31 pins** — at the cost of native USB and a more fragile boot configuration.

> **Onboard RGB LED.** On the DevKitC-1 the onboard addressable RGB LED is wired to **GPIO38** (board v1.1; **GPIO48** on
> v1.0). These pins stay usable, but anything assigned to them shares the line with the onboard LED — the master map
> (§8.3) places signals on both, so on the deployed board rev one assignment should either tolerate the shared LED or be
> moved (Espressif Systems, 2023).

### 6.2 Findings

Despite the 45-GPIO die, the DevKitC-1 breaks out 36 pins and the **octal-PSRAM module reserves GPIO35–37** (with
GPIO26–34 not bonded to the headers), leaving only **~25 cleanly-usable GPIO** (~31 if USB and strapping pins are
sacrificed). This is the real budget against which the 26-pin direct demand plus the
2-wire I2C bus must be measured — and the margin is effectively zero.

---

## 7. Pin Mapping: Traffic-Light Crossing (Detailed)

*Answers sub-question 2: is the declared traffic-light-crossing pin map electrically and logically valid on the
ESP32-S3?*

This is **Hugo's** subsystem and the only one with a complete declared pin map. It is included because it shares the
ESP32-S3 with the others and was submitted for ESP32-S3 viability validation; its electrical issues (§7.2) are also a
template for what to check on the railway crossing. The source declarations are:

```cpp
const int triggerPin = 10;
const int echoPinT1  = 13;
const int echoPinT2  = 11;
const int echoPinT3  = 12;

// SN74HC595N setup
const int dataPin  = 5;   // DS     (74HC595 pin 14)
const int latchPin = 6;   // ST_CP  (74HC595 pin 12)
const int clockPin = 7;   // SH_CP  (74HC595 pin 11)

// buzzer
const int tonePin = 15;

// traffic light
const int redTraffic    = 18;
const int orangeTraffic = 17;
const int greenTraffic  = 16;
```

### 7.1 Table 3: Declared Pin Map vs ESP32-S3 Viability

| Signal           | GPIO | Direction | ESP32-S3 status              | Notes                                              |
|------------------|------|-----------|------------------------------|----------------------------------------------------|
| triggerPin       | 10   | Output    | ✅ Valid                      | ADC1 channel; fine as digital output               |
| echoPinT1        | 13   | Input     | ⚠️ Valid pin, **5 V hazard** | HC-SR04 echo is 5 V — needs level shift            |
| echoPinT2        | 11   | Input     | ⚠️ Valid pin, **5 V hazard** | Same as above                                      |
| echoPinT3        | 12   | Input     | ⚠️ Valid pin, **5 V hazard** | Same as above                                      |
| dataPin (DS)     | 5    | Output    | ✅ Valid                      | —                                                  |
| latchPin (ST_CP) | 6    | Output    | ✅ Valid                      | —                                                  |
| clockPin (SH_CP) | 7    | Output    | ✅ Valid                      | —                                                  |
| tonePin (buzzer) | 15   | Output    | ✅ Valid                      | Strapping pin on classic ESP32; **free on S3**     |
| redTraffic       | 18   | Output    | ✅ Valid                      | —                                                  |
| orangeTraffic    | 17   | Output    | ✅ Valid                      | Used for PSRAM on classic ESP32-WROVER; free on S3 |
| greenTraffic     | 16   | Output    | ✅ Valid                      | Used for PSRAM on classic ESP32-WROVER; free on S3 |

All 11 pins are individually valid GPIOs on the ESP32-S3: none collide with flash (26–37), native USB (19/20), UART0
(43/44), or strapping (0/3/45/46) pins, and none are input-only. **At the pin-assignment level the layout works.**

### 7.2 Electrical Specification Issues

1. **HC-SR04 echo is 5 V; the ESP32-S3 is not 5 V-tolerant.** The three echo lines (GPIO 13, 11, 12) carry a 5 V logic
   high into 3.3 V-max pins, which *unprotected* can latch up or progressively damage the input. **On these builds each
   echo line already carries a 1 kΩ series resistor**, which limits the current into the ESP32-S3's internal clamp
   diodes to ~1–2 mA — an accepted, sufficient protection (SparkFun Electronics, n.d.). A 1 kΩ + 2 kΩ divider (⇒ ~3.3 V)
   is the cleaner alternative since it removes the standing clamp current entirely, but the series resistor is adequate.
   The action item is therefore to **verify the resistor is present and correctly valued on every echo line**, not to
   add protection from scratch.
2. **HC-SR04 supply.** The sensor needs a stable 5 V VCC to ping reliably; a 3.3 V trigger usually meets its input
   threshold, but a 3.3 V-native HC-SR04 variant removes both the divider and supply concerns and is preferable.
3. **74HC595 output current.** The shift register's absolute package limit is ~70 mA total. Driving 8 LEDs at 15–20 mA
   each exceeds this; LED count/brightness must be budgeted, or the LEDs sunk through transistors.
4. **Cross-board portability.** GPIO15 is a strapping pin and GPIO16/17 are PSRAM pins on the *classic* ESP32. If this
   code was first tested on a classic ESP32, the mapping silently differs from the S3 — confirm the target part.

### 7.3 How It Should Be Connected

- **3× HC-SR04**: VCC → 5 V rail; GND → common ground; TRIG → GPIO10 (shared trigger is acceptable); each ECHO → its own
  voltage divider → GPIO 13/11/12.
- **SN74HC595N**: VCC → 3.3 V (or 5 V with level-matched logic); GND + OE→GND; MR→VCC; DS→GPIO5, ST_CP→GPIO6,
  SH_CP→GPIO7; each Q output → resistor → LED → GND.
- **Passive buzzer**: signal → GPIO15 (PWM/`tone`); the `tonePin` naming implies a *passive* buzzer, which is correct
  for tone modulation.
- **Traffic-light LEDs**: each colour → series resistor → GPIO 18/17/16.
- **Common ground** between the ESP32-S3 and the 5 V peripheral supply is mandatory (Reus, 2026b).

### 7.4 Findings

The traffic-light-crossing pin map is **logically valid on the ESP32-S3 and electrically protected as built**: the
three 5 V echo lines are clamped by their 1 kΩ series resistors, so the residual action is to confirm those resistors
rather than add new ones. 74HC595 LED current must still be budgeted. The crossing's single shared sonar trigger
(GPIO10) is the per-subsystem precedent that §11 extends to a single trigger shared across the whole city.

---

## 8. Pin Mapping: Railway Crossing and Parking Lot

With component lists now known, concrete GPIO can be assigned from the cleanly-usable set in §6.1, avoiding the 11 pins
already claimed by the traffic-light crossing (5, 6, 7, 10, 11, 12, 13, 15, 16, 17, 18).

### 8.1 Railway Crossing (Gavin; under repair by embedded team) — 8 GPIO + shared trigger

Components: **2× SG90 servo** (barrier arms), **2× HC-SR04** (train detection, shared trigger), **2× signal heads = 4
LEDs**. This is the broken subsystem the embedded team is repairing; §8.1.1 records the leading root-cause hypotheses
the proposed pin/power map is designed to eliminate. The crossing **stays on direct ESP32-S3 GPIO** — its sonar trigger
joins the single city-wide shared trigger line (§11), so it costs 8 dedicated pins plus a share of that one trigger.

| Signal              | GPIO | Direction | Notes                                       |
|---------------------|------|-----------|---------------------------------------------|
| Servo 1 (PWM)       | 1    | Output    | LEDC PWM channel                            |
| Servo 2 (PWM)       | 2    | Output    | LEDC PWM channel                            |
| Sonar ECHO 1        | 14   | Input     | **5 V — needs divider/level shift** (§7.2)  |
| Sonar ECHO 2        | 21   | Input     | **5 V — needs divider/level shift** (§7.2)  |
| Signal head 1 LED A | 38   | Output    | e.g. red                                    |
| Signal head 1 LED B | 39   | Output    | e.g. white/green                            |
| Signal head 2 LED A | 40   | Output    | e.g. red                                    |
| Signal head 2 LED B | 41   | Output    | e.g. white/green                            |
| Sonar TRIG          | (4)  | Output    | **Shared city-wide trigger** — GPIO4 (§11)  |

#### 8.1.1 Root-Cause Hypotheses for the Failure

The audit points to four likely causes of the railway crossing's failure, in descending order of probability. The
inspection should test each on the physical board:

1. **Servo brownout / shared-rail collapse.** Two SG90 servos can pull ~1200 mA on inrush (§10) against a 500 mA rail;
   if they share the sensor/logic rail or move simultaneously, the resulting voltage sag can reset the MCU or stall the
   barrier mid-travel. With the echo lines already protected (#4 below), this is now the **prime suspect** — verify rail
   separation, sequential servo motion, and a common ground.
2. **Firmware / board mismatch or GPIO conflict.** The PlatformIO env is `esp32-s3-devkitm-1` (a MINI-1) while the board
   is a DevKitC-1 (WROOM-1, §6) — a board-definition mismatch that can mis-map signals. Likewise, the railway firmware's
   current `city_config.h` reuses pin numbers already taken by Hugo's crossing (it declares servos on 4/5, sonars on
   6/7/15/16 and LEDs on 10/11/17/18) — these overlap the traffic-light crossing and **must be reconciled to the master
   map (§8.3)** before integration. Confirm the deployed firmware matches §8.3 and the right board.
3. **Boot-strapping / PSRAM pin misuse.** A peripheral wired to GPIO0/3/45/46 or GPIO35–37 (reserved for octal
   flash/PSRAM) can prevent boot or be silently non-functional.
4. **Echo protection (verify — no longer prime suspect).** Unprotected, a 5 V HC-SR04 echo can damage the GPIO, but
   these builds fit a 1 kΩ series resistor on every echo line (§7.2). Still confirm the railway's resistors are present
   and correctly valued, since a single missing one would reopen this path.

### 8.2 Parking Lot (Bram) — 6 GPIO + shared I2C

Components: **2× HC-SR04** (bay detection, shared trigger), **2× RGB LED via 74HC595** shift register, **I2C LCD/OLED**
(on the shared bus).

| Signal               | GPIO | Direction | Notes                                              |
|----------------------|------|-----------|----------------------------------------------------|
| Sonar TRIG           | (4)  | Output    | **Shared city-wide trigger** — GPIO4 (§11)         |
| Sonar 1 ECHO         | 47   | Input     | **5 V — needs divider/level shift** (§7.2)         |
| Sonar 2 ECHO         | 48   | Input     | **5 V — needs divider/level shift** (§7.2)         |
| 74HC595 DS (data)    | 10   | Output    | Drives 6 RGB channels (2 RGB LEDs) from one 595    |
| 74HC595 ST_CP (latch)| 42   | Output    | —                                                  |
| 74HC595 SH_CP (clock)| 45†  | Output    | Strapping pin — see warning below                  |
| I2C SDA              | 8    | Bidir     | Shared bus (parking LCD/OLED + bridge node)        |
| I2C SCL              | 9    | Bidir     | Shared bus                                         |

† **One pin still spills.** After consolidating the sonar triggers (§11), the only assignment with no clean pin left is
the parking 595 clock. It lands on a **strapping pin (GPIO45)**, an output that must idle in a boot-safe state. This is
a single, low-risk compromise — **native USB (GPIO19/20) is fully preserved** — and it disappears entirely if parking's
595 is daisy-chained off the traffic crossing's 595 (§11).

### 8.3 Master Pin Map (Shared ESP32-S3 DevKitC-1)

| GPIO | Assignment                       | GPIO | Assignment                          |
|------|----------------------------------|------|-------------------------------------|
| 1    | Railway servo 1                  | 16   | Traffic crossing green              |
| 2    | Railway servo 2                  | 17   | Traffic crossing orange             |
| 4    | **Shared sonar TRIG (all 7)**    | 18   | Traffic crossing red                |
| 5    | Traffic crossing 595 data        | 21   | Railway sonar echo 2                |
| 6    | Traffic crossing 595 latch       | 38   | Railway signal 1 LED A              |
| 7    | Traffic crossing 595 clock       | 39   | Railway signal 1 LED B              |
| 8    | I2C SDA (shared)                 | 40   | Railway signal 2 LED A              |
| 9    | I2C SCL (shared)                 | 41   | Railway signal 2 LED B              |
| 10   | Parking 595 data                 | 42   | Parking 595 latch                   |
| 11   | Traffic crossing echo T2         | 47   | Parking sonar echo 1                |
| 12   | Traffic crossing echo T3         | 48   | Parking sonar echo 2                |
| 13   | Traffic crossing echo T1         | 45 † | Parking 595 clock (strapping)       |
| 14   | Railway sonar echo 1             | 15   | Traffic crossing buzzer             |

Reserved/untouched: GPIO 26–37 (flash + octal PSRAM), 43/44 (UART0 debug), 46/3/0 (strapping), **19/20 (native USB —
preserved)**. All 25 clean pins are consumed and exactly **one** strapping pin (GPIO45) is used.

> **Recommended configuration.** A single shared trigger (GPIO4) drives all 7 HC-SR04 sensors, collapsing the three
> per-subsystem trigger lines into one and freeing the pins that previously forced the map onto native USB. The union now
> fits on the 25 clean pins plus one strapping pin (GPIO45, parking 595 clock) — native USB intact, no I2C expander,
> every subsystem on direct GPIO. To remove even that one strapping pin, **daisy-chain parking's 595 off the traffic
> crossing's 595** (§11): the two RGB LEDs then share the existing data/latch/clock lines and parking needs no 595 pins
> of its own.

### 8.4 Findings

All three subsystems are assigned **without a single GPIO-number collision** and **entirely on direct GPIO** — no
subsystem is moved to the I2C bus. Consolidating the seven sonar triggers onto one shared line (§11) is what makes this
fit: the map lands on the 25 clean pins plus exactly one strapping pin, with native USB preserved. The current railway
firmware pin numbers overlap the traffic crossing and must be reconciled to this map (§8.1.1 #2).

---

## 9. Resource Conflict Analysis

*Answers sub-question 3: does the aggregate GPIO demand of all subsystems fit within the usable budget?*

### 9.1 Table 4: Aggregate GPIO Demand on the Shared ESP32-S3

| Consumer                                         | GPIO demand |
|--------------------------------------------------|-------------|
| Parking lot (excl. I2C)                          | 6           |
| Railway crossing                                 | 9           |
| Traffic-light crossing                           | 11          |
| **Subtotal (direct GPIO, per-subsystem triggers)** | **26**    |
| I2C bus (bridge node + parking)                  | 2           |
| **Total required (naïve)**                       | **28**      |
| Clean GPIO on DevKitC-1                           | **25**      |
| *— consolidating 3 subsystem triggers → 1 shared line (§11) —* |  |
| Sonar triggers saved                             | −2          |
| **Direct subtotal (shared trigger)**             | **24**      |
| I2C bus (bridge node + parking)                  | 2           |
| **Total (shared trigger)**                       | **26**      |
| Fits on 25 clean pins + **1 strapping pin** (USB preserved) | ✅ |
| *— optional: daisy-chain parking 595 off traffic 595 —* | −3 (595 control lines) |
| **Total (shared trigger + chained 595)**         | **23**      |

### 9.2 Findings

The **naïve direct demand is 26 GPIO + 2 I2C = 28**, exceeding the **25 clean pins** on the DevKitC-1, so the unified
pin map does **not** fit one board as fully direct-wired with per-subsystem triggers. **Consolidating the three
subsystem trigger lines into one shared sonar trigger (§11) removes 2 pins**, bringing the union to **24 direct + 2 I2C
= 26** — which fits on the 25 clean pins **plus a single strapping pin** (parking's 595 clock), with **native USB fully
preserved and every subsystem on direct GPIO**. No subsystem needs to move to the I2C bus. Daisy-chaining parking's 595
off the traffic crossing's 595 optionally removes even that one strapping pin, taking the union to 23. There is no
direct pin-*number* collision in the master map; the only residual overflow is the single strapping-pin assignment.

---

## 10. Current Consumption and Power Bottlenecks

*Answers sub-question 4: what is the peak current demand per subsystem, and where are the power bottlenecks?*

Current is sourced from the ESP32-S3 3.3 V domain (logic/GPIO) and the shared 5 V peripheral rail. The 5 V rail on the
Keyestudio KS0534 is limited to 500 mA (Reus, 2026b).

### 10.1 Table 5: Estimated Peak Current per Subsystem

| Subsystem / element              | Rail   | Estimated peak | Basis                                       |
|----------------------------------|--------|----------------|---------------------------------------------|
| Traffic crossing: 3× HC-SR04     | 5 V    | ~45 mA         | ~15 mA each during ping burst               |
| Traffic crossing: 595 + LEDs     | 3.3 V  | ≤70 mA         | Package-limited; budget LED count           |
| Traffic crossing: buzzer + R/Y/G | 3.3 V  | ~75 mA         | ~30 mA buzzer + ~45 mA (3 LEDs)             |
| Railway: 2× SG90 servo           | 5 V    | **~1200 mA**   | ~600 mA stall/inrush each (Reus, 2026b)     |
| Railway: 2× HC-SR04              | 5 V    | ~30 mA         | ~15 mA each during ping burst               |
| Railway: 4 signal LEDs           | 3.3 V  | ~60 mA         | ~15 mA × 4                                  |
| Parking: 2× HC-SR04              | 5 V    | ~30 mA         | ~15 mA each                                 |
| Parking: 595 + 2 RGB LEDs        | 3.3 V  | ~90 mA         | ~15 mA × 6 channels                         |
| Parking: I2C LCD/OLED            | 3.3 V  | ~20 mA         | Backlight/driver dependent                  |
| ESP32-S3 (Wi-Fi active)          | 3.3 V  | ~240–350 mA    | RF peak (Espressif Systems, 2026)           |

### 10.2 Findings

The dominant load is the railway crossing's **2× SG90 servos at ~1200 mA combined stall/inrush** on the 5 V rail — by
itself more than double the 500 mA rail limit (Reus, 2026b). Aggregate 3.3 V logic draw (~315 mA peripherals) sits on
top of the ESP32-S3's own ~240–350 mA Wi-Fi peak. The 5 V/500 mA rail is therefore the binding power bottleneck, driven
almost entirely by simultaneous servo motion. **Sequential (one-at-a-time) servo activation, rail separation (logic on
USB-C, actuators on the regulated rail), and a dedicated common ground are mandatory** to stay within budget — exactly
the mitigations established for the bridge (Reus, 2026b). Note that the shared trigger (§11) does not change this: it
relieves the *pin* budget, not the 500 mA rail.

---

## 11. Fitting the Pin Map: Consolidating Shared Sonar Triggers

*Answers sub-question 5: can the unified pin map be made to fit on direct GPIO alone — by consolidating the sonar
trigger lines — without offloading any subsystem to the I2C bus?*

The unified pin map must fit one ESP32-S3 (§2), but the fully direct-wired union with per-subsystem triggers is 3 pins
over the clean budget (§9). The team's decision is to **keep every subsystem on direct GPIO** — including the railway
crossing — rather than offload I/O to the I2C bus. The lever that makes this work is the HC-SR04 trigger line.

**Why triggers can be shared.** An HC-SR04 trigger is a momentary ~10 µs pulse that simply starts a measurement; it
carries no per-sensor data. Wiring all seven sensors' TRIG pins to **one shared GPIO** fires them together from a single
output. The city currently uses three separate trigger lines (one per subsystem); collapsing them to one shared line on
GPIO4 frees 2 GPIO — exactly enough to pull the union back onto the clean budget. Counted against a naïve
one-trigger-per-sensor layout (7 triggers), the same consolidation would free 6 pins; the team's builds already share
within each subsystem, so the net saving on the union is 2.

**The trade-off: echo cross-talk.** Firing all sensors simultaneously means a sensor could, in principle, hear a
neighbour's echo. In this city that risk is low — each subsystem sits on its own tile, so the sensors are physically far
apart — and it is further contained by gating each echo to its own time window in firmware. (If two sensors are ever
mounted close together, the shared trigger can be split back out at the cost of one extra pin.)

**What stays on real GPIO regardless.** The HC-SR04 **echo** lines are timed to the microsecond and the SG90 servos need
a continuous PWM waveform, so both stay on dedicated MCU pins. Echoes cannot be merged — each returns its own timing —
which is why only the trigger is shareable.

**Optional further saving — chain the shift registers.** The 74HC595 is chainable: parking's two RGB LEDs can be driven
by **daisy-chaining a second 595 off the traffic crossing's existing 595**, sharing its data/latch/clock lines. That
removes parking's three dedicated 595 control pins, eliminating even the single strapping-pin spill (§8.3) and taking the
union to 23 of 25 pins. This is an optional optimisation layered on top of the shared trigger, not a replacement for it.

**Considered and rejected: I2C offload.** Moving the railway's on/off I/O onto a PCF8574 I2C expander (Texas
Instruments, 2024) was evaluated as an alternative and would also free enough pins, but it adds a bus device, bus-address
management and a failure dependency on the I2C bus for a subsystem that is otherwise self-contained. The team chose the
simpler shared-trigger route, which keeps the railway fully on direct GPIO. The 5 V echo inputs keep their existing
1 kΩ series protection (§7.2), and the servo power problem (§10) is unchanged.

### 11.1 Findings

Consolidating the seven HC-SR04 triggers onto a **single shared GPIO (GPIO4)** is the chosen fix: it frees the 2 GPIO
needed to bring the unified pin map from 28 down to 26 — fitting on the 25 clean pins plus one strapping pin, with
native USB preserved and **every subsystem, including the railway, on direct GPIO and off the I2C bus**. The only
trade-off, simultaneous-ping echo cross-talk, is low-risk here and gated in firmware. Daisy-chaining parking's 595
optionally removes the last strapping-pin spill (union → 23). None of this touches the 500 mA rail, which still requires
the §10 power mitigations.

---

## 12. Synthesis

The audit shows that the unified firmware's pin map — every subsystem's I/O assigned as if all four could share one
**ESP32-S3-DevKitC-1** — does **not** fit as naïvely direct-wired, but is made to fit on direct GPIO with one targeted
consolidation:

- The **DevKitC-1's octal-PSRAM module reserves GPIO35–37** (and GPIO26–34 are not broken out), cutting the clean budget
  to ~25 pins. The 26 direct GPIO + 2 I2C lines (28 total) overflow by 3 with per-subsystem triggers.
- The pin maps are logically valid and the 5 V HC-SR04 echo lines (7 sonars across the subsystems) are **already
  protected by 1 kΩ series resistors** — the residual task is to verify each one, not to add level-shifting.
- The shared 5 V/500 mA rail is the power bottleneck, dominated by the railway crossing's **~1200 mA dual-servo inrush**.

For the project group, this translates into a concrete integration checklist:

- **Adopt the master pin map (§8.3) as the single source of truth for the merged firmware.** Every subsystem's signals
  use the GPIO assigned there, so the three codebases combine into one conflict-free pin definition valid on every board.
- **Consolidate all seven HC-SR04 triggers onto one shared GPIO (GPIO4).** This frees the 2 GPIO that bring the union to
  26, fitting on the 25 clean pins plus one strapping pin — native USB preserved, every subsystem on direct GPIO, no I2C
  expander (§11). Optionally chain parking's 595 off the traffic 595 to remove the last strapping-pin spill.
- **Each member confirms the 1 kΩ series resistor on their own board's HC-SR04 echo lines** — protection is already
  fitted, so this is a check, not new work (§7.2). The railway board is the priority, since wiring and power are its
  prime failure suspects (§8.1.1).
- **On the railway board, apply sequential servo activation and rail separation** to stay within the 500 mA limit
  (§10; Reus, 2026b).
- **Keep each subsystem on its own board in deployment** — the merged firmware lights up only the peripherals present —
  while keeping the master pin map valid as if everything shared one controller.

### 12.1 Next Steps

This audit is the **Analyse** stage; it feeds directly into the remaining integration work:

1. **Reconcile the firmware to the master map.** Update `apps/embedded/smart_city_v2/include/city_config.h` so the
   railway pins and the new shared sonar trigger match §8.3 — the current code uses separate per-sonar triggers and
   overlaps the traffic-light crossing's pins (§8.1.1 #2). Also align the PlatformIO env to the DevKitC-1 (§6).
2. **Produce the Integration Blueprint (Design).** Turn this audit into a full city wiring schematic plus a physical
   mount/layout diagram and power-rail routing, showing how every module connects to the central bus and rails.
3. **Hardware bring-up (Realise).** On Bridge-PCB arrival, validate the buck-converter voltages, scan the I2C bus and
   validate the shift register, then debug the C++ Bridge class under real mechanical load.
4. **Repair and integrate the railway crossing (Realise).** Work the ranked root-cause checklist (§8.1.1) and apply the
   power mitigations (§10), then wire it to the master map.
5. **Draft the Deployment Advisory for the City Mayor (Advice).** Translate this blueprint into a stakeholder report on
   scalability, electrical-safety compliance and maintenance footprint, and request a formal Go/No-Go decision.

---

## 13. References

* Espressif Systems. (2023). *ESP32-S3-DevKitC-1 v1.1 user guide*. Retrieved May 27, 2026, from
  https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html
* Espressif Systems. (2026). *ESP32-S3 series datasheet (Version 2.2)*. Retrieved May 27, 2026,
  from https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf
* NXP Semiconductors. (2015). *PCA9685: 16-channel, 12-bit PWM Fm+ I2C-bus LED controller (Rev. 4)*. Retrieved
  May 27, 2026, from https://www.nxp.com/docs/en/data-sheet/PCA9685.pdf
* NXP Semiconductors. (2021). *UM10204 I2C-bus specification and user manual*. Retrieved May 27, 2026,
  from https://www.nxp.com/docs/en/user-guide/UM10204.pdf
* SparkFun Electronics. (n.d.). *Voltage dividers* [Tutorial]. Retrieved May 27, 2026,
  from https://learn.sparkfun.com/tutorials/voltage-dividers/all
* Texas Instruments. (2024). *PCF8574 remote 8-bit I/O expander for I2C bus* (Original July 2001, revised September
  2024). Retrieved May 27, 2026, from https://www.ti.com/lit/ds/symlink/pcf8574.pdf
* Reus, R. (2026a). [Analysis: Integrated I2C bridge node & power autonomy strategy](./bridge/bridge_node_architecture_analysis.md).
  Retrieved May 27, 2026.
* Reus, R. (2026b). [Power usage analysis and constraints](./bridge/power_analysis.md). Retrieved May 27, 2026.
