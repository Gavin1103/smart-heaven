# Technical Advice: Vehicle Occupancy Detection

**Project:** Smart Drawbridge (Canal Crossing) <br>
**Author:** Rocco Reus – Embedded & Robotics Engineer <br>
**Date:** March 18, 2026, <br>
**Target Audience:** Mayor of Smart Heaven city (Project Evaluator)

---

## 1. Executive Summary

The safety of the Canal Crossing depends on the absolute reliability of its occupancy detection system. To transition
safely from `WaitBridgeClear` to `Opening`, the system must confirm the deck is empty. This document evaluates four
distinct
methodologies—Computer Vision, Ultrasonic, IR Arrays, and Weight Pads—to determine the optimal "Fail-Safe" solution for
**Smart Heaven**. I advise the implementation of **Half-Bridge Weight Pads (Load Cells)**.

## 2. Problem Statement

The central safety hazard of an automated drawbridge is the accidental lifting of the deck while occupied by road
traffic. The detection system must be immune to environmental noise (wind/light) and have zero "blind spots" where a
vehicle could be missed.

## 3. Options Analysis for Mayor

| Methodology                 | Technical Implementation          | Pros                                                                           | Cons                                                                                                |
|-----------------------------|-----------------------------------|--------------------------------------------------------------------------------|-----------------------------------------------------------------------------------------------------|
| Option A: Computer Vision   | Top-down Camera + AI Processing   | Highly detailed; can distinguish between cars/people.                          | High processing overhead for the ESP32-S3; privacy concerns; fails in heavy fog/darkness.           |
| Option B: Ultrasonic Sonar  | HC-SR04 mounted above the deck    | Simple distance measurement; low cost.                                         | Narrow "cone" of detection; prone to "ghost echoes" from weather; can miss objects between sensors. |
| Option C: IR Obstacle Array | KY-032 beams across the deck      | High speed; digital "True/False" logic.                                        | The Blind Spot Problem: A vehicle stopping between sensors becomes "invisible" to the system.       |
| Option D: Weight Pads       | HX711 + Load Cells under the deck | Absolute physical confirmation; no blind spots; works in all lighting/weather. | Requires specific structural integration into the bridge landing.                                   |

## 4. Technical Substantiation (The Evidence)

### 4.1 Industrial "Fail-Safe" Logic

In safety-critical systems, we prioritize "Positive Confirmation." While Cameras and IR sensors rely on observing an
object, Weight Pads rely on the physical laws of gravity. If a vehicle is present, the mass must exert pressure on the
landing abutment. This makes Option D the only true "Fail-Safe" method for Smart Heaven.

### 4.2 Real-World Alignment: Rijkswaterstaat

Real-world Dutch infrastructure managed by Rijkswaterstaat utilizes induction loops and weight-sensing technology (
Weigh-In-Motion) to verify deck occupancy. By choosing Load Cells, we align our project with national maritime and road
safety standards, moving from "Hobbyist" automation to "Industrial" engineering.

### 4.3 Integration with Rust/Embassy

The ESP32-S3's asynchronous Embassy framework allows the "Sensor Task" to continuously monitor the 24-bit output of the
HX711. This high-resolution data ensures that even a 1 kg change in load acts as a "Guard Condition," instantly halting
the Opening sequence in the Finite State Machine (FSM).

## 5. Recommendation

**I advise the City of Smart Heaven to implement Option D (Weight Pads / Load Cells).**

While Options A, B, and C provide useful data for traffic flow, they lack the physical certainty required for a safety
interlock. The Load Cell system provides:

1. **Zero Blind Spots:** The entire bridge deck becomes a sensor.
2. **Environmental Immunity:** Reliability is unaffected by darkness, fog, or electromagnetic noise.
3. **Logical Integrity:** Provides the "Measured Movement" and "Occupancy Verification" layers required by our Layered
   Trust philosophy.

## 6. Societal & Ethical Impact

The implementation of weight-based detection demonstrates a commitment to Inclusion and Safety. It ensures that even
non-reflective or low-profile objects—which might be missed by IR or Ultrasonic sensors—are detected by their mass. This
builds citizen trust in the city's automated systems.

## 7. Supplemental Research Sources

- ISO 13849-1:2023. (z.d.). ISO. https://www.iso.org/standard/73481.html
- alldatasheet.com. (z.d.-b). HX711 Datasheet(PDF). Avia Semiconductor Co., Ltd. https://www.alldatasheet.com/datasheet-pdf/pdf/1132222/AVIA/HX711.html
- Limited, E. R. E. P. (2023, 29 mei). Bridge Monitoring Sensors: Types and Applications | Encardio Rite. Encardio Rite. https://www.encardio.com/blog/bridge-monitoring-sensors-types-and-applications
- Rijkswaterstaat. (2026, 23 januari). Detectie op de brug - Smart Patrol. Smart Patrol. https://smartpatrol.nl/detectie-op-de-brug
- 


---
https://cdn.sparkfun.com/datasheets/Sensors/ForceFlex/hx711_english.pdf
_Page 1 of 1_

---