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

[2. Smart traffic light system design](#2-problem-analysis)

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

The purpose of this project is to design a smart traffic light system capable of responding dynamically to traffic conditions through the use of embedded hardware and sensor technology. The system uses ultrasonic sensors to detect vehicles and an ESP32-S3 microcontroller to process sensor data and control the traffic lights accordingly. Additionally, a 74HC595 shift register is integrated into the system to efficiently manage multiple outputs while reducing the number of GPIO pins required on the microcontroller it also helps with managing power and makes the use of a external power suply possible, ther also are 3 transistors used for the use of the power suply.

During the development process, multiple design approaches were evaluated, including breadboard prototypes, perfboard implementations, and professional schematic development using KiCad. These design iterations were necessary to improve system reliability, readability, maintainability, and scalability.

The following main question is central within this design research:

why is my sytem the best option for our smart city envierment?

To answer this main question, the following subquestions are defined:

 - Why is the ESP32-S3 microcontroller a suitable choice for this system?

 - Why are ultrasonic sensors used for vehicle detection within the traffic system?

 - Why is a shift register and transistors integrated into the hardware architecture?




## 2. ESP32-S3 Microcontroller

The ESP32 microcontroller was selected as the main processing unit for the smart traffic light system because of its processing capabilities, flexibility, and suitability for embedded Smart City applications.

The system requires continuous sensor measurements, traffic light control, timing management, and scalable communication between multiple hardware components. To support these requirements, the microcontroller must provide sufficient processing power, reliable GPIO control, and support for real-time embedded applications .(Makwana, 2026)  

The ESP32 provides multiple advantages for this type of system:

- A high number of GPIO pins for sensor and LED integration
- Dual-core processing capabilities
- Integrated Wi-Fi and Bluetooth connectivity
- Support for real-time embedded applications
- Low power consumption
- Compatibility with Arduino IDE and PlatformIO
- Strong community and library support
(ESP32-S3, 2024)

Compared to simpler microcontrollers such as the Arduino Uno, the ESP32 offers significantly more processing power, expandability, and integrated wireless communication capabilities. Unlike the Arduino Uno, which requires an additional Wi-Fi module for wireless connectivity, the ESP32 already includes built-in Wi-Fi and Bluetooth functionality. This makes the ESP32 more suitable for Smart City environments where systems may continue to grow in complexity and require reliable wireless communication between devices.
(Bot Verification, 2024)

During development, several limitations were also identified. The ESP32 operates on 3.3V logic levels, which requires careful integration with external hardware components and sensors. To prevent instability and power-related issues, an external power supply was used so that the sensors, LEDs, and other hardware components were powered independently rather than directly through the ESP32 itself. This improved the overall reliability and stability of the system. 

#### sub Conclusion

The ESP32 proved to be a reliable and scalable microcontroller for the smart traffic light system. Its processing power, large number of GPIO pins, and built-in Wi-Fi and Bluetooth functionality make it more suitable for Smart City applications than simpler microcontrollers such as the Arduino Uno.

Although the ESP32 operates on 3.3V logic levels, the use of an external power supply improved the overall stability and reliability of the system. Overall, the ESP32 provided a flexible and future-oriented solution for the project.

## 3. Ultrasonic sensor 
The HC-SR04 ultrasonic sensor was selected for the smart traffic light system because it provides a simple and cost-effective method for detecting vehicles and measuring distance in real time.

The purpose of the sensor within the system is to detect the presence of vehicles waiting for the traffic light.

The HC-SR04 operates by transmitting ultrasonic sound waves and measuring the time required for the signal to return after reflecting off an object. Based on this time difference, the distance between the sensor and the detected object can be calculated. This allows the system to identify whether vehicles are present within a predefined detection range (De Bakker, 2026).

Several advantages influenced the selection of the HC-SR04 sensor:

- Real-time distance measurement
- Low hardware cost
- Simple integration with the ESP32
- Reliable object detection for short-range applications
- Wide availability and strong community support

The sensor is particularly suitable for prototype Smart City applications because it allows fast testing and implementation without requiring expensive hardware solutions such as camera-based traffic analysis systems.

#### sub Conclusio

The HC-SR04 ultrasonic sensor proved to be a suitable solution for real-time vehicle detection within the smart traffic light system. Its low cost, simple integration, and reliable short-range detection capabilities made it appropriate for embedded Smart City prototyping.


## 4. shift register 

The 74HC595 shift register was integrated into the smart traffic light system to expand the number of available output pins on the ESP32 microcontroller and to allow the LEDs to be powered through an external power supply instead of directly from the ESP32 itself.

the traffic light system requires multiple LEDs to represent traffic states such as red, orange, and green for all the traffic lanes. to contrill all the LEDs on the ESP32 would require a large number of GPIO pins, what reduces scalabillity and limiting future hardware expansion.

The 74HC595 shift register solves this problem by allowing multiple outputs to be controlled using only a small number of ESP32 pins. The ESP32 sends serial data to the shift register, after which the shift register converts the serial input into parallel outputs that control the LEDs (Prabhu, 2026).

Several advantages influenced the selection of the 74HC595 shift register:

 - Reduces GPIO usage on the ESP32
 - Improves hardware scalability
 - Simplifies wiring complexity
 - Allows multiple LEDs to be controlled efficientl
 - Cost-effective and widely available
(Shift Registers - SparkFun Learn, z.d.)

### sub Conclusion

The 74HC595 shift register proved to be an effective solution for expanding the output capabilities of the ESP32. By reducing GPIO usage and simplifying hardware expansion, the shift register improved the scalability and maintainability of the smart traffic light system.


## 5. Transistor 
N2222 transistors were integrated into the smart traffic light system to control the LEDs using an external power supply instead of powering them directly through the ESP32 or the 74HC595 shift register.

Although the shift register can be expanded by chaining multiple 74HC595 chips together, using N2222 transistors provided a simpler and more cost-effective solution for switching the LEDs on and off. The transistors function as electronic switches, allowing the ESP32 and shift register to control higher current loads without placing additional power demands on the microcontroller.

This approach improved the overall reliability and stability of the system by reducing the electrical load on the ESP32 GPIO pins and allowing the LEDs to operate independently from the microcontroller power supply.
(Transistors - SparkFun Learn, z.d.)


### sub Conclusion

The integration of N2222 transistors improved the power management and stability of the smart traffic light system. By using the transistors as switches for the external power supply, the ESP32 was protected from additional power load while maintaining reliable LED control.

## Passive Buzzer 


A passive buzzer was integrated into the smart traffic light system to provide audible feedback and warning signals for pedestrians and traffic events.

The buzzer is controlled by the ESP32 and can generate different tones and sound patterns depending on the system state. Unlike an active buzzer, a passive buzzer requires a signal frequency generated by the microcontroller, allowing more flexibility in creating custom sounds and warning signals.

The passive buzzer was selected because it provides several advantages:
- Low power consumption
 - Simple integration with the ESP32
- Ability to generate different tones and melodies
 - Cost-effective solution for audio feedback
- Suitable for embedded warning systems

Within the smart traffic light system, the buzzer can be used to indicate pedestrian crossing states or system notifications. This improves interaction between the system and its users by adding an additional layer of feedback besides visual LED indicators.

### Sub Conclusion

The passive buzzer provided a simple and effective method for adding audible feedback to the smart traffic light system. Its flexibility, low cost, and compatibility with the ESP32 made it suitable for Smart City prototype applications.

### My design 
## Schematic of Traffic Light System (V2)

In this schematic, you can see the improved version of my smart traffic light system. The system is designed for students, developers, and researchers who want to explore how intelligent traffic systems operate.

The ESP32 processes input from multiple HC-SR04 ultrasonic sensors and controls the LED traffic lights accordingly. Based on real-time distance measurements, the system detects traffic presence and makes decisions based on this data.

A 74HC595 shift register is used to expand the number of output pins. This allows the ESP32 to control multiple traffic lights efficiently while using only a limited number of GPIO pins.

With this system, users can study and test how traffic lights respond to real-time conditions. This makes the design suitable for learning, experimentation, and the development of smarter and more adaptive traffic solutions.

![Design V2](./teffic%20design2.png)

---

## Bill of Materials (V2)

| Amount | Component                           | Reference      | Price  | Price totaal |
|--------|-------------------------------------|----------------|--------|---------------|
| 9      | Resistors 220Ω                      | R1–R9          | €0.05  | €0.45         |
| 2      | Resistors 1kΩ                       | R10–R11        | €0.05  | €0.10         |
| 1      | Passive buzzer                      | BZ1            | €1.50  | €1.50         |
| 1      | MH breadboard power supply module   | PS1            | €2.50  | €2.50         |
| 3      | HC-SR04 ultrasonic sensors          | U1–U3          | €2.00  | €6.00         |
| 1      | ESP32-S3-DevKitC-1                  | ESP1           | €12.00 | €12.00        |
| 7      | Green LEDs                          | LEDG1–LEDG7    | €0.10  | €0.70         |
| 7      | Red LEDs                            | LEDR1–LEDR7    | €0.10  | €0.70         |
| 3      | Orange LEDs                         | LEDO1–LEDO3    | €0.10  | €0.30         |
| 3      | NPN Transistor 2N3904               | Q1–Q3          | €0.20  | €0.60         |
| 1      | SN74HC595N Shift Register           | S1             | €1.20  | €1.20         |
|        |                                     |                |        |               |
|        | **Total Price**                     |                |        | **€26.05**    |

---


Shift Registers - SparkFun Learn. (z.d.). Geraadpleegd op 26 mei 2026, van https://learn.sparkfun.com/tutorials/shift-registers/all

Makwana, S. (2026, 7 maart). Why the ESP32-S3 is the best $8 you’ll ever spend on your smart home. XDA. https://www.xda-developers.com/why-the-esp32-s3-is-the-best-8-youll-ever-spend-on-your-smart-home/


ESP32-S3. (2024, 15 oktober). Espressif Systems. Geraadpleegd op 26 mei 2026, van https://www.espressif.com/en/products/socs/esp32-s3

Bot verification. (2024, 1 maart). Geraadpleegd op 26 mei 2026, van https://www.acebott.com/nl/stem-blogs/esp32-vs-arduino-what-is-different/

De Bakker, B. (2026, 6 januari). How to use an HC-SR04 Ultrasonic Distance Sensor with Arduino. Makerguides.com. Geraadpleegd op 26 mei 2026, van https://www.makerguides.com/hc-sr04-arduino-tutorial/

Prabhu, S. (2026, 20 januari). In-Depth: How 74HC595 Shift Register Works & Interface with Arduino. Last Minute Engineers. Geraadpleegd op 26 mei 2026, van https://lastminuteengineers.com/74hc595-shift-register-arduino-tutorial/

Transistors - SparkFun Learn. (z.d.). Geraadpleegd op 26 mei 2026, van https://learn.sparkfun.com/tutorials/transistors/all