# Design choises 

| Information | Details |
|---|---|
| Made by | Hugo Janse |
| Date | 07-05-2026 |
| Version | 0.2 |
| Classification | public |
| Client | Mayor of the city |
| Company | Smart Haven |

## Table of Contents

[1. Introduction](#1-introduction)

[2. Problem Analysis](#2-problem-analysis)

[3. System overview](#3 design)

  [System behavior](#31-)
  
  [3.2 State transitions](#32-)
  
  [3.3 Detection design](#33-printed-circuit-boards-pcbs)
  [Sensor placement considerations]
  light design 
  Timing considerations
    
[4. Final design choice](#4-conclusion)

[5. Recommendation](#5-recommendation)

[6. Sources](#6-sources)

## 1. Introduction



This document is intended for embedded engineers, junior developers, and Smart City researchers interested in the design and implementation of intelligent traffic systems.

This document describes the design decisions behind the Smart Traffic Light System developed for the Smart Heaven Smart City project.

Modern cities increasingly rely on intelligent traffic systems to improve traffic flow, increase road safety, and reduce unnecessary waiting times. Traditional traffic light systems often operate using static timing schedules that do not adapt to real-time traffic conditions. As a result, these systems can contribute to traffic congestion, inefficient traffic flow, and increased air pollution.

The purpose of this project is to design a smart traffic light system capable of responding dynamically to traffic conditions through the use of embedded hardware and sensor technology. The system uses ultrasonic sensors to detect vehicles and an ESP32 microcontroller to process sensor data and control the traffic lights accordingly. Additionally, a 74HC595 shift register is integrated into the system to efficiently manage multiple outputs while reducing the number of GPIO pins required on the microcontroller it also helps with managing power and makes the use of a external power suply possible.

During the development process, multiple design approaches were evaluated, including breadboard prototypes, perfboard implementations, and professional schematic development using KiCad. These design iterations were necessary to improve system reliability, readability, maintainability, and scalability.

The following main question is central within this design research:

What is the most reliable and scalable hardware and software design for developing a smart traffic light system using embedded systems and sensor-based traffic detection?

 - To answer this main question, the following subquestions are defined:

 - Why is the ESP32 microcontroller a suitable choice for this system?

 - Why are ultrasonic sensors used for vehicle detection within the traffic system?

 - Why is a shift register integrated into the hardware architecture?

 - Why is a staged development approach using breadboards, perfboards, and PCB design important during prototyping?

- Why is KiCad more suitable than Fritzing for professional circuit and schematic development?

- Which design decisions contribute most to system reliability, scalability, and maintainability?

