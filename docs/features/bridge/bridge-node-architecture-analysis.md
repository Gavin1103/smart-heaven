# Analysis: Integrated I2C Bridge Node & Power Autonomy Strategy

**Author:** Rocco Reus – Embedded & Robotics Engineer  
**Date:** April 22, 2026  
**Version:** 1.1  
**Subject:** Strategic Justification for I2C Bus Topology and Dedicated Power Regulation in Urban Bridge Subsystems

---

## Introduction

### 1.1 Context and Scope

The "Bridge Expansion Module" serves as a critical mechanical interface within the City Hub ecosystem. While initial
prototyping utilized direct GPIO control and shared power rails, this analysis evaluates the transition to an *
*I2C-based "Single Addressable Node"** architecture. The goal is to move from a "fail-soft" software-dependent prototype
to a hardware-resilient production unit.

### 1.2 Problem Statement: Power Instability and Wiring Fragility

Previous iterations identified several primary failure modes that jeopardize municipal reliability:

* **Current Starvation:** Actuators such as servos and steppers frequently exceeded the 500mA limit of standard
  breadboard modules, causing systemic brownouts.
* **Electrical Fragility:** The ESP32-S3 is not 5V tolerant, and unshifted signals from 5V legacy sensors create a
  credible risk of hardware damage.
* **Maintenance Complexity:** Point-to-point wiring for high-pin-count payloads (Ultrasonic, HX711, Servos) increases
  the probability of interconnect failure and Mean Time Between Failure (MTBF) degradation.

---

## Chapter 1: I2C "Single Node" Bus Architecture

### 2.1 Protocol Consolidation and Scalability

To optimize the City Hub's modularity, the bridge is redesigned as a single addressable I2C node using the **MCP23017
** (I/O Expander) and **PCA9685** (PWM Driver).

* **Pin Efficiency:** The interface is reduced from over 15 discrete signals to a standardized 4-wire bus consisting
  of $V_{CC}, GND, SDA,$ and $SCL$.
* **Logical Addressing:** By hardware-strapping address pins A0-A2, the bridge occupies specific hexadecimal slots (
  e.g., `0x20` and `0x40`), allowing multiple identical modules to coexist on one City Hub without software collisions.
* **Signal Integrity:** MOSFET-based bidirectional level shifting (BSS138) is implemented to protect the 3.3V ESP32-S3
  from 5V logic transients, preventing electromigration in the SoC.

### 2.2 Risk Mitigation: Modular Replacement

Standardizing on I2C lowers the **Total Cost of Ownership (TCO)**. In the event of a sensor failure, the entire bridge
node can be hot-swapped via its 4-pin header, reducing field service duration and specialized labor requirements.

---

## Chapter 2: Power Budget Expansion & Justification

### 3.1 Peak Load Analysis

The bridge payload represents a high-current "burst" profile. Relying on a shared host 5V rail is non-viable for
industrial-grade stability.

| Component Group                | Status         | Estimated Peak (mA) |
|:-------------------------------|:---------------|:--------------------|
| Actuator Rail (Servos/Stepper) | Inrush/Stall   | ~1400mA             |
| Logic & Sensors (HX711/Sonar)  | Active         | ~215mA              |
| **Total Bridge Peak**          | **Calculated** | **~1615mA**         |

### 3.2 Justification for On-Board Regulation

To prevent voltage "sags" that occur when providing 5V to a system under motor load, a dedicated on-board regulator is
integrated.

* **Isolation:** A dedicated regulator prevents back-EMF noise from the servos from polluting the sensitive analog
  readings of the HX711 Load Cell amplifier.
* **Thermal Management:** Relying on standard AMS1117 regulators for a ~1.6A load leads to thermal shutdown. The
  PCB-level solution utilizes copper pour "heat sinking" to dissipate energy safely, extending the MTBF of the node.

---

## Chapter 3: Economic and Operational Findings

### 4.1 Cost-Benefit Analysis (TCO)

The inclusion of protective hardware and dedicated regulation offers a significant Return on Investment (ROI) by
avoiding systemic resets during peak activity.

| Investment Item             | Unit Cost (Est.) | Risk Mitigated                   |
|:----------------------------|:-----------------|:---------------------------------|
| **Dedicated Regulator**     | $0.85            | Thermal shutdown/Brownout        |
| **I2C Expander (MCP23017)** | $1.10            | Wiring complexity & GPIO failure |
| **Bulk Capacitor (1000uF)** | $0.15            | Inrush voltage spikes            |

**Table 1:** *Economic Justification for Reliability Enhancements.*

### 4.2 Summary of Technical Verdict

The analysis concludes that an autonomous power rail and I2C standardization are mandatory for urban deployment. These
hardware-level guards replace previous "Software Interlocks," moving the system from a fragile prototype to a robust "
City Hub" expansion module capable of decadal longevity in variable environments.

---

## References

- [1] Analysis of Bridge Schematic `image_7dd1ac.png`. (2026).
- [2] embassy-rs. (2026). *embassy-executor (API documentation)*.
- [3] Espressif Systems. (2026, March 5). *ESP32-S3 Series datasheet (Version 2.2)*.
- [4] Reus, R. (2026). *Analysis: Standardizing the Modular "City Hub" Architecture (v1.2)*.
- [5] Reus, R. (2026). *Power Usage Analysis and Constraints (Internal Document)*.
- [6] IBM. (2025). *What is mean time between failure (MTBF)?*