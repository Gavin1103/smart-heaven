# Smart Traffic Light System

# Introduction

This design document presents the development of a smart traffic light system. The project is created as part of a Smart City context and is intended for students, developers, and researchers who want to understand and experiment with intelligent traffic systems.

The goal of this project is to design a system that can respond to real-time traffic conditions instead of relying on fixed timing cycles. By using sensors and a microcontroller, the system can detect traffic presence and adjust the behavior of the traffic lights accordingly. This helps to improve traffic flow, reduce waiting time, and simulate more realistic city scenarios.

The system is built around an ESP32 microcontroller and uses multiple HC-SR04 ultrasonic sensors to detect vehicles. Based on this input, the system controls LED traffic lights. In later versions, additional components such as a shift register are used to improve efficiency and expand the system.

This document shows the evolution of the design through multiple versions. Each version includes a schematic and a bill of materials (BOM).

After reviewing this document, you will understand how my smart traffic light system is built and how the hardware components are connected and used. It also shows multiple versions of the design and how it improves over time.


## Table of Contents
- [Version 1](#version-1)
  - [Schematic of Traffic Light System (V1)](#schematic-of-traffic-light-system-v1)
  - [Bill of Materials (V1)](#bill-of-materials-v1)
- [Version 2](#version-2)
  - [Schematic of Traffic Light System (V2)](#schematic-of-traffic-light-system-v2)
  - [Bill of Materials (V2)](#bill-of-materials-v2)

---

# Version 1

## Schematic of Traffic Light System (V1)

In this schematic, you can see a simulation of my smart traffic light design. The system is intended for use by students, developers, and researchers who want to explore how intelligent traffic systems work.

The ESP32 processes input from multiple HC-SR04 ultrasonic sensors and controls the LED traffic lights accordingly. With this system, users can study and test how traffic lights can respond dynamically to real-time conditions. This makes it useful for learning, experimentation, and developing smarter traffic solutions.

![Design V1](../assets/treffic/trafficv.2.png)

---

## Bill of Materials (V1)

| Amount | Component |
|--------|----------|
| 11 | Resistors 220Ω |
| 1 | Passive buzzer |
| 1 | MH breadboard power supply module |
| 3 | HC-SR04 ultrasonic sensors |
| 1 | ESP32 |
| 7 | Green LEDs |
| 7 | Red LEDs |
| 3 | Orange LEDs |
| 3 | NPN Transistor 2N3904 |
| 1 | SN74HC595N |

---

# Version 2
The second version was created to give the design a more professional appearance and to improve the clarity of the schematic. In Version 1, it was not always clear where specific connections were going or what their purpose was.

To do this, KiCad was used instead of Fritzing for the schematic design. KiCad is a more professional and industry-standard tool, which allows for clearer schematics, better organization of components, and improved readability. This makes the design easier to understand and more suitable for further development and real-world implementation.

## Schematic of Traffic Light System (V2)

In this schematic, you can see the improved version of my smart traffic light system. The system is designed for students, developers, and researchers who want to explore how intelligent traffic systems operate.

The ESP32 processes input from multiple HC-SR04 ultrasonic sensors and controls the LED traffic lights accordingly. Based on real-time distance measurements, the system detects traffic presence and makes decisions based on this data.

A 74HC595 shift register is used to expand the number of output pins. This allows the ESP32 to control multiple traffic lights efficiently while using only a limited number of GPIO pins.

With this system, users can study and test how traffic lights respond to real-time conditions. This makes the design suitable for learning, experimentation, and the development of smarter and more adaptive traffic solutions.

![Design V2](../assets/treffic/teffic%20design2.png)

---

## Bill of Materials (V2)

| Amount | Component | Reference |
|--------|----------|-----------|
| 9 | Resistors 220Ω | R |
| 2 | Resistors 1kΩ | R |
| 1 | Passive buzzer | BZ1 |
| 1 | MH breadboard power supply module | Power Supply |
| 3 | HC-SR04 ultrasonic sensors | U |
| 1 | ESP32-S3-DevKitC-1 | ESP |
| 7 | Green LEDs | LED G |
| 7 | Red LEDs | LED R |
| 3 | Orange LEDs | LED O |
| 3 | NPN Transistor 2N3904 | Q |
| 1 | SN74HC595N | S |

---

