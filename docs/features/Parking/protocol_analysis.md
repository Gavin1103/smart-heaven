# Protocol Analysis

## SPI
- 4 wires
- duplex
- needs more pins than an i2c equivalent implementation
- 

## UART
- 

## I2S
- 3 wires
- used for audio 

## CAN bus
- Mostly used in cars
- no adresses, filters and software determine if the traffic is interesting.
- contents addressed instead of a conventional message adress
- seems impractical due to not being designed for small components

## ESP-now
- 

## I2C
- dual wire
- 



MQ 
What protocol would be best suited for our city to reduce the number of pins used?

SQ
How many data cables are necessary to run for every protocol to function properly?
How compatible are the components we are using with different protocols?


Title: Analysis on the specifications of protocols to determine the least pin using and most compatible protocol.
Author: Bram van Son
Date: 07/05/2026
Version: 1
Classification: Keter
Client: City-state council of SmartHeaven
Company: Blackrock, Inc.

## TOC
This analysis focuses on finding a protocol for our smart city that focuses on minimizing pin usage and analyzes the amount of data cables necessary as wel as the compatability with existing components.

## Introduction

### Context
The City-state council of SmartHeaven needs to renovate all their power- and datalines to replace the old lines. As part of this renovation they want to use a protocol to reduce the number and length of the datalines. After initial testing they have decided to analyse the following 5 protocols: I2C, I2S, CANbus, UART and SPI. 

### Target Audience
This document is supposed to provide an indepth analysis into the qualities of each protocol, specifically partaining to compatability and dataline count, with the endgoal of reducing the amount of connections necessary to the ESP32. We think this will provide plentiful data and insight into these protocols for future embedded and robotics engineers to be able to evaluate their optimal protocol.

### Main Question
What protocol would be best suited for the city to reduce the number of pins used?
The main goal of this analysis is to find a protocol that enables more components to be run of of fewer pins connected to the ESP to aid in integrating multiple services. The compatability and difficulty of converting components to work with the protocol as well as raw dataline count also matter alongside the pins used. The reasoning for these criteria is that a protocol with no compatable components or that uses a bundle of lines would not be usable in the current situation.

#### Sub Question 1
How many data cables are necessary to run for every protocol to function properly?

#### Sub Question 2
How compatible are the components we are using with different protocols?

## Chapter 1: How many data cables are necessary to run for every protocol to function properly?

### Protocol Overviews

| Protocol | Lines | Multiple configurations possible? |
|-|-|
| I2C | 2 (SDA, SCL) | X |
| I2S | 3 (SCK, WS, SD) | X |
| CAN bus | 2 (CAN_H, CAN_L) | X |
| UART | 2 (TX, RX) |  |
| SPI | 4 (SCLK, MISO, MOSI, SS) | X |

#### **I2C (Inter-Integrated Circuit)**
A synchronous, multi-master, multi-slave protocol. It uses only two bidirectional lines: **Serial Data (SDA)** and **Serial Clock (SCL)**. It is highly efficient for connecting multiple low-speed peripherals (like sensors) to a processor because each device has a unique address, eliminating the need for extra select lines.

#### **I2S (Inter-IC Sound)**
Specifically designed for transporting digital audio data between devices like ADCs, DACs, and digital signal processors. It typically uses three lines: a bit clock, a "word select" line (to indicate left/right audio channels), and the data line. It can be configured for different word lengths and formats.

#### **CAN bus (Controller Area Network)**
A robust, differential bus standard designed for vehicles and industrial environments. It allows microcontrollers to communicate without a host computer. It is highly resistant to electrical noise and uses a message-priority system, making it ideal for safety-critical systems like brakes or engine control.

#### **UART (Universal Asynchronous Receiver/Transmitter)**
Unlike the others, UART is **asynchronous** (no shared clock signal). It is a point-to-point protocol, meaning it is strictly for communication between two devices. While simple and requiring only two wires, both devices must agree on a specific speed (baud rate) beforehand to understand each other.

#### **SPI (Serial Peripheral Interface)**
A high-speed, synchronous protocol often used for displays or SD cards. It uses four wires and operates in full-duplex (sending and receiving simultaneously). While fast, it requires a dedicated "Chip Select" (CS) line for every slave device added, which can consume many pins on a controller if many devices are connected.

### Sub Conclusion
As stated above, I2C, CAN bus and UART have the fewest datalines of the 5. 

#### Answer: How many data cables are necessary to run for every protocol to function properly?
TODO change question a bit. 


## Chapter 2: How compatible are the components we are using with different protocols?

### Introduction
The city already has components in use and wants to reuse them if possible. If the components are not natively supported by the protocol they want to research the possibility of modifying the component to allow for the usage of the protocol. The components which were checked for compatability is the following: HC-sro4, jmd0 96d 1 and the ky-016.

### HC-SR04