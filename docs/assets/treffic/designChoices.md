#  traffic light Design Choices smart heaven

| Information | Details |
|---|---|
| Made by | juniar developer enbaded and robitcs engeneer |
| Date | 07-05-2026 |
| Version | 0.4 |
| Classification | Public |
| Client | Mayor of the City |
| Company | Smart Heaven |

# Table of Contents

# Table of Contents

1. [Introduction](#1-introduction)  
   1.1 [Problem Analysis](#11-problem-analysis)  
   1.2 [Main- and Sub-Questions](#12-main--and-sub-questions)

2. [ESP32-S3 Microcontroller](#2-esp32-s3-microcontroller)  
   2.1 [Introduction](#21-introduction)  
   2.2 [Content](#22-content)  
   2.3 [Sub Conclusion](#23-sub-conclusion)

3. [Ultrasonic Sensor](#3-ultrasonic-sensor)  
   3.1 [Introduction](#31-introduction)  
   3.2 [Content](#32-content)  
   3.3 [Sub Conclusion](#33-sub-conclusion)

4. [Shift Register](#4-shift-register)  
   4.1 [Introduction](#41-introduction)  
   4.2 [Content](#42-content)  
   4.3 [Sub Conclusion](#43-sub-conclusion)

5. [Transistor](#5-transistor)  
   5.1 [Introduction](#51-introduction)  
   5.2 [Content](#52-content)  
   5.3 [Sub Conclusion](#53-sub-conclusion)

6. [Passive Buzzer](#6-passive-buzzer)  
   6.1 [Introduction](#61-introduction)  
   6.2 [Content](#62-content)  
   6.3 [Sub Conclusion](#63-sub-conclusion)

7. [LEDs](#7-leds)  
   7.1 [Introduction](#71-introduction)  
   7.2 [Content](#72-content)  
   7.3 [Sub Conclusion](#73-sub-conclusion)

8. [Smart Traffic Light System Design](#8-smart-traffic-light-system-design)  
   8.1 [Schematic of Traffic Light System](#81-schematic-of-traffic-light-system)  
   8.2 [Bill of Materials](#82-bill-of-materials)

9. [Conclusion](#9-conclusion)  
   9.1 [ESP32-S3 Microcontroller](#91-esp32-s3-microcontroller)  
   9.2 [Ultrasonic Sensors](#92-ultrasonic-sensors)  
   9.3 [Shift Register](#93-shift-register)  
   9.4 [Transistors](#94-transistors)  
   9.5 [Passive Buzzer](#95-passive-buzzer)  
   9.6 [LED 5MM](#96-led-5mm)  
   9.7 [Smart Traffic Light System Design](#97-smart-traffic-light-system-design)  
   9.8 [Final Conclusion](#98-final-conclusion)

10. [Recommendation](#10-recommendation)

11. [References](#11-references)


## 1. Introduction

This document is intended for embedded engineers, junior developers, and Smart City researchers interested in the design and implementation of intelligent traffic systems.

This document describes the design decisions behind the Smart Traffic Light System developed for the Smart Heaven Smart City project.
## 1.1 Problem Analysis
Modern cities increasingly rely on intelligent traffic systems to improve traffic flow, increase road safety, and reduce unnecessary waiting times. Traditional traffic light systems often operate using static timing schedules that do not adapt to real-time traffic conditions. As a result, these systems can contribute to traffic congestion, inefficient traffic flow, and increased air pollution.

The purpose of this project is to design a smart traffic light system capable of responding dynamically to traffic conditions through the use of embedded hardware and sensor technology. The system uses ultrasonic sensors to detect vehicles and an ESP32-S3 microcontroller to process sensor data and control the traffic lights accordingly. Additionally, a 74HC595 shift register is integrated into the system to efficiently manage multiple outputs while reducing the number of GPIO pins required on the microcontroller. It also helps with power management and makes the use of an external power supply possible. Additionally, three transistors are used for the external power supply.

During the development process, multiple design approaches were evaluated, including breadboard prototypes, perfboard implementations, and professional schematic development using KiCad. These design iterations were necessary to improve system reliability, readability, maintainability, and scalability.


## 1.2 Main- and Sub-Questions
The following main question is central within this design research:

Why is this system the best option for a Smart City environment?

To answer this main question, the following subquestions are defined:

1. Why is the ESP32-S3 microcontroller a suitable choice for this system?

2. Why are ultrasonic sensors used for vehicle detection within the traffic system?

3. Why are a shift register and transistors integrated into the hardware architecture?

4. Why is a passive buzzer used within the hardware architecture?
   
5. Why are 5mm LED's used into the hardware architecture?
   
6. How are the selected hardware components integrated and used within the final smart traffic light system design?

## 2. ESP32-S3 Microcontroller
  ### 2.1 Introduction
The ESP32 microcontroller was selected as the main processing unit for the smart traffic light system because of its processing capabilities, flexibility, and suitability for embedded Smart City applications.
  ### 2.2 Content
The system requires continuous sensor measurements, traffic light control, timing management, and scalable communication between multiple hardware components. To support these requirements, the microcontroller must provide sufficient processing power, reliable GPIO control, and support for real-time embedded applications (Makwana, 2026).

The ESP32 provides multiple advantages for this type of system:

- A high number of GPIO pins for sensor and LED integration
- Dual-core processing capabilities
- Integrated Wi-Fi and Bluetooth connectivity
- Support for real-time embedded applications
- Low power consumption
- Compatibility with Arduino IDE and PlatformIO
- Strong community and library support

(ESP32-S3, 2024)

Compared to simpler microcontrollers such as the Arduino Uno, the ESP32 offers significantly more processing power, expandability, and integrated wireless communication capabilities. Unlike the Arduino Uno, which requires an additional Wi-Fi module for wireless connectivity, the ESP32 already includes built-in Wi-Fi and Bluetooth functionality. This makes the ESP32 more suitable for Smart City environments where systems may continue to grow in complexity and require reliable wireless communication between devices (Bot Verification, 2024).

During development, several limitations were also identified. The ESP32 operates on 3.3V logic levels, which requires careful integration with external hardware components and sensors. To prevent instability and power-related issues, an external power supply was used so that the sensors, LEDs, and other hardware components were powered independently rather than directly through the ESP32 itself. This improved the overall reliability and stability of the system.

#### 2.3 Sub Conclusion

The ESP32 proved to be a reliable and scalable microcontroller for the smart traffic light system. Its processing power, large number of GPIO pins, and built-in Wi-Fi and Bluetooth functionality make it more suitable for Smart City applications than simpler microcontrollers such as the Arduino Uno.

Although the ESP32 operates on 3.3V logic levels, the use of an external power supply improved the overall stability and reliability of the system. Overall, the ESP32 provided a flexible and future-oriented solution for the project.

## 3. Ultrasonic Sensor

### 3.1 Introduction

The HC-SR04 ultrasonic sensor was selected for the smart traffic light system because it provides a simple and cost-effective method for detecting vehicles and measuring distance in real time. 
### 3.2 Content

The purpose of the sensor within the system is to detect the presence of vehicles waiting for the traffic light.

The HC-SR04 operates by transmitting ultrasonic sound waves and measuring the time required for the signal to return after reflecting off an object. Based on this time difference, the distance between the sensor and the detected object can be calculated. This allows the system to identify whether vehicles are present within a predefined detection range (De Bakker, 2026).

Several advantages influenced the selection of the HC-SR04 sensor:

- Real-time distance measurement
- Low hardware cost
- Simple integration with the ESP32
- Reliable object detection for short-range applications
- Wide availability and strong community support

The sensor is particularly suitable for prototype Smart City applications because it allows fast testing and implementation without requiring expensive hardware solutions such as camera-based traffic analysis systems.

#### 3.3 Sub Conclusion

The HC-SR04 ultrasonic sensor is the best choice because it proved to be a suitable solution for real-time vehicle detection within the smart traffic light system. Its low cost, simple integration, and reliable short-range detection capabilities made it appropriate for embedded Smart City prototyping.

## 4. Shift Register


  ### 4.1 Introduction

The 74HC595 shift register was integrated into the smart traffic light system to expand the number of available output pins on the ESP32 microcontroller and to allow the LEDs to be powered through an external power supply instead of directly from the ESP32 itself.
  
  ### 4.2 Content
The traffic light system requires multiple LEDs to represent traffic states such as red, orange, and green for all traffic lanes. To control all the LEDs on the ESP32 would require a large number of GPIO pins, which reduces scalability and limits future hardware expansion.

The 74HC595 shift register solves this problem by allowing multiple outputs to be controlled using only a small number of ESP32 pins. The ESP32 sends serial data to the shift register, after which the shift register converts the serial input into parallel outputs that control the LEDs (Prabhu, 2026).

Several advantages influenced the selection of the 74HC595 shift register:

- Reduces GPIO usage on the ESP32
- Improves hardware scalability
- Simplifies wiring complexity
- Allows multiple LEDs to be controlled efficiently
- Cost-effective and widely available

(Shift Registers - SparkFun Learn, z.d.)

#### 4.3 Sub Conclusion

The 74HC595 shift register is the best choice because it proved to be an effective solution for expanding the output capabilities of the ESP32. By reducing GPIO usage and simplifying hardware expansion, the shift register improved the scalability and maintainability of the smart traffic light system.

## 5. Transistor

  ### 5.1 Introduction

N2222 transistors were integrated into the smart traffic light system to control the LEDs using an external power supply instead of powering them directly through the ESP32 or the 74HC595 shift register.

  ### 5.2 Content

Although the shift register can be expanded by chaining multiple 74HC595 chips together, using N2222 transistors provided a simpler and more cost-effective solution for switching the LEDs on and off. The transistors function as electronic switches, allowing the ESP32 and shift register to control higher current loads without placing additional power demands on the microcontroller.

This approach improved the overall reliability and stability of the system by reducing the electrical load on the ESP32 GPIO pins and allowing the LEDs to operate independently from the microcontroller power supply (Transistors - SparkFun Learn, z.d.).

#### 5.3 Sub Conclusion

The integration of N2222 transistors is the best choice because it improved the power management and stability of the smart traffic light system. By using the transistors as switches for the external power supply, the ESP32 was protected from additional power load while maintaining reliable LED control.

## 6. Passive Buzzer

  ### 6.1 Introduction
A passive buzzer was integrated into the smart traffic light system to provide audible feedback and warning signals for pedestrians and traffic events.

  ### 6.2 Content
The buzzer is controlled by the ESP32 and can generate different tones and sound patterns depending on the system state. Unlike an active buzzer, a passive buzzer requires a signal frequency generated by the microcontroller, allowing more flexibility in creating custom sounds and warning signals.

The passive buzzer was selected because it provides several advantages:


- Low power consumption
- Simple integration with the ESP32
- Ability to generate different tones and melodies
- Cost-effective solution for audio feedback
- Suitable for embedded warning systems

Within the smart traffic light system, the buzzer can be used to indicate pedestrian crossing states or system notifications. This improves interaction between the system and its users by adding an additional layer of feedback besides visual LED indicators.

  ### 6.3 Sub Conclusion

The passive buzzer is the best choice because it provided a simple and effective method for adding audible feedback to the smart traffic light system. Its flexibility, low cost, and compatibility with the ESP32 made it suitable for Smart City prototype applications.

## 7. LEDs

  ### 7.1 Introduction
5mm LEDs were selected for the smart traffic light system to visually represent the different traffic states such as red, orange, and green.
  ### 7.2 Content
The LEDs function as the primary visual output of the system and indicate whether vehicles should stop, prepare to stop, or continue driving. Multiple LEDs are required because the system simulates several traffic lanes and traffic light states simultaneously.

The 5mm LEDs were selected because they provide several advantages for embedded prototype systems:

- Low power consumption
- Easy integration with the ESP32 and shift register
- High visibility and clear colour distinction
- Low hardware cost
- Wide availability

### 7.3 Sub Conclusion
The 5mm LEDs are the best choice because it proved to be an effective solution for visually representing traffic states within the smart traffic light system. Their low cost, low power consumption, and easy integration made them suitable for Smart City prototype applications.S

## 8. Smart Traffic Light System Design 
### 8.1 Schematic of Traffic Light System 
   #### Introduction
In this schematic, you can see the smart traffic light system. The system is designed for students, developers, and researchers who want to explore how intelligent traffic systems operate.

  #### Why KiCad 
KiCad was used for the schematic design because it provides a more professional and organised way of designing electronic circuits compared to simpler tools such as Fritzing. As the smart traffic light system became more complex, KiCad improved the readability, scalability, and maintainability of the design. Additionally, KiCad supports PCB development, making it easier to transition from a prototype to a final professional hardware solution.



![Design](./teffic%20design2.png)

The ESP32 processes input from multiple HC-SR04 ultrasonic sensors and controls the LED traffic lights accordingly. Based on real-time distance measurements, the system detects traffic presence and makes decisions based on this data.

This allows the ESP32 to control multiple traffic lights efficiently while using only a limited number of GPIO pins and allows the LEDs to be powered through an external power supply instead of directly from the ESP32 itself.

With this system, users can study and test how traffic lights respond to real-time conditions. This makes the design suitable for learning, experimentation, and the development of smarter and more adaptive traffic solutions.

### Sub Conclusion

By combining these components into a single hardware design created in KiCad, the system became more organised, maintainable, scalable, and suitable for future Smart City development and experimentation.


---

### 8.2 Bill of Materials
| Ref      | Component                  | Description | Qty | Unit Price | Sub Total | Datasheet | Purchase Link |
|----------|----------------------------|-------------|-----|------------|------------|------------|----------------|
| R1–R9    | 220Ω Resistor              | A resistor is an electrical component used to limit the flow of current within a circuit. | 9   | €0.11      | €0.99 | [PDF](https://www.mouser.com/datasheet/2/414/GP-1671375.pdf?srsltid=AfmBOopWvhW_OGMdwbrD3aJO_eLrDeGEeF3JTRwTHqfBNvjfZO7czM_R) | [Buy](https://www.amazon.nl/Innfeeltech-Tolerantie-Metaalfilmweerstand-Project-Experimenten/dp/B0CL6NHTB2/ref=pd_sbs_d_sccl_2_7/261-6222117-5147347?pd_rd_w=BVvsF&content-id=amzn1.sym.6daa5e17-8bfe-4c78-bcdc-d2cf42b4d704&pf_rd_p=6daa5e17-8bfe-4c78-bcdc-d2cf42b4d704&pf_rd_r=BH62YHYJSEK2ZNAHCSYM&pd_rd_wg=cUXNO&pd_rd_r=cadf9251-5676-43a4-9e66-3abeeb7325e3&pd_rd_i=B0CL6MKWVF&th=1) |
| R10–R11  | 1kΩ Resistor               | A resistor is an electrical component used to control and reduce electrical current in a circuit. | 2   | €0.11      | €0.22 | [PDF](https://www.mouser.com/datasheet/2/414/GP-1671375.pdf?srsltid=AfmBOopWvhW_OGMdwbrD3aJO_eLrDeGEeF3JTRwTHqfBNvjfZO7czM_R) | [Buy](https://www.amazon.nl/Innfeeltech-Tolerantie-Metaalfilmweerstand-Project-Experimenten/dp/B0CL6NHTB2/ref=pd_sbs_d_sccl_2_7/261-6222117-5147347?pd_rd_w=BVvsF&content-id=amzn1.sym.6daa5e17-8bfe-4c78-bcdc-d2cf42b4d704&pf_rd_p=6daa5e17-8bfe-4c78-bcdc-d2cf42b4d704&pf_rd_r=BH62YHYJSEK2ZNAHCSYM&pd_rd_wg=cUXNO&pd_rd_r=cadf9251-5676-43a4-9e66-3abeeb7325e3&pd_rd_i=B0CL6MKWVF&th=1) |
| BZ1      | Passive Buzzer             | A passive buzzer is an audio component capable of generating tones and sound signals when driven by a frequency signal. | 1   | €1.20      | €1.20 | [PDF](https://product.tdk.com/en/system/files/dam/doc/product/sw_piezo/sw_piezo/piezo-buzzer/catalog/piezoelectronic_buzzer_ps_en.pdf) | [Buy](https://www.kiwi-electronics.com/nl/passieve-buzzer-12-x-8-5mm-3v-5v-3664?country=NL&utm_term=3664&gad_source=1&gad_campaignid=19763718639&gclid=CjwKCAjwrNrQBhBjEiwAoR4VO6pTaCs_hm8gw9hcs3vjiC0sOXuYoqNp8e4VY67xWa4hItVOP2A5SBoCW9MQAvD_BwE) |
| PS1      | Breadboard Power Module    | A breadboard power module supplies regulated voltage to breadboard-based prototype circuits. | 1   | €2.17      | €2.17 | [PDF](https://components101.com/sites/default/files/component_datasheet/MB102-Datasheet.pdf) | [Buy](https://www.kiwi-electronics.com/nl/breadboard-stroomvoorziening-3v3-5v-2946?country=NL&utm_term=2946&gad_source=1&gad_campaignid=19763718639&gclid=CjwKCAjwrNrQBhBjEiwAoR4VO1Yir38K__EworKRbpgNPcgtY6SDBCpUtySVAxfp_rQ0C0FeJJkOHxoCS_kQAvD_BwE) |
| U1–U3    | HC-SR04 Ultrasonic Sensor  | An ultrasonic sensor measures distance by sending ultrasonic sound waves and detecting their reflection. | 3   | €2.89      | €8.67 | [PDF](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf) | [Buy](https://www.otronic.nl/nl/hc-sr04-ultrasonische-afstandssensor.html?source=googlebase&gad_source=1&gad_campaignid=19639985996&gclid=CjwKCAjwrNrQBhBjEiwAoR4VO18Vn6LtVzYYUSxXeFs5Hg1MFOU5I6QZgN7gANrGiM5ainMV74euzhoCs3kQAvD_BwE) |
| ESP1     | ESP32-S3-DevKitC-1         | The ESP32-S3 is a dual-core microcontroller with integrated Wi-Fi and Bluetooth designed for embedded and IoT applications. | 1   | €10.00     | €10.00 | [PDF](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf) | [Buy](https://www.amazon.nl/WROOM-1-N16R8-ESP32-S3-DevKitC-1-ontwikkelingsboards-Bluetooth-compatibel/dp/B0FYFF8CB2/ref=asc_df_B0FYFF8CB2?mcid=79e46edd31f033aebcc12ebe05dcad1f&tag=nlshogostdde-21&linkCode=df0&hvadid=798637274048&hvpos=&hvnetw=g&hvrand=18188809871131463031&hvpone=&hvptwo=&hvqmt=&hvdev=c&hvdvcmdl=&hvlocint=&hvlocphy=9065189&hvtargid=pla-2456655857519&psc=1&hvocijid=18188809871131463031-B0FYFF8CB2-&hvexpln=0&gad_source=1) |
| LEDG1–7  | Green LED 5mm              | A green LED is a semiconductor light source used for visual status and signal indication. | 7   | €0.27      | €1.89 | [PDF](https://www.kingbrightusa.com/images/catalog/SPEC/WP7113GD.pdf) | [Buy](https://www.123-3d.nl/123-3D-Led-5-mm-groen-i356.html) |
| LEDR1–7  | Red LED 5mm                | A red LED is an electronic light component commonly used for warning and status indication. | 7   | €0.27      | €1.89 | [PDF](https://www.kingbrightusa.com/images/catalog/SPEC/WP7113ID.pdf) | [Buy](https://www.123-3d.nl/123-3D-Led-5-mm-rood-i358.html?utm_source=google&utm_medium=cpc&utm_campaign=PPC-SEA-NL-Google-Shopping-B-All-Segments-Parts-CPA-02-00&gad_source=1&gad_campaignid=21210685374&gclid=CjwKCAjwrNrQBhBjEiwAoR4VO7zSirPHyalr_oRJmrLDFSsg439KfcqdQutxTEgfg6V-6xWu1eIkMBoCdNsQAvD_BwE) |
| LEDO1–3  | Orange LED 5mm             | An orange LED is a light-emitting diode used to visually represent transition or warning states. | 3   | €0.18      | €0.54 | [PDF](https://www.kingbrightusa.com/images/catalog/SPEC/WP7113YD.pdf) | [Buy](https://www.reichelt.com/nl/nl/shop/product/led_5_mm_bedraad_oranje_250_mcd_25_-230912?PROVID=2809&gad_source=1&gad_campaignid=18142433251&gclid=CjwKCAjwrNrQBhBjEiwAoR4VO83R8YWvxZmQLSQjLH8osWUyHamyCX3DE81rNC9HDGkjVroQkf-4MxoCE9AQAvD_BwE) |
| Q1–Q3    | 2N2222 NPN Transistor      | A transistor is a semiconductor component used for switching or amplifying electrical signals. | 3   | €0.25      | €0.75 | [PDF](https://www.onsemi.com/pdf/datasheet/2n3903-d.pdf) | [Buy](https://nl.mouser.com/ProductDetail/onsemi/PN2222ABU?qs=UMEuL5FsraBJOIjLOc%2FtCA%3D%3D&mgh=1&utm_id=20331598300&utm_source=google&utm_medium=cpc&utm_marketing_tactic=emeacorp&gad_source=1&gad_campaignid=20327123918&gclid=CjwKCAjwrNrQBhBjEiwAoR4VOxlW0PN-t4IRbZa5cIbYU5FuEAhf_nGriWvIMcznE4kNyBagsrgyZxoC-xIQAvD_BwE) |
| S1       | SN74HC595N Shift Register  | A shift register is an integrated circuit used to expand digital outputs using serial communication. | 1   | €0.80      | €0.80 | [PDF](https://www.ti.com/lit/ds/symlink/sn74hc595.pdf) | [Buy](https://www.otronic.nl/nl/74hc595-8-bit-shift-register-schuifregister-ic.html?source=googlebase&gad_source=1&gad_campaignid=19639985996&gclid=CjwKCAjwrNrQBhBjEiwAoR4VOxT4pcWujaCLz1kwNeI-xYpzodCLafgRFZ8uBrv80ZmvAx9092B9tBoC-osQAvD_BwE) |
|          |                            |             |     | **Total Price** | **€29.23** | | |


## 9. Conclusion

To answer the main question, the research shows that the selected hardware components all contribute to creating a reliable, scalable, and efficient smart traffic light system for Smart City environments. Each component was selected because it solves a specific technical challenge within the system.

### 9.1 ESP32-S3 Microcontroller

As discussed in chapter 2, the ESP32-S3 was selected because it provides sufficient processing power, integrated Wi-Fi and Bluetooth connectivity, and support for real-time embedded applications. Compared to simpler microcontrollers such as the Arduino Uno, the ESP32-S3 offers better scalability and does not require additional wireless communication modules. However, because the ESP32 operates on 3.3V logic levels, an external power supply was required to improve system stability and prevent power-related issues.

### 9.2 Ultrasonic Sensors

As discussed in chapter 3, the HC-SR04 ultrasonic sensors were used to detect vehicles in real time. These sensors provide a simple and cost-effective solution for measuring distance and detecting traffic presence. Although ultrasonic sensors can be affected by environmental conditions, they proved to be reliable enough for prototype Smart City applications.

### 9.3 Shift Register

As discussed in chapter 4, the 74HC595 shift register was integrated to reduce the number of GPIO pins required on the ESP32. This improved hardware scalability and allowed multiple LEDs to be controlled efficiently. Additionally, the shift register supported the use of an external power supply for the traffic light LEDs.

### 9.4 Transistors

As discussed in chapter 5, the N2222 transistors were used as electronic switches to allow the LEDs to operate using an external power supply instead of directly from the ESP32. This reduced the electrical load on the microcontroller and improved the overall reliability and stability of the system.

### 9.5 Passive Buzzer

As discussed in chapter 6, the passive buzzer was added to provide audible feedback and warning signals within the system. Because a passive buzzer allows different tones and sound patterns to be generated, it provided a flexible and low-cost solution for audio notifications.

### 9.6 LED 5MM

As discussed in chapter 7, the 5mm LEDs were selected because they provide a simple, low-cost, and effective method for visually representing traffic states within the smart traffic light system. Their clear colour indication and easy integration made them suitable for prototype Smart City applications.

### 9.7 Smart Traffic Light System Design 
As discussed in chapter 8, the final system design combines the ESP32-S3, ultrasonic sensors, LEDs, shift register, transistors, and passive buzzer into a single scalable smart traffic light system. The use of KiCad improved the readability, maintainability, and organisation of the hardware design, making the system more suitable for future Smart City development and experimentation.

### 9.8 Final Conclusion

Overall, the results show that the combination of the ESP32-S3, ultrasonic sensors, shift register, transistors, passive buzzer, and LEDs created a stable and scalable smart traffic light system suitable for Smart City applications. By using external power management and scalable hardware design, the system became more reliable, maintainable, and future-oriented for further development and experimentation.

## 10. Recommendation

Based on the conclusions and identified design trade-offs within this research, the following recommendations are made for future versions of the smart traffic light system.

- Use scalable hardware architectures and modular system designs, because Smart City systems may continue to expand with additional traffic lanes, sensors, and communication systems.

- Use external power supplies for LEDs and other hardware components, because this reduces the electrical load on the ESP32 and improves overall system stability and reliability.

- Continue using scalable GPIO expansion solutions such as shift registers, because the number of required outputs may increase as the system becomes more advanced.

- Consider integrating wireless communication between multiple traffic light systems, because the ESP32-S3 already provides built-in Wi-Fi and Bluetooth capabilities suitable for Smart City communication.

- Continue testing the system under different environmental conditions, because factors such as weather and object positioning can influence ultrasonic sensor measurements and overall system performance.

- Design the system with future scalability in mind, because Smart City environments may require additional sensors, monitoring systems, and traffic management features over time.

## 11. References 



Shift Registers - SparkFun Learn. (z.d.). Geraadpleegd op 26 mei 2026, van https://learn.sparkfun.com/tutorials/shift-registers/all

Makwana, S. (2026, 7 maart). Why the ESP32-S3 is the best $8 you’ll ever spend on your smart home. XDA. https://www.xda-developers.com/why-the-esp32-s3-is-the-best-8-youll-ever-spend-on-your-smart-home/


ESP32-S3. (2024, 15 oktober). Espressif Systems. Geraadpleegd op 26 mei 2026, van https://www.espressif.com/en/products/socs/esp32-s3

Bot verification. (2024, 1 maart). Geraadpleegd op 26 mei 2026, van https://www.acebott.com/nl/stem-blogs/esp32-vs-arduino-what-is-different/

De Bakker, B. (2026, 6 januari). How to use an HC-SR04 Ultrasonic Distance Sensor with Arduino. Makerguides.com. Geraadpleegd op 26 mei 2026, van https://www.makerguides.com/hc-sr04-arduino-tutorial/

Prabhu, S. (2026, 20 januari). In-Depth: How 74HC595 Shift Register Works & Interface with Arduino. Last Minute Engineers. Geraadpleegd op 26 mei 2026, van https://lastminuteengineers.com/74hc595-shift-register-arduino-tutorial/

Transistors - SparkFun Learn. (z.d.). Geraadpleegd op 26 mei 2026, van https://learn.sparkfun.com/tutorials/transistors/all

Light-Emitting Diodes (LEDs) - SparkFun Learn. (z.d.). Geraadpleegd op 27 mei 2026, van https://learn.sparkfun.com/tutorials/light-emitting-diodes-leds/all