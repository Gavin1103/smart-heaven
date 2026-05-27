# Analysis: Multi-Subsystem Pin & Power Resource Audit (Shared ESP32-S3)

**Author:** Rocco Reus – Embedded & Robotics Engineer  
**Date:** May 27, 2026  
**Version:** 1.3 <br>
**Classification:** Internal <br>
**Company**: Smart Heaven B.V.

---

## Table of Contents

<!-- TOC -->
* [Analysis: Multi-Subsystem Pin & Power Resource Audit (Shared ESP32-S3)](#analysis-multi-subsystem-pin--power-resource-audit-shared-esp32-s3)
  * [Table of Contents](#table-of-contents)
  * [1. Introduction](#1-introduction)
  * [2. Problem Statement](#2-problem-statement)
  * [3. Research Questions](#3-research-questions)
  * [4. Subsystem Inventory](#4-subsystem-inventory)
    * [4.1 Table 1: Subsystem GPIO and Power Catalog](#41-table-1-subsystem-gpio-and-power-catalog)
    * [4.2 Findings](#42-findings)
  * [5. ESP32-S3 GPIO Budget and Reserved Pins](#5-esp32-s3-gpio-budget-and-reserved-pins)
    * [5.1 Table 2: Reserved / Special-Function Pins](#51-table-2-reserved--special-function-pins)
    * [5.2 Findings](#52-findings)
  * [6. Pin Mapping: Traffic-Light Crossing (Detailed)](#6-pin-mapping-traffic-light-crossing-detailed)
    * [6.1 Table 3: Declared Pin Map vs ESP32-S3 Viability](#61-table-3-declared-pin-map-vs-esp32-s3-viability)
    * [6.2 Electrical Specification Issues](#62-electrical-specification-issues)
    * [6.3 How It Should Be Connected](#63-how-it-should-be-connected)
    * [6.4 Findings](#64-findings)
  * [7. Pin Mapping: Railway Crossing and Parking Lot](#7-pin-mapping-railway-crossing-and-parking-lot)
    * [7.1 Railway Crossing (Gavin; under repair by embedded team) — 9 GPIO](#71-railway-crossing-gavin-under-repair-by-embedded-team--9-gpio)
      * [7.1.1 Root-Cause Hypotheses for the Failure](#711-root-cause-hypotheses-for-the-failure)
    * [7.2 Parking Lot (Bram) — 6 GPIO + shared I2C](#72-parking-lot-bram--6-gpio--shared-i2c)
    * [7.3 Master Pin Map (Shared ESP32-S3 DevKitC-1)](#73-master-pin-map-shared-esp32-s3-devkitc-1)
    * [7.4 Findings](#74-findings)
  * [8. Resource Conflict Analysis](#8-resource-conflict-analysis)
    * [8.1 Table 4: Aggregate GPIO Demand on the Shared ESP32-S3](#81-table-4-aggregate-gpio-demand-on-the-shared-esp32-s3)
    * [8.2 Findings](#82-findings)
  * [9. Current Consumption and Power Bottlenecks](#9-current-consumption-and-power-bottlenecks)
    * [9.1 Table 5: Estimated Peak Current per Subsystem](#91-table-5-estimated-peak-current-per-subsystem)
    * [9.2 Findings](#92-findings)
  * [10. Mitigation: Offloading to the I2C Bus](#10-mitigation-offloading-to-the-i2c-bus)
    * [10.1 Findings](#101-findings)
  * [11. Synthesis](#11-synthesis)
  * [12. References](#12-references)
<!-- TOC -->

---

## 1. Introduction

The Smart Heaven city simulation integrates several independent infrastructure subsystems — a parking lot, a railway
crossing, a traffic-light pedestrian crossing, and a modular bridge — onto a shared embedded platform. As more
subsystems are consolidated onto a single ESP32-S3 controller, the finite number of general-purpose I/O (GPIO) pins and
the limited current capacity of the power rails become hard design constraints rather than abstract concerns.

This analysis audits the electrical specifications, I/O pin requirements, and current consumption of every remaining
subsystem in order to identify resource conflicts and potential power bottlenecks **before** they manifest as
field failures. It also serves as the root-cause inspection record for **Gavin's railway crossing**, a non-functioning subsystem the
embedded team (Rocco, Bram, Hugo) must repair, motivating a physical inspection of its electrical and logic flows.

This work builds on the earlier I2C bridge-node architecture analysis and the system power analysis (Reus, 2026a; Reus,
2026b), reusing their addressable-node and dual-rail power strategy as candidate mitigations.

---

## 2. Problem Statement

All four subsystems are currently intended to run on a **single, shared ESP32-S3**. The ESP32-S3 exposes a generous but
finite GPIO set, a meaningful fraction of which is reserved for SPI flash, PSRAM, native USB, the debug UART, and
boot-strapping (Espressif Systems, 2026). When the directly-wired pin demands of multiple subsystems are summed, the
total can approach or exceed the number of pins that are actually free to use.

Two distinct failure modes arise from this consolidation:

1. **Logic/resource conflicts** — two subsystems claiming the same GPIO number, or the total pin demand exceeding the
   usable budget, leaving no headroom for the I2C bus, debug UART, or native USB.
2. **Electrical/power conflicts** — peripherals whose logic levels or current draw exceed what the ESP32-S3 GPIO and the
   shared power rails can safely supply, including the 5 V echo output of HC-SR04 sensors driven into 3.3 V pins, and
   the cumulative LED/buzzer/motor current on a 500 mA-limited rail.

Both must be quantified to determine whether the current single-controller, directly-wired topology is viable or whether
subsystems must be offloaded onto the shared I2C bus.

---

## 3. Research Questions

**Main Research Question**  
Can all remaining subsystems share a single ESP32-S3 without GPIO or power conflicts, and if not, how should they be
re-partitioned?

**Sub-questions**

1. How many usable GPIO pins does the ESP32-S3 actually expose after reserved functions are excluded?
2. Is the declared traffic-light-crossing pin map electrically and logically valid on the ESP32-S3?
3. Does the aggregate GPIO demand of all subsystems fit within the usable budget?
4. What is the peak current demand per subsystem, and where are the power bottlenecks?
5. Can the railway crossing be moved onto the I2C bus to relieve the pin budget?

---

## 4. Subsystem Inventory

The audit covers four subsystems. Three are directly wired to the shared ESP32-S3; the bridge is an addressable node on
the I2C bus and therefore consumes bus lines plus power rather than a large block of dedicated GPIO (Reus, 2026a).

### 4.1 Table 1: Subsystem GPIO and Power Catalog

| Subsystem               | Built by | Direct GPIO | Bus/Interface  | Primary loads                                       |
|-------------------------|----------|-------------|----------------|-----------------------------------------------------|
| Parking lot             | Bram     | 6           | + I2C (shared) | 2× HC-SR04, 2× RGB LED via 74HC595, I2C LCD/OLED    |
| Railway crossing        | Gavin¹   | 9           | Direct GPIO²   | 2× SG90 servo, 2× HC-SR04, 2× signal head (4 LEDs)  |
| Traffic-light crossing  | Hugo     | 11          | Direct GPIO    | 3× HC-SR04, 74HC595 + LEDs, buzzer, RYG signal      |
| Bridge                  | Rocco    | 0 (node)    | I2C (2 lines)  | Servos/stepper/sensors via local node + power       |

¹ The railway crossing is the **broken subsystem under repair**: built by Gavin, now being debugged and fixed by the
embedded team (Rocco, Bram, Hugo). It is the primary root-cause target of this audit (see §7.1). Reference build:
`docs/Gavin/railway-barrier/`.  
² Candidate for migration to the I2C bus — see §10.

> **Component sources & discrepancies.** The railway-crossing parts (2 servos, 2 sonars, 2 signal heads = 4 LEDs) are
> the ones Gavin built that subsystem around. Parking parts are reconciled from Bram's documented BOM
> (`docs/features/Parking/parking.md`) and his stated build intent. Three discrepancies are flagged for resolution:
> 1. The BOM lists a 0.96" **I2C OLED** (JMD0.96D-1), not a parallel LCD — I assume I2C here (no extra GPIO beyond the bus).
> 2. The BOM lists **KY-011 RG** (2-colour) LED modules; this audit follows Bram's **RGB** intent driven via the
>    74HC595 shift register.
> 3. The BOM provisions parking with its **own ESP32-C3 (bays) + ESP32-S3 (sign)**, which conflicts with the
>    single-shared-ESP32-S3 premise of this audit. Pin assignments below assume the shared-controller scenario the audit
>    was scoped to; if parking keeps its own controllers, its 6 pins drop out of the shared budget (see §8).

### 4.2 Findings

Three subsystems totalling **26 directly-wired GPIO** plus a shared 2-wire I2C bus are targeted at one ESP32-S3. All
three now have concrete component lists, enabling a full per-pin assignment and collision check (§7–§8). The parking
BOM's separate-controller approach is the single largest open question affecting the shared budget.

---

## 5. ESP32-S3 GPIO Budget and Reserved Pins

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

### 5.1 Table 2: Reserved / Special-Function Pins on the DevKitC-1 (WROOM-1, octal PSRAM)

| Function                          | Pins                          | Usable for peripherals?                          |
|-----------------------------------|-------------------------------|--------------------------------------------------|
| SPI flash + unbonded pins         | GPIO26–GPIO34                 | No (not broken out to the DevKitC-1 headers)     |
| **Octal flash/PSRAM (reserved)**  | **GPIO35–GPIO37**             | **No — broken out but reserved; do not use**     |
| Native USB (USB-Serial-JTAG)   | GPIO19 (D-), GPIO20 (D+)      | Only if native USB is unused                     |
| Default UART0 (debug log)      | GPIO43 (TX), GPIO44 (RX)      | Only if serial logging is sacrificed             |
| Strapping (boot)               | GPIO0, GPIO3, GPIO45, GPIO46  | With care; avoid for outputs that float at boot  |

Excluding flash and octal-PSRAM pins, the cleanly-usable set is:
**GPIO 1, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 21, 38, 39, 40, 41, 42, 47, 48 = 25 pins.**
Native-USB (19, 20) and strapping (0, 3, 45, 46) pins can be reclaimed under tradeoffs, raising the absolute ceiling to
roughly **31 pins** — at the cost of native USB and a more fragile boot configuration.

> **Onboard RGB LED.** On the DevKitC-1 the onboard addressable RGB LED is wired to **GPIO38** (board v1.1; **GPIO48** on
> v1.0). These pins stay usable, but anything assigned to them shares the line with the onboard LED — the master map
> (§7.3) places signals on both, so on the deployed board rev one assignment should either tolerate the shared LED or be
> moved (Espressif Systems, 2023).

### 5.2 Findings

Despite the 45-GPIO die, the DevKitC-1 breaks out 36 pins and the **octal-PSRAM module reserves GPIO35–37** (with
GPIO26–34 not bonded to the headers), leaving only **~25 cleanly-usable GPIO** (~31 if USB and strapping pins are
sacrificed). This is the real budget against which the 26-pin direct demand plus the
2-wire I2C bus must be measured — and the margin is effectively zero.

---

## 6. Pin Mapping: Traffic-Light Crossing (Detailed)

This is **Hugo's** subsystem and the only one with a complete declared pin map. It is included because it shares the
ESP32-S3 with the others and was submitted for ESP32-S3 viability validation; its electrical issues (§6.2) are also a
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

### 6.1 Table 3: Declared Pin Map vs ESP32-S3 Viability

| Signal           | GPIO | Direction | ESP32-S3 status                | Notes                                          |
|------------------|------|-----------|--------------------------------|------------------------------------------------|
| triggerPin       | 10   | Output    | ✅ Valid                       | ADC1 channel; fine as digital output           |
| echoPinT1        | 13   | Input     | ⚠️ Valid pin, **5 V hazard**   | HC-SR04 echo is 5 V — needs level shift         |
| echoPinT2        | 11   | Input     | ⚠️ Valid pin, **5 V hazard**   | Same as above                                  |
| echoPinT3        | 12   | Input     | ⚠️ Valid pin, **5 V hazard**   | Same as above                                  |
| dataPin (DS)     | 5    | Output    | ✅ Valid                       | —                                              |
| latchPin (ST_CP) | 6    | Output    | ✅ Valid                       | —                                              |
| clockPin (SH_CP) | 7    | Output    | ✅ Valid                       | —                                              |
| tonePin (buzzer) | 15   | Output    | ✅ Valid                       | Strapping pin on classic ESP32; **free on S3** |
| redTraffic       | 18   | Output    | ✅ Valid                       | —                                              |
| orangeTraffic    | 17   | Output    | ✅ Valid                       | Used for PSRAM on classic ESP32-WROVER; free on S3 |
| greenTraffic     | 16   | Output    | ✅ Valid                       | Used for PSRAM on classic ESP32-WROVER; free on S3 |

All 11 pins are individually valid GPIOs on the ESP32-S3: none collide with flash (26–37), native USB (19/20), UART0
(43/44), or strapping (0/3/45/46) pins, and none are input-only. **At the pin-assignment level the layout works.**

### 6.2 Electrical Specification Issues

1. **HC-SR04 echo is 5 V; the ESP32-S3 is not 5 V-tolerant.** The three echo lines (GPIO 13, 11, 12) drive a 5 V logic
   high directly into 3.3 V-max pins. This can latch up or progressively damage the input and is the most likely
   root cause of an intermittently "broken" build. Each echo line **must** pass through a voltage divider
   (e.g. 1 kΩ series + 2 kΩ to ground ⇒ ~3.3 V) or a dedicated level shifter (SparkFun Electronics, n.d.).
2. **HC-SR04 supply.** The sensor needs a stable 5 V VCC to ping reliably; a 3.3 V trigger usually meets its input
   threshold, but a 3.3 V-native HC-SR04 variant removes both the divider and supply concerns and is preferable.
3. **74HC595 output current.** The shift register's absolute package limit is ~70 mA total. Driving 8 LEDs at 15–20 mA
   each exceeds this; LED count/brightness must be budgeted, or the LEDs sunk through transistors.
4. **Cross-board portability.** GPIO15 is a strapping pin and GPIO16/17 are PSRAM pins on the *classic* ESP32. If this
   code was first tested on a classic ESP32, the mapping silently differs from the S3 — confirm the target part.

### 6.3 How It Should Be Connected

- **3× HC-SR04**: VCC → 5 V rail; GND → common ground; TRIG → GPIO10 (shared trigger is acceptable); each ECHO → its own
  voltage divider → GPIO 13/11/12.
- **SN74HC595N**: VCC → 3.3 V (or 5 V with level-matched logic); GND + OE→GND; MR→VCC; DS→GPIO5, ST_CP→GPIO6,
  SH_CP→GPIO7; each Q output → resistor → LED → GND.
- **Passive buzzer**: signal → GPIO15 (PWM/`tone`); the `tonePin` naming implies a *passive* buzzer, which is correct
  for tone modulation.
- **Traffic-light LEDs**: each colour → series resistor → GPIO 18/17/16.
- **Common ground** between the ESP32-S3 and the 5 V peripheral supply is mandatory (Reus, 2026b).

### 6.4 Findings

The traffic-light-crossing pin map is **logically valid on the ESP32-S3 but electrically unsafe as wired**: the three
unprotected 5 V echo lines are a credible root cause of failure and must be level-shifted. 74HC595 LED current must also
be budgeted.

---

## 7. Pin Mapping: Railway Crossing and Parking Lot

With component lists now known, concrete GPIO can be assigned from the cleanly-usable set in §5.1, avoiding the 11 pins
already claimed by the traffic-light crossing (5, 6, 7, 10, 11, 12, 13, 15, 16, 17, 18).

### 7.1 Railway Crossing (Gavin; under repair by embedded team) — 9 GPIO

Components: **2× SG90 servo** (barrier arms), **2× HC-SR04** (train detection, shared trigger), **2× signal heads = 4
LEDs**. This is the broken subsystem the embedded team is repairing; §7.1.1 records the leading root-cause hypotheses
the proposed pin/power map is designed to eliminate.

| Signal              | GPIO | Direction | Notes                                       |
|---------------------|------|-----------|---------------------------------------------|
| Servo 1 (PWM)       | 1    | Output    | LEDC PWM channel                            |
| Servo 2 (PWM)       | 2    | Output    | LEDC PWM channel                            |
| Sonar shared TRIG   | 4    | Output    | One trigger drives both HC-SR04             |
| Sonar 1 ECHO        | 14   | Input     | **5 V — needs divider/level shift** (§6.2)  |
| Sonar 2 ECHO        | 21   | Input     | **5 V — needs divider/level shift** (§6.2)  |
| Signal head 1 LED A | 38   | Output    | e.g. red                                    |
| Signal head 1 LED B | 39   | Output    | e.g. white/green                            |
| Signal head 2 LED A | 40   | Output    | e.g. red                                    |
| Signal head 2 LED B | 41   | Output    | e.g. white/green                            |

#### 7.1.1 Root-Cause Hypotheses for the Failure

The audit points to four likely causes of the railway crossing's failure, in descending order of probability. The
inspection should test each on the physical board:

1. **5 V echo into a non-5 V-tolerant pin.** As with Hugo's crossing (§6.2), an unprotected HC-SR04 echo line can damage
   or destabilise the GPIO. **Check first** — measure the echo line voltage and confirm a divider/level-shifter is
   present. This is the single most likely failure mode.
2. **Servo brownout / shared-rail collapse.** Two SG90 servos can pull ~1200 mA on inrush (§9); if they share the
   sensor/logic rail or move simultaneously, the resulting voltage sag can reset the MCU or stall the barrier mid-travel.
   Verify rail separation and a common ground.
3. **GPIO conflict on a shared board.** If the railway code reuses pin numbers already taken by Hugo's crossing
   (5, 6, 7, 10, 11, 12, 13, 15, 16, 17, 18) or lands on a strapping/flash/PSRAM pin, behaviour is undefined. The §7.3
   map resolves this; confirm the deployed firmware matches it.
4. **Boot-strapping / PSRAM pin misuse.** A peripheral wired to GPIO0/3/45/46 or GPIO35–37 (reserved for octal
   flash/PSRAM) can prevent boot or be silently non-functional.

### 7.2 Parking Lot (Bram) — 6 GPIO + shared I2C

Components: **2× HC-SR04** (bay detection, shared trigger), **2× RGB LED via 74HC595** shift register, **I2C LCD/OLED**
(on the shared bus).

| Signal               | GPIO | Direction | Notes                                              |
|----------------------|------|-----------|----------------------------------------------------|
| Sonar shared TRIG    | 42   | Output    | One trigger drives both HC-SR04                    |
| Sonar 1 ECHO         | 47   | Input     | **5 V — needs divider/level shift** (§6.2)         |
| Sonar 2 ECHO         | 48   | Input     | **5 V — needs divider/level shift** (§6.2)         |
| 74HC595 DS (data)    | 19†  | Output    | Drives 6 RGB channels (2 RGB LEDs) from one 595    |
| 74HC595 ST_CP (latch)| 20†  | Output    | —                                                  |
| 74HC595 SH_CP (clock)| 0†   | Output    | Strapping pin — see warning below                  |
| I2C SDA              | 8    | Bidir     | Shared bus (parking LCD/OLED + bridge node)        |
| I2C SCL              | 9    | Bidir     | Shared bus                                         |

† **No clean pins remain.** GPIO19/20 are the native-USB lines and GPIO0 is a boot-strapping pin. Assigning the parking
shift register here is only possible by **sacrificing native USB** (program via UART instead) and accepting a strapping
pin as an output that must idle in a boot-safe state. This is the budget exhaustion made concrete — see §8 and the
recommended I2C offload in §10, which removes the need for these compromises.

### 7.3 Master Pin Map (Shared ESP32-S3 DevKitC-1)

| GPIO | Assignment                       | GPIO | Assignment                          |
|------|----------------------------------|------|-------------------------------------|
| 1    | Railway servo 1                  | 15   | Traffic crossing buzzer             |
| 2    | Railway servo 2                  | 16   | Traffic crossing green              |
| 4    | Railway sonar TRIG               | 17   | Traffic crossing orange             |
| 5    | Traffic crossing 595 data        | 18   | Traffic crossing red                |
| 6    | Traffic crossing 595 latch       | 19   | Parking 595 data † (USB)            |
| 7    | Traffic crossing 595 clock       | 20   | Parking 595 latch † (USB)           |
| 8    | I2C SDA (shared)                 | 21   | Railway sonar 2 echo                |
| 9    | I2C SCL (shared)                 | 38   | Railway signal 1 LED A              |
| 10   | Traffic crossing sonar TRIG      | 39   | Railway signal 1 LED B              |
| 11   | Traffic crossing echo T2         | 40   | Railway signal 2 LED A              |
| 12   | Traffic crossing echo T3         | 41   | Railway signal 2 LED B              |
| 13   | Traffic crossing echo T1         | 42   | Parking sonar TRIG                  |
| 14   | Railway sonar 1 echo             | 47   | Parking sonar 1 echo                |
| 0 †  | Parking 595 clock (strapping)    | 48   | Parking sonar 2 echo                |

Reserved/untouched: GPIO 26–37 (flash + octal PSRAM), 43/44 (UART0 debug), 45/46 (strapping). All 25 clean pins are
consumed and the design has spilled onto USB (19/20) and a strapping pin (0).

### 7.4 Findings

All three subsystems *can* be assigned without a direct pin-number collision, but only by **exhausting every clean GPIO
and spilling onto the native-USB and strapping pins**. There is zero headroom, native USB is sacrificed, and a strapping
pin is pressed into service as an output — a fragile configuration that confirms the platform is over-committed.

---

## 8. Resource Conflict Analysis

### 8.1 Table 4: Aggregate GPIO Demand on the Shared ESP32-S3

| Consumer                          | GPIO demand        |
|-----------------------------------|--------------------|
| Parking lot (excl. I2C)           | 6                  |
| Railway crossing                  | 9                  |
| Traffic-light crossing            | 11                 |
| **Subtotal (direct GPIO)**        | **26**             |
| I2C bus (bridge node + parking)   | 2                  |
| **Total required**                | **28**             |
| Clean GPIO on DevKitC-1           | **25**             |
| Absolute ceiling (sacrifice USB + strapping) | **~31**  |

### 8.2 Findings

The **26 direct GPIO exceed the 25 clean pins** available on the DevKitC-1; including the I2C bus the requirement is **28**.
The design only "fits" by consuming the native-USB pair and a strapping pin (§7.2–7.3), leaving **zero margin**, no
native USB, and no spare pins for a debug UART beyond GPIO43/44. If parking keeps its own controllers (per its BOM, §4),
its 6 pins leave the shared budget and the remaining 20 direct GPIO fit cleanly — making controller partitioning, not
just pin shuffling, the decisive variable. No direct pin-*number* collision exists in the proposed map, but the budget
overflow is real.

---

## 9. Current Consumption and Power Bottlenecks

Current is sourced from the ESP32-S3 3.3 V domain (logic/GPIO) and the shared 5 V peripheral rail. The 5 V rail on the
Keyestudio KS0534 is limited to 500 mA (Reus, 2026b).

### 9.1 Table 5: Estimated Peak Current per Subsystem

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

### 9.2 Findings

The dominant load is the railway crossing's **2× SG90 servos at ~1200 mA combined stall/inrush** on the 5 V rail — by
itself more than double the 500 mA rail limit (Reus, 2026b). Aggregate 3.3 V logic draw (~315 mA peripherals) sits on
top of the ESP32-S3's own ~240–350 mA Wi-Fi peak. The 5 V/500 mA rail is therefore the binding power bottleneck, driven
almost entirely by simultaneous servo motion. **Sequential (one-at-a-time) servo activation, rail separation (logic on
USB-C, actuators on the regulated rail), and a dedicated common ground are mandatory** to stay within budget — exactly
the mitigations established for the bridge (Reus, 2026b).

---

## 10. Mitigation: Offloading to the I2C Bus

Because the direct-wired demand exceeds the GPIO budget (§8), the surplus subsystems must be moved off direct GPIO and
onto the shared I2C bus, exactly as the bridge already is (Reus, 2026a). The bus has ample room for this: it is a
multi-drop bus addressing up to ~112 devices, and currently only the bridge node(s) and the parking display sit on it,
so additional addressable components can be added on the same two wires at no GPIO cost — provided each has a unique
address and the bus capacitance stays in spec (NXP Semiconductors, 2021). The I2C bus is therefore the backbone of this
mitigation; two device classes hang off its two wires to replace the GPIO that was previously run straight to the MCU:

- **I2C GPIO expander (PCF8574):** Each expander adds 8 general-purpose I/O lines over the existing 2-wire bus at a
  unique address. Those lines are *static*, however — the chip only latches a high or low level and cannot generate the
  timed pulse trains a servo needs (Texas Instruments, 2024). The railway crossing's discrete I/O — its shared sonar
  trigger and 4 signal LEDs — collapses onto a single PCF8574.
- **PCA9685 16-channel PWM driver:** Because the PCF8574 has no PWM, the railway crossing's 2 SG90 servos cannot live on
  it. The PCA9685 fills that gap: it shares the same 2-wire bus but generates 16 independent hardware PWM channels, so
  the servos move onto the bus *and* the servo-timing burden is lifted off the MCU (NXP Semiconductors, 2015).

Together the PCF8574 and PCA9685 carry all 9 of the railway crossing's signals on the 2-wire bus. **The 74HC595 shift
register is not a competing alternative to this — it is an optional optimisation layered on top of it.** A PCF8574 has
only 8 I/O lines, so spending several of them one-to-one on LEDs is wasteful; hanging a 74HC595 off the node instead
trades 3 control lines for 8 (chainable) *output* lines, freeing the expander's scarce I/O for inputs and triggers. This
is the same output-fan-out pattern the traffic and parking crossings already use locally (§6, §7.2); placed behind an
I2C node it answers a narrow question — *how to drive many LEDs per node without exhausting the expander* — rather than
replacing the I2C offload itself.

Migrating the railway crossing to the bus — which the embedded team has agreed is acceptable, since it is the broken
subsystem being rebuilt anyway — therefore moves all 9 of its GPIO onto the shared 2-wire I2C bus (PCF8574 for discrete
I/O, PCA9685 for the servos, optionally a 74HC595 behind the node for the signal LEDs). The 5 V echo inputs still need
their own level-shifted return path (§6.2), but the dominant pin pressure disappears: the shared direct-GPIO demand
drops from 26 to ~17, restoring clean headroom and eliminating the USB/strapping compromises of §7. As a bonus it
converts the railway crossing into an addressable node consistent with the bridge architecture, improving fault
isolation (Reus, 2026a).

### 10.1 Findings

Moving the railway crossing onto the I2C bus (PCF8574 for discrete I/O + PCA9685 for the 2 servos, with an optional
74HC595 behind the node for LED fan-out) is both feasible and the recommended fix: it resolves the GPIO overflow,
removes the native-USB and strapping-pin compromises, and aligns the subsystem with the project's existing
addressable-node pattern.

---

## 11. Synthesis

The audit shows that consolidating the parking lot, railway crossing, and traffic-light crossing as fully direct-wired
peripherals on a single **ESP32-S3-DevKitC-1** is **viable only on paper, with no margin**:

- The **DevKitC-1's octal-PSRAM module reserves GPIO35–37** (and GPIO26–34 are not broken out), cutting the clean budget
  to ~25 pins. The 26 direct GPIO + 2 I2C lines
  (28 total) can only be fitted by sacrificing native USB (GPIO19/20) and a strapping pin (GPIO0) — zero headroom.
- The traffic-light crossing's pin map is logically valid but **electrically unsafe**: all 5 V HC-SR04 echo lines (across
  every subsystem — 7 sonars total) are a credible root cause of failure and must be level-shifted.
- The shared 5 V/500 mA rail is the power bottleneck, dominated by the railway crossing's **~1200 mA dual-servo inrush**.

The path forward combines:

- **Level-shift every HC-SR04 echo line** (immediate electrical fix, all three subsystems).
- **Offload the railway crossing (and parking outputs) onto the I2C bus** via PCF8574 + a PCA9685 PWM driver for the
  servos, restoring GPIO headroom, eliminating the USB/strapping compromises, and aligning with the addressable-node
  architecture (Reus, 2026a).
- **Apply sequential servo activation and rail separation** to respect the 500 mA limit (Reus, 2026b).
- **Resolve the controller-partitioning question:** if parking retains its own ESP32-C3/ESP32-S3 (per its BOM), the
  shared budget drops to 20 direct GPIO and fits cleanly — making this decision the single highest-leverage fix.

---

## 12. References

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
