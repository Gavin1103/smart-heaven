# Deployment Advisory: City-Wide Rollout of the Integrated Smart Heaven Platform

**Author:** Rocco Reus – Embedded & Robotics Engineer  
**Date:** May 29, 2026  
**Version:** 1.0 <br>
**Classification:** Stakeholder / External <br>
**Company:** Smart Heaven B.V. <br>
**Target audience:** City Mayor and project stakeholders (Go/No-Go decision authority)

---

## Table of Contents

<!-- TOC -->
* [Deployment Advisory: City-Wide Rollout of the Integrated Smart Heaven Platform](#deployment-advisory-city-wide-rollout-of-the-integrated-smart-heaven-platform)
  * [Table of Contents](#table-of-contents)
  * [1. Executive Summary](#1-executive-summary)
  * [2. Decision Context](#2-decision-context)
  * [3. Target Audience](#3-target-audience)
  * [4. Problem Statement](#4-problem-statement)
  * [5. Scalability and Infrastructure Benefits](#5-scalability-and-infrastructure-benefits)
    * [5.1 What a city-wide rollout demands](#51-what-a-city-wide-rollout-demands)
    * [5.2 How the shared bus scales](#52-how-the-shared-bus-scales)
    * [5.3 Finding: scalable at low marginal cost](#53-finding-scalable-at-low-marginal-cost)
  * [6. Electrical Safety Compliance](#6-electrical-safety-compliance)
    * [6.1 The risk of mixing power and logic](#61-the-risk-of-mixing-power-and-logic)
    * [6.2 How the hazards are engineered out](#62-how-the-hazards-are-engineered-out)
    * [6.3 Finding: a defensible safety standard](#63-finding-a-defensible-safety-standard)
  * [7. Maintenance Footprint](#7-maintenance-footprint)
    * [7.1 What field maintenance requires](#71-what-field-maintenance-requires)
    * [7.2 How the design stays maintainable](#72-how-the-design-stays-maintainable)
    * [7.3 Finding: low and uniform footprint](#73-finding-low-and-uniform-footprint)
  * [8. Main Conclusion](#8-main-conclusion)
  * [9. Recommendation and Go/No-Go Request](#9-recommendation-and-gono-go-request)
  * [10. References](#10-references)
<!-- TOC -->

---

## 1. Executive Summary

The Smart Heaven city simulation has reached the end of its engineering integration phase. Four infrastructure
subsystems — the traffic-light pedestrian crossing, the railway crossing, the parking lot, and the modular bridge —
that were each prototyped in isolation have now been consolidated into a single, breadboard-free platform built on one
standardized electrical and communication design (Reus, 2026d¹).

This advisory translates that engineering work into a deployment recommendation for the City Mayor. It addresses the
three questions a city sponsor must answer before approving a public rollout:

1. **Does the design scale** to a city-wide deployment without a costly redesign for every new district?
2. **Is it electrically safe**, in particular where high-current actuators sit next to sensitive control electronics?
3. **What is the maintenance burden** once the system is in the field and must be kept running by a city team?

The engineering evidence answers all three favourably. The platform is built on a **staged hybrid architecture**: the
high-complexity modular bridge nodes (Tiles E/F/G) are already fully integrated over a standardized **4-wire I²C bus**
(two communication lines, SDA and SCL, plus the 5 V and 3.3 V power rails over a common ground) that adds a district
without consuming a single controller pin, while the legacy traffic and railway districts currently run on an optimised
direct-GPIO map. The long-term roadmap migrates those direct-wired districts onto the same proven I²C bus, so each
additional district is added at low marginal cost and wiring. It **isolates high actuator currents** — most notably
the railway barrier servos, which can draw roughly 1200 mA against a 500 mA supply — onto a separate power rail, away
from the control logic. And it reduces the long-term maintenance footprint through **connectorised, individually
swappable tiles** with a single labelled harness per district.

On that basis, **I recommend a "Go" decision for a controlled, staged city-wide rollout**, conditional on completion of
the in-progress hardware-validation tests (§9). A formal Go/No-Go decision from the stakeholders is requested.

> ¹ This advisory (Reus, 2026e) is the *Advice* deliverable foreshadowed as the "Deployment Advisory Document, in
> preparation" in the Integration Blueprint (Reus, 2026d — Design, §1.1) and as next step #5 in the Resource Audit
> (Reus, 2026c). It is the fourth and final document in the Analyse → Design → Realise → Advise chain.

---

## 2. Decision Context

Until this phase, each subsystem ran on its own breadboard, wired ad-hoc to its own microcontroller, and was never
required to coexist physically or electrically with the others. That is acceptable for a demonstration but not for a
city: a real deployment must be reproducible district by district, must not endanger equipment or the public, and must
be maintainable by a team that did not build it.

The central decision before the stakeholders is therefore **not whether the individual subsystems work** — they do —
but **whether the consolidated platform is sound enough to standardise and roll out city-wide**. That judgement rests on
scalability, electrical safety, and maintenance burden, which are the criteria a municipal infrastructure sponsor
typically uses to sign off engineering work.

This advisory presents the engineering evidence against each criterion and asks for a formal **Go / No-Go** decision.

---

## 3. Target Audience

This report is intended for:

- The **City Mayor**, as the deployment decision authority.
- **Project stakeholders and instructors / evaluators**, who review the integration for soundness before sign-off.

Unlike the underlying audit and blueprint, this document **assumes no embedded-systems background**. Technical terms are
explained in plain language, and the detailed engineering substantiation is left to the referenced Analyse and Design
documents (Reus, 2026c; 2026d).

---

## 4. Problem Statement

A city-wide rollout multiplies a single integration many times over. Three risks, if unaddressed, would make that
rollout expensive, unsafe, or unmaintainable:

1. **Scalability risk.** If every district required its own bespoke wiring and a redesign of the controller, the cost
   and engineering effort would grow with each district added, making a city-wide rollout economically unattractive.
2. **Electrical-safety risk.** High-current actuators (the railway barrier servos) sharing a power supply with delicate
   control electronics can cause voltage sag that resets the controller or stalls a barrier mid-movement — a safety
   hazard at a railway crossing, and the leading suspected cause of the railway subsystem's earlier failure
   (Reus, 2026c, §8.1.1).
3. **Maintenance risk.** A city cannot maintain a tangle of loose breadboard wiring. Faults must be traceable and
   components replaceable by a field team without re-engineering the district.

The following three sections (§5–§7) assess how the integrated platform addresses each risk.

---

## 5. Scalability and Infrastructure Benefits

### 5.1 What a city-wide rollout demands

A city is not a single installation but many districts added over time. The question that decides rollout cost is
whether each new district can reuse the existing design, or whether it forces a fresh controller layout and bespoke
wiring every time — the difference between predictable, incremental cost and cost that climbs with every district
added. This section assesses how the platform's communication architecture keeps that marginal cost low.

### 5.2 How the shared bus scales

The platform implements a **staged hybrid architecture** designed to balance immediate ease-of-prototype with
long-term infrastructure scaling. High-complexity modular expansion units (the bridge nodes, Tiles E/F/G) are fully
integrated via a standardized **4-wire I²C data and power bus** (SDA and SCL with built-in addressing, plus the 5 V and
3.3 V rails over a common ground), requiring **zero dedicated GPIO pins** from the central hub to expand
(NXP Semiconductors, 2021).

Localized legacy districts (Traffic and Railway) are currently handled via an optimized direct-GPIO mapping framework
that fits on a single master controller by consolidating all ultrasonic triggers onto a single line (GPIO4). The city's
long-term infrastructure roadmap dictates migrating these direct-wire tiles to the exact same I²C expander architecture
proven by the bridge nodes, allowing modular scaling at low marginal cost.

This matters financially and infrastructurally for three reasons:

- **Low marginal cost per district.** Because the target bus architecture presents the same standardized interface to
  every district, adding a district is a matter of connecting it to the existing bus, not redesigning the controller.
  The audit demonstrated that
  the whole current city — four subsystems — fits on a single controller's resources after one consolidation step
  (Reus, 2026c, §9), proving the topology is efficient rather than wasteful of infrastructure.
- **No pin exhaustion as the city grows.** Direct point-to-point wiring runs out of controller connections quickly; the
  audit showed the naïve direct demand already exceeded the usable budget before consolidation (Reus, 2026c, §9). The
  shared bus removes that ceiling, so growth does not force a hardware redesign.
- **Reuse of a single, proven design.** Every district inherits the same wiring schematic, power design, and addressing
  scheme (Reus, 2026d — Design, §3, §7), so the engineering is validated once and reused, reducing both design cost and
  the risk of per-district mistakes.

### 5.3 Finding: scalable at low marginal cost

The shared bus topology makes the platform **scalable at low marginal cost**: districts are added by connecting to a
standardized bus rather than by redesigning the controller, and the design has been shown to fit the current city
efficiently. From an infrastructure and budget standpoint, the platform is suitable for incremental city-wide growth.

---

## 6. Electrical Safety Compliance

### 6.1 The risk of mixing power and logic

At a public crossing, the electronics that decide when a barrier moves sit next to the motors that move it, and those
motors draw large, abrupt currents. If that current is allowed to reach the control electronics, it can sag the supply
enough to reset the controller or stall a barrier mid-movement — at a railway crossing, a safety hazard rather than a
glitch. A second hazard is quieter: the city's distance sensors return a 5 V signal into a controller rated for 3.3 V.
This section sets out both hazards and how the design removes them.

### 6.2 How the hazards are engineered out

Two electrical hazards were identified and engineered out during integration.

**1. Isolation of high actuator currents.** The railway crossing's two barrier servos can draw roughly **1200 mA of
combined inrush current** against a power supply limited to **500 mA** — more than double the rail's capacity
(Reus, 2026c, §10). If these actuators shared a supply with the control electronics, the resulting voltage sag could
reset the controller or stall a barrier mid-movement. The design mitigates this with three mandatory measures
(Reus, 2026d — Design, §5):

- **Rail separation:** actuators draw from a dedicated 5 V power rail, kept separate from the 3.3 V logic that runs the
  controller and sensors.
- **Sequential activation:** the barrier servos are commanded one at a time, so the combined inrush is never demanded
  simultaneously.
- **Single common (star) ground:** all subsystems share one ground reference point, preventing the ground loops and
  floating references that cause erratic behaviour.

**2. Protection of control electronics from 5 V sensor signals.** The distance sensors used across the city (HC-SR04)
return a 5 V signal into a controller whose inputs tolerate only 3.3 V. Every one of the seven sensor return lines is
protected by a **1 kΩ series resistor**, which limits the current into the controller's protection diodes to a safe
1–2 mA (Reus, 2026c, §7.2; SparkFun Electronics, n.d.). This protection is already fitted on the boards; the remaining
task is to **verify it is present on every line** during hardware validation (Reus, 2026d — Design, §9, step V5).

A staged **hardware bring-up checklist** (Reus, 2026d — Design, §9) gates the rollout: power rails are confirmed under
no load, ground continuity is checked, the communication bus is scanned for address conflicts, and actuators are only
driven under real load — one at a time — after the supporting checks pass. This means safety is verified incrementally
before any high-current load is energised.

### 6.3 Finding: a defensible safety standard

The platform **isolates high actuator currents from the control electronics** through rail separation, sequential
actuation, and a common ground, and **protects the controller from 5 V sensor signals** through series-resistor
clamping. These measures are designed in and verified by a staged bring-up checklist, so the platform meets a defensible
electrical-safety standard for deployment, conditional on completing that checklist.

---

## 7. Maintenance Footprint

### 7.1 What field maintenance requires

Once handed over, the system must be kept running by a municipal team that did not build it and cannot re-engineer a
district every time something fails. That requires three things: a fault that can be traced to a specific component, a
component that can be replaced without disturbing its neighbours, and documentation that stays true to the hardware
over the system's life. This section assesses how the build meets those requirements.

### 7.2 How the design stays maintainable

The platform is explicitly designed to be **breadboard-free and maintainable in the field** (Reus, 2026d — Design, §8):

- **Connectorised, swappable tiles.** Each district connects through a single labelled connector, so any district can
  be unplugged and replaced without rewiring the rest of the city. A faulty unit is swapped, not repaired in place.
- **Consistent cable routing and labelling.** Every cable, connector, and rail is labelled, and cabling follows the
  same route on every tile, so a fault is traced by district rather than by chasing loose wires. This directly lowers
  the labour and skill needed to keep the system running.
- **Single source of truth.** The controller pin map and the bus address map live in one configuration file, so the
  software and the physical wiring cannot drift apart over the system's life (Reus, 2026d — Design, §8). Maintenance
  staff always have an accurate map from a fault back to a specific wire.

Because every district uses the same standardized harness and the same documented design, a field team learns the
system once and applies that knowledge to every district — the maintenance burden does not grow more complex as the
city expands.

### 7.3 Finding: low and uniform footprint

The maintenance footprint is **low and uniform across districts**: swappable connectorised tiles, consistent labelled
cabling, and a single source of truth between software and wiring mean faults are isolated and components replaced
quickly, by a team that learns one standardized design rather than many bespoke ones.

---

## 8. Main Conclusion

Assessed against the three criteria a municipal sponsor uses to sign off infrastructure, the integrated Smart Heaven
platform performs well:

- **Scalability:** the shared bus topology adds districts at low marginal cost, with no controller redesign and no pin
  exhaustion (§5).
- **Electrical safety:** high actuator currents are isolated from the control electronics, and the controller is
  protected from 5 V sensor signals, both verified by a staged bring-up checklist (§6).
- **Maintenance:** swappable, labelled, standardized tiles keep the field maintenance burden low and uniform (§7).

The platform is therefore engineered to a standard suitable for a city-wide rollout. The one outstanding item is the
**completion of the in-progress hardware-validation tests** (the Realise stage): the physical board is built, and the
bridge integration, bus scan, shift-register validation, and under-load actuator tests are scheduled for the coming
week. These tests do not introduce new design risk; they confirm the design already specified.

---

## 9. Recommendation and Go/No-Go Request

**I recommend a "Go" decision for a controlled, staged city-wide rollout of the integrated platform, conditional on the
successful completion of the hardware bring-up checklist (Reus, 2026d — Design, §9).**

A staged rollout is the most viable option because it captures the platform's scalability and maintenance benefits
while keeping safety verification incremental:

1. **Complete hardware validation (this week).** Finish the bring-up checklist on the integrated board: confirm rail
   voltages, ground continuity, bus addressing, sensor-line protection, and one-at-a-time actuator motion under real
   load.
2. **Approve a single pilot district** built to the standardized design, and confirm it operates without bus, power, or
   safety faults in continuous running.
3. **Authorise incremental district-by-district rollout**, reusing the validated design and harness for each new
   district.

**Decision requested from the stakeholders:**

| Decision  | Meaning                                                                                                     |
|-----------|-------------------------------------------------------------------------------------------------------------|
| **Go**    | Approve the staged rollout above, beginning with completion of hardware validation and a pilot district.    |
| **No-Go** | Halt rollout pending specified additional evidence or design changes (please specify the blocking concern). |

A **Go** decision authorises the engineering team to proceed from validation into the pilot district. A **No-Go**
decision should be accompanied by the specific concern to be resolved, so it can be addressed and re-submitted.

---

## 10. References

* Reus, R. (2026c). [Analysis: Multi-Subsystem Pin & Power Resource Audit](./subsystem-pin-power-audit.md) (Analyse).
  Retrieved May 29, 2026.
* Reus, R. (2026d). [Design: Smart City Physical & Electrical Integration Blueprint](./integration-blueprint.md)
  (Design). Retrieved May 29, 2026.
* Reus, R. (2026e). *Deployment Advisory: City-Wide Rollout of the Integrated Smart Heaven Platform* (Advice — this
  document). Smart Heaven B.V.
* Reus, R. (2026b). [Power usage analysis and constraints](./bridge/power_analysis.md). Retrieved May 29, 2026.
* NXP Semiconductors. (2021). *UM10204 I2C-bus specification and user manual*. Retrieved May 29, 2026, from
  https://www.nxp.com/docs/en/user-guide/UM10204.pdf
* SparkFun Electronics. (n.d.). *Voltage dividers* [Tutorial]. Retrieved May 29, 2026, from
  https://learn.sparkfun.com/tutorials/voltage-dividers/all
* Espressif Systems. (2023). *ESP32-S3-DevKitC-1 v1.1 user guide*. Retrieved May 29, 2026, from
  https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html
