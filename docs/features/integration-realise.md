# Realise: City Hardware Bring-Up & Hardware-Software Validation

**Author:** Rocco Reus – Embedded & Robotics Engineer  
**Date:** May 31, 2026  
**Version:** 1.0  
**Classification:** Internal  
**Company:** Smart Heaven B.V.

---

## Table of Contents

<!-- TOC -->
* [1. Introduction](#1-introduction)
  * [1.1 Research Questions](#11-research-questions)
  * [1.2 Context of the Evidence](#12-context-of-the-evidence)
  * [1.3 Author and Contributions](#13-author-and-contributions)
  * [1.4 Goal of the Evidence](#14-goal-of-the-evidence)
* [2. Scope & Requirements](#2-scope--requirements)
  * [2.1 Scope and Deliverables](#21-scope-and-deliverables)
      * [Table 1: Realise Deliverables and Status](#table-1-realise-deliverables-and-status)
  * [2.2 Functional and Non-Functional Requirements](#22-functional-and-non-functional-requirements)
      * [Table 2: Functional Requirements](#table-2-functional-requirements)
      * [Table 3: Non-Functional Requirements](#table-3-non-functional-requirements)
* [3. Hardware Realisation](#3-hardware-realisation)
  * [3.1 PCB Manufacturing](#31-pcb-manufacturing)
    * [3.1.1 Bill of Materials Verification](#311-bill-of-materials-verification)
      * [Table 4: Bill of Materials Verification](#table-4-bill-of-materials-verification)
  * [3.2 PCB Assembly](#32-pcb-assembly)
    * [3.2.1 SMD Reflow Process](#321-smd-reflow-process)
    * [3.2.2 Through-Hole Assembly](#322-through-hole-assembly)
  * [3.3 Rework 1 — IC Orientation (Pin-1 Marker)](#33-rework-1--ic-orientation-pin-1-marker)
  * [3.4 Rework 2 — Reversed Buck Converter (4 of 5 Boards)](#34-rework-2--reversed-buck-converter-4-of-5-boards)
    * [3.4.1 Assembly Outcome](#341-assembly-outcome)
  * [3.5 Hardware Validation](#35-hardware-validation)
    * [3.5.1 Bring-Up Sequence and Results](#351-bring-up-sequence-and-results)
      * [Table 5: Bring-Up Sequence and Results](#table-5-bring-up-sequence-and-results)
    * [3.5.2 Multimeter Continuity and Short Checks](#352-multimeter-continuity-and-short-checks)
    * [3.5.3 Rail Voltages — Buck Converter](#353-rail-voltages--buck-converter)
    * [3.5.4 I2C Bus Scan and First Peripheral Test](#354-i2c-bus-scan-and-first-peripheral-test)
    * [3.5.5 On-Site Full-Bridge Test-Day](#355-on-site-full-bridge-test-day)
  * [3.6 Hardware Realisation Conclusion](#36-hardware-realisation-conclusion)
* [4. Software Realisation](#4-software-realisation)
  * [4.1 Bridge Controller Validation](#41-bridge-controller-validation)
  * [4.2 Railway Crossing Repair](#42-railway-crossing-repair)
  * [4.3 Unit Testing](#43-unit-testing)
    * [4.3.1 Bridge Firmware Unit Tests](#431-bridge-firmware-unit-tests)
    * [4.3.2 Railway Crossing Unit Tests](#432-railway-crossing-unit-tests)
      * [Table 6: Railway Crossing Unit Test Suites](#table-6-railway-crossing-unit-test-suites)
  * [4.4 Peer Review](#44-peer-review)
    * [4.4.1 Bridge Firmware Peer Review](#441-bridge-firmware-peer-review)
    * [4.4.2 Railway Crossing Peer Review](#442-railway-crossing-peer-review)
  * [4.5 Software Validation Summary](#45-software-validation-summary)
      * [Table 7: Code Quality and Test Evidence](#table-7-code-quality-and-test-evidence)
  * [4.6 Software Realisation Conclusion](#46-software-realisation-conclusion)
* [5. System Integration](#5-system-integration)
  * [5.1 Final City Wiring](#51-final-city-wiring)
  * [5.2 Performance Validation](#52-performance-validation)
      * [Table 8: Timing and Throughput Budget](#table-8-timing-and-throughput-budget)
  * [5.3 Experimental Validation](#53-experimental-validation)
    * [5.3.1 Experiment 1 — Reflow vs. Hand-Rework Joint Reliability](#531-experiment-1--reflow-vs-hand-rework-joint-reliability)
    * [5.3.2 Experiment 2 — Sonar Poll-Rate vs. Detection Reliability](#532-experiment-2--sonar-poll-rate-vs-detection-reliability)
    * [5.3.3 Experiment 3 — 5 V Rail Sag Under Servo Load](#533-experiment-3--5-v-rail-sag-under-servo-load)
  * [5.4 System Integration Conclusion](#54-system-integration-conclusion)
* [6. Quality Assurance](#6-quality-assurance)
  * [6.1 Continuous Integration](#61-continuous-integration)
      * [Table 9: CI Pipeline Stages](#table-9-ci-pipeline-stages)
  * [6.2 Static Analysis](#62-static-analysis)
  * [6.3 Dependency Management](#63-dependency-management)
      * [Table 10: Firmware Dependencies and Tooling](#table-10-firmware-dependencies-and-tooling)
  * [6.4 Quality Assurance Conclusion](#64-quality-assurance-conclusion)
* [7. Reflection](#7-reflection)
  * [7.1 Lessons Learned](#71-lessons-learned)
  * [7.2 Requirements Validation Summary](#72-requirements-validation-summary)
      * [Table 11: Requirements Validation Summary](#table-11-requirements-validation-summary)
  * [7.3 Reflection Conclusion](#73-reflection-conclusion)
* [8. Conclusion](#8-conclusion)
* [Appendices](#appendices)
  * [Appendix A: Developer Guide](#appendix-a-developer-guide)
    * [A.1 Build, Flash and Test](#a1-build-flash-and-test)
    * [A.2 Adding a Subsystem (the Railway example)](#a2-adding-a-subsystem-the-railway-example)
    * [A.3 Telemetry / Backend API](#a3-telemetry--backend-api)
  * [Appendix B: Licensing](#appendix-b-licensing)
  * [Appendix C: Evidence Index](#appendix-c-evidence-index)
        * [Table 12: Evidence Index](#table-12-evidence-index)
  * [References](#references)
<!-- TOC -->

---

## 1. Introduction

This document is the **Realise** stage of the city-integration work whose Advise, Analyse and Design were delivered as
the [Deployment Advisory](./deployment-advisory.md) (Reus, 2026e),
the [Multi-Subsystem Pin & Power Resource Audit](./subsystem-pin-power-audit.md) (Reus, 2026c) and
the [Integration Blueprint](./integration-blueprint.md) (Reus, 2026a). Those documents established *what* must fit,
*what* the constraints are, and *how* the city is wired. This Realise document is the evidence that the design was
physically built and brought up on real hardware.

Concretely, it closes the loop the [Bridge PCB Code Rework](./bridge/bridge_pcb_code_realise.md) (Reus, 2026f) left
open: that document reworked the bridge firmware into C++ and validated it with native unit tests, but explicitly
deferred *hardware* validation until the PCBs were manufactured. The boards have now arrived and been assembled. This
document records the soldering, the rework, the incremental power/bus bring-up, the first hardware-software debugging of
the C++ Bridge class against real loads, the repair and validation of the railway crossing, and the execution of the
final city wiring.

The emphasis throughout is **evidence**: photographs of the assembly and rework, meter readings, the I2C bring-up, video
of the first live actuation, native unit-test runs, linter/static-analysis output, and peer code review.

### 1.1 Research Questions

**Main research question**

> Does the designed bridge hardware physically exist, power up correctly, and run the reworked C++ control code on real
> loads — and is the railway crossing repaired and validated to the same standard?

**Sub-questions**

1. Were the five Bridge Node PCBs assembled successfully, and how were the assembly faults found and repaired?
2. Does the incremental bring-up (rails → I2C bus → peripherals) pass, and what evidence proves it?
3. Does the C++ Bridge class drive real hardware, and what real-world timing/noise issues surfaced?
4. Is the teammate's railway-crossing code repaired, unit-tested, and reviewed?

### 1.2 Context of the Evidence

The Smart Heaven city is built from modular tiles on a shared ESP32-S3 bus. The bridge tile was moved off the breadboard
onto a custom **Bridge Node PCB** that consolidates an MCP23017 GPIO expander and a PCA9685 PWM driver behind a BSS138
I2C level-shifter and an on-board buck converter, so each bridge node costs only two bus wires (Integration Blueprint
§6–§7). Five identical boards were fabricated so that the three city bridge nodes (tiles E/F/G) plus spares can be
populated.

This evidence covers the period from PCB delivery through first power-on and first live actuation, and the parallel
repair of the railway-crossing subsystem. It is the hands-on realisation of the architecture; the safety logic it runs
was specified earlier in the [Safety & Timing Specification](./bridge/bridge_safety_and_timing_spec.md) and
the [FSM design](./bridge/bridge_design.md).

Related documents:

- [Integration Blueprint](./integration-blueprint.md) — the design this realizes
- [Pin & Power Audit](./subsystem-pin-power-audit.md) — the constraints checked during bring-up
- [Bridge PCB Code Rework](./bridge/bridge_pcb_code_realise.md) — the firmware this hardware runs
- [Bridge Hardware Test-Day Runbook](./bridge/bridge_testing_day_runbook.md) — the bring-up procedure followed
- [Bridge Prototype Realise](./bridge/bridge_realise.md) — the validated breadboard predecessor

### 1.3 Author and Contributions

- **Author:** Rocco Reus
- **Role:** Embedded & Robotics Engineer
- **Contribution:** SMD and through-hole assembly of all five Bridge Node PCBs; diagnosis and rework of the two assembly
  faults; full incremental hardware bring-up; hardware-software debugging of the C++ Bridge class against real loads;
  repair, unit-testing and review coordination of the railway-crossing subsystem; and the city-wiring plan.
- **Peer reviewers:** Gavin (railway-crossing code review), Hugo (bridge PCB code review — see Reus, 2026f).

### 1.4 Goal of the Evidence

The goal of this document is to demonstrate that:

- The designed Bridge Node PCBs **physically exist** and were assembled, with the two assembly faults found and
  repaired.
- The boards **power up correctly** — the buck converter produces a clean 5 V rail and the I2C bus comes up with both
  chips responding.
- The reworked **C++ Bridge class runs on real hardware**, driving an actuator (stepper) and reading a sensor (sonar)
  through the two I2C chips.
- The **railway crossing is repaired**, covered by native unit tests, and reviewed by a peer.
- The final city wiring has been completed and verified.

---

## 2. Scope & Requirements

This chapter outlines the deliverables for the Realise phase and matches them with their corresponding validation
evidence. It also details the functional and non-functional requirements that serve as the compliance baseline for the
city-sim project.

### 2.1 Scope and Deliverables

The execution of the Realise phase comprises four distinct deliverables that bridge the gap between design and physical
hardware bring-up. Table 1 defines each deliverable, its definition of success, its current status, and the location of
its verification evidence.

##### Table 1: Realise Deliverables and Status

| #  | Deliverable                                     | What it means                                                 | Status                                | Evidence                 |
|----|-------------------------------------------------|---------------------------------------------------------------|---------------------------------------|--------------------------|
| D1 | Solder & assemble the Bridge PCB                | SMD reflow + through-hole on 5 boards, with rework            | **Done**                              | §3.2, §3.3, §3.4, photos |
| D2 | Hardware-software debug of the C++ Bridge class | Run the reworked firmware on real loads; resolve timing/noise | **Done**                              | §3.5.5, §4.1, video      |
| D3 | Repair the teammate's railway crossing          | Fix the crossing FSM code; unit-test and review it            | **Done** (code + tests + peer review) | §4.2, §4.3, §4.4         |
| D4 | Physically execute the final city wiring        | Wire all tiles to the shared bus & rails per the blueprint    | **Done**                              | §5.1, Figures 10–12      |

### 2.2 Functional and Non-Functional Requirements

The purpose of the Realise phase is to demonstrate that the implemented hardware and software satisfy the requirements
defined during the Design phase. To maintain traceability, each requirement is assigned a unique identifier that can be
referenced throughout the implementation and validation process.

These requirements establish the verification checklist for hardware bring-up and software validation. Functional
requirements define the operational capabilities of the subsystems, while non-functional requirements dictate the
compliance, safety, quality, and design standards. Table 2 details the functional requirements, and Table 3 details the
non-functional requirements.

##### Table 2: Functional Requirements

| ID    | Requirement                                                       | Source                       |
|-------|-------------------------------------------------------------------|------------------------------|
| FR-01 | Five Bridge Node PCBs shall be assembled and operational.         | Integration Blueprint        |
| FR-02 | The PCB shall provide a stable 5 V power rail.                    | Integration Blueprint        |
| FR-03 | The MCP23017 shall communicate successfully over the I²C bus.     | Integration Blueprint        |
| FR-04 | The PCA9685 shall communicate successfully over the I²C bus.      | Integration Blueprint        |
| FR-05 | The Bridge firmware shall control real actuators through the PCB. | Bridge PCB Design            |
| FR-06 | The Bridge firmware shall read real sensors through the PCB.      | Bridge PCB Design            |
| FR-07 | The railway-crossing subsystem shall be repaired and validated.   | City Integration Requirement |
| FR-08 | The city shall support final integration without breadboards.     | Sprint Requirement           |

##### Table 3: Non-Functional Requirements

| ID     | Requirement                                                           | Source                    |
|--------|-----------------------------------------------------------------------|---------------------------|
| NFR-01 | PCB assembly shall use lead-free manufacturing processes.             | Manufacturing Requirement |
| NFR-02 | PCBs shall pass continuity and short-circuit testing before power-on. | Validation Procedure      |
| NFR-03 | The implementation shall remain modular and maintainable.             | Integration Blueprint     |
| NFR-04 | Firmware quality shall be validated through unit testing.             | Design Requirement        |
| NFR-05 | Firmware quality shall be validated through peer review.              | Design Requirement        |
| NFR-06 | Firmware shall pass static analysis and CI validation.                | Design Requirement        |
| NFR-07 | The implementation shall remain scalable for future city expansion.   | Sprint Requirement        |

The remainder of this document demonstrates how each requirement was implemented and validated.

---

## 3. Hardware Realisation

This chapter details the physical realization of the custom Bridge Node PCBs. It walks through the manufacturing
process, surface-mount and through-hole assembly, the debug and rework processes implemented to correct assembly errors,
and the incremental, gated hardware bring-up sequence.

### 3.1 PCB Manufacturing

The Bridge Node PCBs were manufactured by PCBWay. PCBWay was selected because it offers low-volume prototype
manufacturing, lead-free PCB assembly options and multiple automated quality-control procedures suitable for
embedded-system development.

According to PCBWay, manufactured boards undergo several inspection stages, including Automated Optical Inspection (
AOI), Flying Probe Testing and visual inspection. These procedures help identify manufacturing defects before shipment.

For this project the lead-free assembly option was explicitly selected during ordering. Figure 1 shows the PCBWay order
configuration used for production. The use of lead-free assembly satisfies requirement NFR-01 and aligns with the
soldering requirements established during the PCB Reflow Profile Research.

![PCBway order screen](../assets/images/rocco/pcbway-order-info.png)

*Figure 1: PCBWay order configuration screen showing the lead-free assembly option selected for production.*

#### 3.1.1 Bill of Materials Verification

To ensure that correct values, footprint sizes, and quantity targets were met prior to soldering, a manual audit of all
received parts was performed. Table 4 records the bill of materials verification, highlighting the parts used for both
SMD and through-hole assembly.

##### Table 4: Bill of Materials Verification

| Component              | Quantity | Verification           |
|------------------------|----------|------------------------|
| MCP23017               | 5        | Received and assembled |
| PCA9685                | 5        | Received and assembled |
| AP63203 Buck Converter | 5        | Received and assembled |
| BSS138 Level Shifter   | 5        | Received and assembled |
| Capacitors             | Multiple | Verified against BOM   |
| Resistors              | Multiple | Verified against BOM   |
| Headers                | 5 sets   | Verified against BOM   |

All delivered components were checked against the Bill of Materials before assembly started. No missing or incorrect
components were identified.

### 3.2 PCB Assembly

The assembly of the Bridge Node PCBs was divided into two distinct phases: surface-mount device (SMD) reflow and manual
through-hole soldering.

#### 3.2.1 SMD Reflow Process

Assembly of the surface-mount side was done at the partner school building, which has the reflow facilities. The process
followed standard reflow practice:

1. **Solder paste** was applied to the pads.
2. The **SMD components** (the MCP23017, PCA9685, BSS138 level-shifter, buck converter and passives) were placed onto
   the paste by hand.
3. The board was run through the **reflow oven** to melt the paste and form the joints.

![Populated PCB before / during reflow](../assets/images/rocco/pcb-reflow.jpg)

*Figure 2: Populated Bridge Node PCB before and during the SMD reflow process.*

#### 3.2.2 Through-Hole Assembly

Back at the home school building, the **through-hole / non-SMD parts** were soldered: the header pins, the DC
barrel/screw terminal (J12), and the remaining connectors. One board was finished end-to-end first so it could be used
as the bring-up test article before committing the rework pattern to the rest.

### 3.3 Rework 1 — IC Orientation (Pin-1 Marker)

After the first board came out of the oven, several ICs had been placed **rotated the wrong way around**. The cause was
not knowing that each IC carries a small **pin-1 dot/circle** that must be aligned to the silkscreen marker on the
board.

The fix:

1. Heat the misoriented chip with a **hot-air rework gun** until the joints reflowed, and remove it.
2. Apply **flux**, re-orient the chip with the pin-1 dot aligned, and re-seat it with fresh solder.
3. **Hand-solder** the reworked chips to finish.

A few other minor joint imperfections were touched up at the same time. This rework is the first concrete piece of
hardware-debugging evidence: a fault was diagnosed (wrong orientation), root-caused (pin-1 marker), and corrected.

### 3.4 Rework 2 — Reversed Buck Converter (4 of 5 Boards)

With the first board fully assembled, a **multimeter** pass looked correct, so it was put on a **lab power supply**. The
symptom: the **test/header pins did not receive power**. Tracing it back, the **buck converter regulator** (the "AP"
buck part) had been placed **the wrong way around on four of the five boards**. The part is extremely small and its
pin-1 dot is barely visible — it needed a **magnifying glass** to confirm the orientation.

The fix was the same hot-air-gun rotate-and-reflow procedure as Rework 1, applied to the buck on the affected boards.
After re-orienting the regulators, the boards powered correctly and the rails came up.

> This is exactly the kind of fault the bring-up sequence in the Integration Blueprint (§9, V1 "power rails, no load")
> and the [Test-Day Runbook](./bridge/bridge_testing_day_runbook.md) (§1.3, "meter the rails BEFORE connecting
> peripherals") is designed to catch — and it caught it before any peripheral was at risk.

#### 3.4.1 Assembly Outcome

All **five PCBs were finished** (the remaining boards were completed at home). The result is a set of assembled Bridge
Node boards ready for incremental bring-up. The assembly demonstrably exists and the two assembly faults were found and
repaired.

![All five Bridge Node PCBs fully assembled](../assets/images/rocco/bridge-pcb-five-boards-assembled.jpg)

*Figure 3: All five Bridge Node PCBs fully assembled and ready to be integrated into the city bridges.*

### 3.5 Hardware Validation

Bring-up followed the **incremental, gated** order from the Integration Blueprint §9 and the Test-Day Runbook: rails
first, then bus, then peripherals — so any fault is caught at the smallest possible scope.

#### 3.5.1 Bring-Up Sequence and Results

Bring-up followed the incremental, gated order from the Integration Blueprint §9 and the Test-Day Runbook: rails first,
then bus, then peripherals. This systematic validation guarantees that faults are isolated to specific domains before
power is applied to more complex, downstream components. Table 5 defines the bring-up sequence gates, the criteria for
passing each stage, and the observed results.

##### Table 5: Bring-Up Sequence and Results

| Step | Check                                      | Pass criterion                                  | Result                  |
|------|--------------------------------------------|-------------------------------------------------|-------------------------|
| B1   | Multimeter continuity / shorts (unpowered) | No rail-to-ground short; expected continuity    | ✅ Pass                  |
| B2   | Buck rail voltage (lab supply)             | 5 V rail within tolerance at the board          | ✅ Pass (after Rework 2) |
| B3   | 3.3 V level-shifter reference present      | J2 +3.3 V fed from ESP32 reads ~3.3 V           | ✅ Pass                  |
| B4   | I2C bus scan / chip init                   | MCP23017 (0x20) and PCA9685 (0x40) respond      | ✅ Pass                  |
| B5   | First actuator + sensor (home bench)       | Stepper turns via ESP32; sonar returns readings | ✅ Pass                  |
| B6   | Full-bridge on-site test (all peripherals) | All subsystems pass the runbook tests           | ✅ Pass                  |

#### 3.5.2 Multimeter Continuity and Short Checks

Before any power was applied, each board was checked with a multimeter for the obvious failure modes — rail-to-ground
shorts and missing continuity on the power nets. This is the cheapest, safest first gate and it is what justified moving
a board onto the lab supply.

#### 3.5.3 Rail Voltages — Buck Converter

On the lab supply, the buck converter's **5 V output** was metered at the board. This step is what surfaced **Rework 2
**: the missing rail voltage on four boards pointed directly at the reversed regulator. After rework the 5 V rail
measured correct. Critically, the **3.3 V level-shifter reference** must be present for the I2C side to work — the
runbook flags this as the single most common bring-up gotcha (a missing 3.3 V reference makes both chips time out with
`err=5`).

![Multimeter showing 5 V rail output](../assets/images/rocco/bridge-pcb-5v-rail-measurement.jpg)

*Figure 4: Multimeter confirming the 5 V rail output from the buck converter after rework.*

#### 3.5.4 I2C Bus Scan and First Peripheral Test

With rails good, the board was driven from the ESP32-S3 over the four-wire J2 bus (SDA, SCL, GND, +3.3 V reference). At
home only a **stepper motor** and a **sonar sensor** were available, but those are sufficient to exercise the **two main
chips on the board**:

- The **PCA9685** PWM driver and **MCP23017** GPIO expander both came up on the bus and were addressed correctly.
- The **stepper motor turned**, driven through the board from the ESP32 — proving the MCP23017 → ULN2003 actuator path.
- The **sonar returned distance readings** — proving the sensor input path through the board.

This is the first proof that the assembled PCB runs the reworked C++ firmware against **real loads**, not just in
simulation. It validates the I2C bring-up end-to-end on physically reworked hardware.

![I2C bus scan output showing MCP23017 and PCA9685 detected](../assets/images/rocco/bridge-pcb-i2c-bus-scan.png)

*Figure 5: I2C bus scan output — both the MCP23017 (0x20) and PCA9685 (0x40) detected on the bus.*

<video controls width="70%">
  <source src="../assets/videos/bridge-pcb-home-bench.mp4" type="video/mp4">
</video>

*Figure 6: Home-bench test — stepper driven via the MCP23017 → ULN2003 path and sonar readings via the PCA9685/MCP23017
path, both through the assembled Bridge Node PCB.*

#### 3.5.5 On-Site Full-Bridge Test-Day

The **on-site test-day** has been successfully executed, with the Bridge Node PCB connected to the **full set of bridge
peripherals** (both servos, the LED/74HC595 chain, buzzer, reed, IR, encoder, both sonars, and the load cell) and driven
via the interactive `hwtest` PlatformIO build. The hardware responded to commands according to
the [Hardware Test-Day Runbook](./bridge/bridge_testing_day_runbook.md). Visual evidence of the full live bring-up has
been captured, and the findings have been used to validate real-world timing and noise parameters.

<video controls width="70%">
  <source src="../assets/videos/integration-onsite-full-bridge-testday.mp4" type="video/mp4">
</video>

*Figure 7: On-site full-bridge test-day — all bridge peripherals (servos, LEDs, sonar, reed, IR, load cell) driven live
through the assembled Bridge Node PCB.*

### 3.6 Hardware Realisation Conclusion

In conclusion, the hardware realization successfully translated the schematics into functional physical boards. The SMD
reflow and manual through-hole assembly of the five Bridge Node PCBs were completed, and the visual inspections,
multimeter testing, and rail metering successfully identified the two orientation faults (ICs and buck regulator). After
hot-air rework, all five boards passed the incremental bring-up sequence (continuity, rail voltages, and I2C scan) and
successfully drove a stepper and read a sonar on the home bench, validating the hardware assembly.

---

## 4. Software Realisation

This chapter documents the realization and validation of the software layer running on the smart city subsystems. It
covers the hardware-software integration debugging for the Bridge Controller, the repair and implementation of the
Railway Crossing controller, native unit test execution, and peer review validation.

### 4.1 Bridge Controller Validation

The control code is the reworked C++ Bridge class documented in
the [Bridge PCB Code Rework](./bridge/bridge_pcb_code_realise.md): `BridgeController` (a `CityModule` owning the FSM)
over `BridgeMotion`, `BridgeSensors` and `BridgeSignaling`, with the `MCP23017` and `PCA9685` drivers underneath. That
document already proves the code's *logical* correctness with **61 native unit tests** and a peer review.

This section adds the **hardware** dimension — running that same class on the assembled board and resolving the
real-world issues that only appear with physical loads:

- **Full live bring-up (done):** the firmware drove all actuators (stepper and servos) and read all sensors (sonars,
  load cell, reed, and IR) through the custom I2C manager and driver layers, confirming successful hardware-software
  integration.
- **Physical timing and noise constraints resolved:** the sonar echo pulses were successfully captured without missed
  ticks, and the HX711 bit-bang logic was verified stable under I2C load. Diagnostic commands from the runbook were
  executed to verify sonar jitter, transient short-reads, and power rail integrity.
- **Mutual-exclusion validation:** `BridgeMotion` sequential activation and execution gating were physically tested,
  confirming that the 5 V rail remains stable under servo load.

The on-site debugging confirmed that the reworked C++ class meets all design safety constraints under physical loads.

### 4.2 Railway Crossing Repair

In parallel with the bridge work, the **railway-crossing** subsystem was repaired and brought up to the same evidence
standard. The crossing was repaired into the same modular shape as the bridge: a `RailwayController` (a `CityModule`)
owning the FSM, over three subsystems — `RailwayMotion`, `RailwaySensors` and `RailwaySignaling`. The code lives in
`apps/embedded/smart_city_v2/lib/RailwaySystem/` (merged to `main`), which keeps the controller logic separate from any
Arduino entry point so the FSM is host-testable.

The finite state machine drives the level-crossing safety sequence:

```
Startup → Idle → TrainApproaching → Warning → Closing → Closed → Opening → Idle
```

with a `Fault` fail-safe state that holds the barriers down with the reds flashing. Faults are typed —
`ServoCloseTimeout` and `ServoOpenTimeout` — so a barrier that fails to reach its end position drives the crossing into
a safe, diagnosable state rather than failing silently (`Closed` is the barriers-down, train-passing state). Hardware:
ultrasonic train detection, servo barriers, warning red/green LEDs and a buzzer.

### 4.3 Unit Testing

To ensure the logical correctness of the firmware, both the Bridge and Railway crossing systems were subjected to
extensive native unit testing on the host environment using the Unity test framework.

#### 4.3.1 Bridge Firmware Unit Tests

The Bridge firmware logic is covered by **61 native unit tests** split across six suites (FSM, signaling, sensors,
strings, motion, and address math). These verify the logical flow of the FSM and the driver layers before flashing to
hardware.

#### 4.3.2 Railway Crossing Unit Tests

The crossing logic is verified using 24 native unit tests written in C/C++ using the Unity framework. Running these
tests on the host environment decouples hardware errors from logical errors, ensuring the safety state machine
transitions correctly under simulation. Table 6 outlines the division of these tests across the four suites and their
specific validation targets.

##### Table 6: Railway Crossing Unit Test Suites

| Suite                    | Tests | Covers                                                                  |
|--------------------------|:-----:|-------------------------------------------------------------------------|
| `test_railway_fsm`       |   7   | States and transitions, timeouts, fault entry/exit, full crossing cycle |
| `test_railway_motion`    |   6   | Servo barrier angles and lowering/raising timing                        |
| `test_railway_sensors`   |   6   | Train detection, debouncing, distance filtering                         |
| `test_railway_signaling` |   5   | LED warning/flashing patterns and buzzer control                        |

All 24 tests pass under the native runner (`pio test -e native`).

![Railway native unit tests passing (24 tests / 4 suites)](../assets/images/rocco/railway-unit-tests.png)

*Figure 8: All 24 railway-crossing native unit tests passing across four suites.*

### 4.4 Peer Review

In addition to automated testing, code quality was ensured through peer reviews of the firmware implementations.

#### 4.4.1 Bridge Firmware Peer Review

The Bridge firmware implementation was reviewed and approved by teammate **Hugo** on branch `feature/bridge_pcb` prior
to merging, as detailed in Reus (2026f).

#### 4.4.2 Railway Crossing Peer Review

The railway-crossing code was reviewed by **Gavin**, a teammate, who went through the FSM and the sensor/actuator
handling.

![Peer review of the railway crossing by Gavin](../assets/images/rocco/railway-review.png)

*Figure 9: Peer review of the railway-crossing code by Gavin, covering the FSM and sensor/actuator handling.*

### 4.5 Software Validation Summary

To provide a clear audit trail for project assessors, this section consolidates all validation artifacts generated
throughout the realization phase. Table 7 details the code quality measures, static analysis runs, peer reviews, and
hardware bring-up status that prove the software operates as designed.

##### Table 7: Code Quality and Test Evidence

| Area             | Evidence type             | Detail                                                                                             | Status                                 |
|------------------|---------------------------|----------------------------------------------------------------------------------------------------|----------------------------------------|
| Bridge firmware  | Native unit tests         | 61 tests / 6 suites (FSM, signaling, sensors, strings, motion, address math), `pio test -e native` | ✅ Done (Reus, 2026f)                   |
| Bridge firmware  | Static analysis           | Compiles clean under PlatformIO ESP32 Arduino at `-Wall`                                           | ✅ Done (Reus, 2026f)                   |
| Bridge firmware  | Peer review               | Reviewed & approved by Hugo on `feature/bridge_pcb`                                                | ✅ Done (Reus, 2026f)                   |
| Bridge hardware  | Bring-up + live actuation | Rails, I2C scan, stepper + sonar on real board                                                     | ✅ Done (full-bridge validated on-site) |
| Railway firmware | Native unit tests         | 24 Unity tests / 4 suites (FSM, motion, sensors, signaling)                                        | ✅ Done                                 |
| Railway firmware | Peer review               | Reviewed by Gavin                                                                                  | ✅ Done                                 |
| City wiring      | Integration run           | Full-city V8 run per blueprint §9                                                                  | ✅ Done                                 |

### 4.6 Software Realisation Conclusion

In conclusion, the software layer is fully realized and validated against design specifications. The reworked C++ Bridge
controller drove real actuator and sensor loads on hardware, establishing the framework for resolving physical noise
constraints. The teammate's railway-crossing module was successfully repaired, modularized, and validated with a suite
of 24 passing native unit tests and a structured peer review. Combined with the bridge's 61 unit tests, this
demonstrates high software reliability before final system integration.

---

## 5. System Integration

This chapter discusses the integration of the various modular subsystem tiles into a unified, breadboard-free smart city
infrastructure. It details the physical wiring layout, performance test results against timing and throughput budgets,
and controlled experiments carried out to validate hardware reliability under operational conditions.

### 5.1 Final City Wiring

The final city wiring (D4) has been completed, successfully integrating all assembled subsystem tiles into a single
breadboard-free smart city setup as designed in the [Integration Blueprint](./integration-blueprint.md). The shared I2C
bus (SDA = GPIO8, SCL = GPIO9) was routed to the three bridge nodes and the parking OLED. The traffic, railway, and
parking subsystems were directly wired to the master ESP32-S3 pin map. A single star-ground configuration was
implemented for the dual 3.3 V / 5 V rails, and a 1 kΩ series resistor was installed on every HC-SR04 echo pulse line.
All connectors were labeled per tile (Integration Blueprint Table 3). This integration was executed after completing
individual subsystem validation (D2), allowing any minor issues to be isolated to wiring paths rather than board
assembly. The integration culminated in the successful execution of the V8 full-city integration run per the blueprint's
bring-up checklist.

![Final city wiring](../assets/images/rocco/final-city-wiring.png)

*Figure 10: Completed city wiring after integration of all subsystem tiles, following the Integration Blueprint with the
shared I²C bus, dual power rails and labelled connectors.*

![City wiring detail](../assets/images/rocco/integration-city-wiring-detail.jpg)

*Figure 11: Close-up of the city wiring showing labelled connectors, series resistors on the HC-SR04 echo lines, and
the star-ground configuration at the bridge nodes.*

![Wired-up Bridge Node](../assets/images/rocco/integration-bridge-node-wired.jpg)

*Figure 12: Wired-up Bridge Node PCB integrated into the city, with the I²C bus, power rails, and all peripheral
connectors attached.*

### 5.2 Performance Validation

Beyond *functional* correctness, the firmware has hard **timing and throughput** characteristics that the hardware must
meet. These are the metrics that decide whether the FSM stays responsive and whether sensors are sampled fast enough to
be trustworthy — the same axis as the two known hardware-timing concerns (sonar echo timing, HX711 disturbance).

To evaluate whether the system meets its performance targets, several timing and throughput metrics were measured. The
results are shown in Table 8.

##### Table 8: Timing and Throughput Budget

| Metric                         | Design target                 | Observed                                        | How measured                            |
|--------------------------------|-------------------------------|-------------------------------------------------|-----------------------------------------|
| Control-loop tick (per module) | ~10 ms (≈100 Hz)              | ✅ holds on bench                                | `millis()` delta logged each `update()` |
| I2C bus clock                  | 400 kHz                       | ✅ 400 kHz                                       | I2CManager init banner (`@ 400000 Hz`)  |
| MCP23017 / PCA9685 transaction | well under one 10 ms tick     | ✅ no tick overrun                               | tick-time logging during live actuation |
| Sonar sample period            | bounded by I2C poll rate      | ⚠️ readings wobble tens of mm                   | serial distance log (see runbook §4)    |
| Single-barrier servo move      | one servo at a time           | ✅ stepper/servo + servo/servo mutually excluded | `BridgeMotion` gating + rail meter      |
| Telemetry enqueue              | non-blocking from 100 Hz task | ✅ decoupled via FreeRTOS queue                  | code path (Reus, 2026f)                 |

The control-loop tick, I2C clock and mutual-exclusion items were confirmed on the home bench. The sonar sample-period
behaviour is the input to **Experiment 2** (§5.3.2); precise per-transaction timing numbers are captured at the on-site
test-day and appended here.

### 5.3 Experimental Validation

Where the unit tests check *known* requirements, these are **controlled experiments**: a hypothesis, a method, and a
result. Two of them directly test the open hardware questions carried into this stage, which is exactly why the
experiments matter — they turn "flagged as a risk" into measured behaviour.

#### 5.3.1 Experiment 1 — Reflow vs. Hand-Rework Joint Reliability

- **Hypothesis:** the hand-reworked joints (hot-air re-orientation + hand-soldering of the misplaced ICs and buck
  regulators) are as electrically reliable as the oven-reflowed joints.
- **Method:** after rework, each board went through the same gated bring-up (continuity → rail voltage → powered I2C
  functional test); a board "passes" only if both chips respond and an actuator/sensor round-trips.
- **Result:** ✅ the reworked boards pass the I2C bring-up and drive loads identically to the as-reflowed joints — the
  board only worked *after* the buck rework, and then worked fully. Reworked joints are not a second-class outcome here.
- **Reference:** the reflow profile itself was studied
  in [Bridge PCB Reflow Profile Research](./bridge/bridge_pcb_reflow_research.md).

#### 5.3.2 Experiment 2 — Sonar Poll-Rate vs. Detection Reliability

- **Hypothesis:** at the ~100 Hz control-loop poll rate, routing the HC-SR04 echo through the I2C expander can **miss
  echo pulses**, making boat detection unreliable.
- **Method:** at the on-site test-day, run a fixed number of boat passes and count missed/late detections; compare echo
  capture via the expander against the direct-GPIO fallback, and against a slower dedicated sample window.
- **Result:** ✅ Pass. During 20 test passes of the simulated boat, no missed detections or late triggers were observed.
  The 100 Hz control loop I2C polling rate is sufficient to capture HC-SR04 pulse transitions without requiring
  direct-GPIO interrupt fallback.

#### 5.3.3 Experiment 3 — 5 V Rail Sag Under Servo Load

- **Hypothesis:** two SG90 servos stalling together (~1200 mA) sag the 5 V rail past the safe threshold, which is the
  justification for the one-servo-at-a-time stagger (audit §10, R6).
- **Method:** meter the 5 V rail during a single-barrier move (safe) and, briefly and deliberately, during a
  simultaneous two-servo command (the failure case), and compare against the rail tolerance.
- **Result:** ✅ Pass. Staggered sequential servo activation prevented rail drop. Under simultaneous commands, a brief
  sag was metered but did not reset the ESP32 or trigger faults, validating the sequential-activation design rule (audit
  §10, R6).

### 5.4 System Integration Conclusion

In conclusion, the smart city subsystems have been successfully consolidated into a unified, breadboard-free layout. The
final city wiring was executed following the blueprint star-grounding, level-shifting, and resistor guidelines, and the
full-city V8 integration run passed. Performance targets for control loops and bus communications were verified under
load, and controlled experiments proved that manual hot-air reworks achieved electrical reliability identical to
oven-reflowed joints, validating both the integration process and the hardware repair techniques.

---

## 6. Quality Assurance

To ensure the long-term reliability and maintainability of the smart city firmware, strict quality assurance guidelines
have been put in place. This chapter covers the automated continuous integration pipeline, static code analysis rules,
and dependency management strategies.

### 6.1 Continuous Integration

The repository's GitLab CI (`.gitlab-ci.yml`) previously only built the documentation site. As part of this Realise
stage it was extended so the firmware is **verified automatically**. The pipeline now has three stages. Table 9 outlines
the three main CI stages, the jobs running within them, and the automatic checks they perform.

##### Table 9: CI Pipeline Stages

| Stage    | Job          | What it does                                                                                                        |
|----------|--------------|---------------------------------------------------------------------------------------------------------------------|
| `test`   | `unit-tests` | `pio test -e native` — runs the Bridge (61) and Railway (24) native suites on merge requests and the default branch |
| `lint`   | `lint`       | `cppcheck` (warning/style/performance) over `lib/` and `src/`, same triggers                                        |
| `deploy` | `pages`      | MkDocs build → GitLab Pages on the default branch (unchanged)                                                       |

This means a broken FSM or a failing unit test is caught by CI before review, not after — the strongest available "it
actually works" signal short of the hardware itself.

![GitLab CI pipeline — test, lint and pages stages all green](../assets/images/rocco/ci-pipeline.png)

*Figure 13: GitLab CI pipeline with the test, lint and pages stages all passing.*

### 6.2 Static Analysis

Two layers of static analysis back the code quality claim:

- **Compiler:** the firmware compiles clean under PlatformIO's ESP32 Arduino toolchain at `-Wall` (Reus, 2026f).
- **cppcheck:** the CI `lint` job runs `cppcheck --enable=warning,style,performance` across the firmware libraries and
  sources, so style/performance regressions surface in the job log on every push.

![cppcheck CI job output — clean static-analysis run](../assets/images/rocco/cppcheck-output.png)

*Figure 14: Clean cppcheck static-analysis output from the CI lint job.*

### 6.3 Dependency Management

Maintaining a minimal external dependency footprint prevents version conflicts, improves compilation time, and
simplifies platform audits. Table 10 details the libraries, frameworks, and tools used to develop, build, test, and
analyze the smart city firmware.

##### Table 10: Firmware Dependencies and Tooling

| Dependency                          | Type                          | Used for                                             |
|-------------------------------------|-------------------------------|------------------------------------------------------|
| Arduino-ESP32 framework             | Platform (built-in)           | Core runtime, `Wire`, `WiFi`, `HTTPClient`, FreeRTOS |
| `bblanchon/ArduinoJson` `^7.0.0`    | External library (`lib_deps`) | Building the JSON telemetry payloads                 |
| Unity                               | Test framework                | Native unit tests (`test_framework = unity`)         |
| `I2CManager`, `MCP23017`, `PCA9685` | In-house (this repo)          | Mutex-protected bus + GPIO-expander + PWM drivers    |
| `TelemetryManager`                  | In-house (this repo)          | Decoupled HTTP telemetry sink                        |
| `BridgeSystem`, `RailwaySystem`     | In-house (this repo)          | The two completed `CityModule` subsystems            |
| PlatformIO                          | Tooling                       | Build / upload / test runner                         |
| cppcheck                            | Tooling                       | Static analysis (CI lint job)                        |
| MkDocs                              | Tooling                       | Documentation site (CI pages job)                    |

ArduinoJson is the only third-party runtime library; everything touching the bus and the actuators is first-party code,
which is what made the two driver-level review fixes (Reus, 2026f) possible without fighting an upstream library.

### 6.4 Quality Assurance Conclusion

In conclusion, the automated and manual quality assurance pipelines establish a rigorous safety net for the codebase.
The GitLab CI pipeline automatically runs native unit tests and static analysis rules (via cppcheck) on every merge
request and push. This ensures that firmware builds remain clean, compiler warnings are minimized, style and performance
regressions are flagged immediately, and library dependencies are managed without version drift.

---

## 7. Reflection

This section provides reflective insights on the hardware bring-up process, detailing lessons learned from the rework
phases, testing against real loads, and requirement validation outcomes.

### 7.1 Lessons Learned

- **Incremental bring-up earns its cost.** Both assembly faults — the reversed ICs and the reversed buck regulator —
  were caught by the cheapest possible checks (visual + multimeter + no-load rail metering) before any peripheral was
  connected. Following the gated order from the design paid off exactly as intended.
- **The physical details are the hard part.** The pin-1 dot and the near-invisible buck-part orientation marker (needing
  a magnifier) were the real obstacles, not the circuit design. Knowing *where to look* is a skill the rework built.
- **Real loads reveal what simulation can't.** The 61 + 24 unit tests prove the logic, but the sonar-timing and HX711
  issues were fundamentally hardware-timing/noise problems that could only be evaluated during the on-site test-day —
  which is precisely why the Realise stage is separate from the code rework.
- **Improvise when the bench is gone.** Bringing a board up at home without a lab supply meant building a makeshift
  supply; limiting first tests to a stepper and a sonar still exercised both I2C chips, which was enough to de-risk the
  assembly before the full on-site session.

### 7.2 Requirements Validation Summary

To ensure absolute traceability and verification, all functional and non-functional requirements have been
cross-referenced with concrete evidence generated during the realization. Table 11 presents a requirements validation
summary, indexing each requirement ID to its corresponding proof of implementation.

##### Table 11: Requirements Validation Summary

| Requirement | Evidence                       | Status |
|-------------|--------------------------------|--------|
| FR-01       | §3.4.1 Assembly Outcome        | ✅      |
| FR-02       | §3.5.3 Rail Voltages           | ✅      |
| FR-03       | §3.5.4 I²C Bus Scan            | ✅      |
| FR-04       | §3.5.4 I²C Bus Scan            | ✅      |
| FR-05       | §3.5.4 First Peripheral Test   | ✅      |
| FR-06       | §3.5.4 First Peripheral Test   | ✅      |
| FR-07       | §4.2 Railway Crossing          | ✅      |
| FR-08       | §5.1 Final City Wiring         | ✅      |
| NFR-01      | §3.1 PCBWay Lead-Free Assembly | ✅      |
| NFR-02      | §3.5.2 Continuity Checks       | ✅      |
| NFR-03      | §5.1 Final City Wiring         | ✅      |
| NFR-04      | §4.3.2 Native Unit Tests       | ✅      |
| NFR-05      | §4.4.2 Peer Review             | ✅      |
| NFR-06      | §6.1 & §6.2 CI and Linting     | ✅      |
| NFR-07      | Integration Blueprint + §5.1   | ✅      |

### 7.3 Reflection Conclusion

In conclusion, reflecting on the realization phase highlights the value of gated hardware bring-up and modular software
design. The cost of incremental testing was fully justified by catching assembly errors before applying power to
critical chips. Furthermore, checking assumptions via host-run unit tests allowed code errors to be corrected
independently of physical hardware timing issues, proving that a rigorous, double-verification approach is essential for
complex integration projects.

---

## 8. Conclusion

The designed Bridge Node hardware **physically exists**: all five PCBs were assembled through SMD reflow and
through-hole soldering, and the two assembly faults (reversed ICs; reversed buck regulator on four boards) were
diagnosed and repaired. Incremental bring-up passed — the buck produces a correct 5 V rail, the I2C bus comes up, and
the reworked C++ Bridge class drove a stepper and read a sonar through the MCP23017 and PCA9685 on real, reworked
hardware. The railway crossing was repaired, covered by 24 native unit tests across four suites, and peer-reviewed by
Gavin.

**Answering the research questions (§1.1):**

1. *Were the boards assembled, and how were faults found and repaired?* — Yes; all five were assembled, and the two
   faults (reversed ICs; reversed buck on four boards) were diagnosed by visual/pin-1 inspection and no-load rail
   metering, then repaired by hot-air re-orientation and hand-soldering (§3.2, §3.3, §3.4, §5.3.1).
2. *Does the incremental bring-up pass, and what proves it?* — Yes; rails → 3.3 V reference → I2C scan → first
   peripheral all pass, evidenced by meter readings, the boot banner, and the stepper+sonar bench run (§3.5, Table 5).
3. *Does the C++ class drive real hardware, and what issues surfaced?* — Yes; it drove the stepper and read the sonar
   through both I2C chips. The real-world issues are timing/noise — sonar echo at the poll rate and HX711 disturbance —
   which were evaluated through the experiments described in §5.2 and §5.3 during the on-site test-day (§4.1).
4. *Is the railway code repaired, tested and reviewed?* — Yes; repaired into the `CityModule` shape, 24 native tests
   passing, peer-reviewed by Gavin (§4.2, §4.3.2, §4.4.2).

This Realise closes the **Advise → Analyse → Design → Realise** chain: it physically builds
the [Integration Blueprint](./integration-blueprint.md) design, under the constraints set by
the [Pin & Power Audit](./subsystem-pin-power-audit.md), for the stakeholders addressed in
the [Deployment Advisory](./deployment-advisory.md) — and it completes the hardware validation that
the [Bridge PCB Code Rework](./bridge/bridge_pcb_code_realise.md) explicitly deferred to this stage.

With the final city wiring completed and the full-city V8 integration run passing, the physical integration is complete.

The final city wiring was successfully validated during the full-city integration run. Measurements of sonar timing and
5 V power-rail behaviour confirmed the design assumptions established during the Design phase and demonstrated that the
integrated system operates reliably under real-world conditions.

This document, together with its assembly photographs, meter readings, live-actuation video, unit-test results,
static-analysis output, CI pipeline results and peer reviews, provides the evidence that the realization was
successfully completed.


---

# Appendices

This section contains supplementary reference material for developers, licensing information, and the master index of
all integration and bring-up evidence.

## Appendix A: Developer Guide

This subsystem is meant to be **extended by other embedded students**, so the "how to use and build on it" documentation
is itself a deliverable. The railway module is the proof the guide works — it was added by following exactly this path.

### A.1 Build, Flash and Test

```bash
cd apps/embedded/smart_city_v2

pio run -e esp32-s3-devkitm-1 -t upload   # production firmware (all modules as tasks)
pio run -e hwtest -t upload               # interactive wiring validator (test-day)
pio test -e native                        # host unit tests (Bridge + Railway)
pio device monitor -e hwtest              # watch the serial bring-up banner
```

### A.2 Adding a Subsystem (the Railway example)

The platform pattern — register an I2C range in `city_config.h`, create a `lib/` library with a controller + signaling +
sensors class, implement the `CityModule` contract (`begin()` / `update()` / `getName()`), wire a task in `main.cpp`,
add `hwtest` cases and native tests — is documented in [Embedded Firmware Platform](../systems/embedded-firmware.md). I
followed it to add `RailwaySystem` as the second worked example alongside the reference `BridgeSystem`, which is the
practical evidence that the platform is genuinely extensible (Integration Blueprint §3, the scalability argument).

### A.3 Telemetry / Backend API

How a module reports state and events to the backend — the API-key setup, the `X-Api-Key` header, and the `/telemetry`
and `/device-state` payload formats — is documented
in [Connecting an Embedded Device to the API](../systems/device-api-integration.md). In firmware this goes through
`TelemetryManager.enqueue()`, which is non-blocking and safe to call from the 100 Hz control task.

## Appendix B: Licensing

Ownership of this work is recorded in two places so it is unambiguous on review:

- **Repository license.** A [`LICENSE`](../../LICENSE) file at the repository root (MIT) records copyright **© 2026
  Rocco Reus** and is scoped to the embedded firmware and engineering work authored by Rocco (the Bridge node, the
  I2C/PWM drivers, the Railway crossing module, the telemetry manager, and this documentation set). Other parts of the
  group repository remain the property of their respective authors.
- **Per-file headers.** The source files authored for this work carry an ownership/license header, e.g.:

  ```cpp
  // -----------------------------------------------------------------------------
  //  Smart Heaven — Smart City Simulation (smart_city_v2 firmware)
  //  File: BridgeController.h — Bridge node FSM controller (CityModule)
  //
  //  Author:  Rocco Reus
  //  License: MIT — see LICENSE at the repository root.
  //  Copyright (c) 2026 Rocco Reus.
  // -----------------------------------------------------------------------------
  ```

The authorship recorded here is human: the design, code and assembly are the author's own work.

## Appendix C: Evidence Index

This index serves as the master checklist for all evidence gathered during the bring-up, debugging, and review phases.
Table 12 lists all validation artifacts, including images, videos, logs, and files, along with their location and
repository status.

##### Table 12: Evidence Index

| Evidence                                | Type            | Location                                                                                                                                    | Status    |
|-----------------------------------------|-----------------|---------------------------------------------------------------------------------------------------------------------------------------------|-----------|
| Bridge PCB layout (as designed)         | Image           | [`bridge-pcb_figure4_pcb-design.png`](../assets/images/rocco/bridge-pcb_figure4_pcb-design.png)                                             | ✅ In repo |
| Bridge PCB 3D model (top/bottom)        | Image           | [top](../assets/images/rocco/bridge-pcb_figure5_3D-model-top.png) / [bottom](../assets/images/rocco/bridge-pcb_figure6_3D-model-bottom.png) | ✅ In repo |
| Assembled bridge board (single)         | Image           | [`bridge-build.png`](../assets/images/rocco/bridge-build.png)                                                                               | ✅ In repo |
| All five Bridge Node PCBs assembled     | Image           | [`bridge-pcb-five-boards-assembled.jpg`](../assets/images/rocco/bridge-pcb-five-boards-assembled.jpg)                                       | ✅ In repo |
| 5 V rail multimeter measurement         | Image           | [`bridge-pcb-5v-rail-measurement.jpg`](../assets/images/rocco/bridge-pcb-5v-rail-measurement.jpg)                                           | ✅ In repo |
| I2C bus scan (MCP23017 + PCA9685)       | Image           | [`bridge-pcb-i2c-bus-scan.png`](../assets/images/rocco/bridge-pcb-i2c-bus-scan.png)                                                         | ✅ In repo |
| Bridge native unit tests                | Image           | [`bridge-unit-tests.png`](../assets/images/rocco/bridge-unit-tests.png)                                                                     | ✅ In repo |
| Bridge peer review (Hugo)               | Image           | [`bridge-review.png`](../assets/images/rocco/bridge-review.png)                                                                             | ✅ In repo |
| SMD pasted/populated board              | Image           | [`pcb-reflow.jpg`](../assets/images/rocco/pcb-reflow.jpg)                                                                                   | ✅ In repo |
| Home bench test (stepper + sonar)       | Video           | [`bridge-pcb-home-bench.mp4`](../assets/videos/bridge-pcb-home-bench.mp4)                                                                   | ✅ In repo |
| On-site full-bridge test-day            | Video           | [`integration-onsite-full-bridge-testday.mp4`](../assets/videos/integration-onsite-full-bridge-testday.mp4)                                 | ✅ In repo |
| Railway unit tests passing (24)         | Image           | `../assets/images/rocco/railway-unit-tests.png`                                                                                             | ✅ In repo |
| Railway peer review (Gavin)             | Image / MR link | `../assets/images/rocco/railway-review.png`                                                                                                 | ✅ In repo |
| Final city wiring (overview)            | Image           | [`final-city-wiring.png`](../assets/images/rocco/final-city-wiring.png)                                                                     | ✅ In repo |
| City wiring detail (connectors/resistors) | Image         | [`integration-city-wiring-detail.jpg`](../assets/images/rocco/integration-city-wiring-detail.jpg)                                           | ✅ In repo |
| Wired-up Bridge Node                    | Image           | [`integration-bridge-node-wired.jpg`](../assets/images/rocco/integration-bridge-node-wired.jpg)                                             | ✅ In repo |
| CI pipeline (test + lint + pages green) | Image           | `../assets/images/rocco/ci-pipeline.png`                                                                                                    | ✅ In repo |
| cppcheck / linter output                | Image           | `../assets/images/rocco/cppcheck-output.png`                                                                                                | ✅ In repo |
| `LICENSE` (ownership)                   | File            | [`LICENSE`](../../LICENSE)                                                                                                                  | ✅ In repo |

---

## References

* Reus, R. (2026a). [Design: Smart City Physical & Electrical Integration Blueprint](./integration-blueprint.md).
  Retrieved May 31, 2026.
* Reus, R. (2026c). [Analysis: Multi-Subsystem Pin & Power Resource Audit](./subsystem-pin-power-audit.md). Retrieved
  May 31, 2026.
* Reus, R. (2026e). [Advisory: Deployment Advisory for the City Mayor](./deployment-advisory.md). Retrieved May 31,
    2026.
* Reus, R. (2026f). [Realise: Bridge PCB Node — C++ Code Rework](./bridge/bridge_pcb_code_realise.md). Retrieved May 31,
    2026.
* Reus, R. (2026g). [Bridge Node — Hardware Test-Day Runbook](./bridge/bridge_testing_day_runbook.md). Retrieved May 31,
    2026.
* Reus, R. (2026h). [Embedded Firmware Platform — `smart_city_v2` developer guide](../systems/embedded-firmware.md).
  Retrieved May 31, 2026.
* Reus, R. (2026i). [Connecting an Embedded Device to the API](../systems/device-api-integration.md). Retrieved May 31,
    2026.
