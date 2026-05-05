scematic of treffic light systen 


in the scematic you can see a symulation of my smart trafficlight design. It is intended for use by students, developers, and researchers who want to explore how intelligent traffic systems work. the ESP32 processes input from multiple HC-SR04 ultrasonic sensors and controls the LED traffic lights accordingly. With this system, users can study and test how traffic lights can respond dynamically to real-time conditions, making it useful for learning, experimentation, and developing smarter traffic solutions.

![design](../assets/treffic/trafficv.2.png)

| Amount | Component |
|--------|-----------|
| 11 | Resistors 220Ω |
| 1 | Passive buzzer |
| 1 | MH breadboard power module supply module |
| 3 | HC-SR04 ultrasonic sensor |
| 1 | ESP32 |
| 7 | Green LED |
| 7 | red LED |
| 3 | orange LED |
|3|NPN Transistor 2N3904|
|1 |SN74HC595N|



v.2
  ss
Schematic of Traffic Light System

In this schematic, you can see the system of my smart traffic light design. The system is intended for use by students, developers, and researchers who want to explore how intelligent traffic systems work.

The ESP32 processes input from multiple HC-SR04 ultrasonic sensors and controls the LED traffic lights accordingly. Based on real-time distance measurements, the system can detect traffic presence and makes decisions based on this.

A 74HC595 is used to expand the number of output pins, allowing the ESP32 to control multiple traffic lights efficiently while using only a limited number of GPIO pins.

With this system, users can study and test how traffic lights can respond to real-time conditions. This makes the design suitable for learning, experimentation, and the development of smarter and more adaptive traffic solutions.


![design2](../assets/treffic/teffic%20design2.png)


## BON Bill of Materials
| Amount | Component | represents|
|--------|-----------|-----------|
| 9 | Resistors 220Ω | R |
|2|Resistors 1K|R|
| 1 | Passive buzzer |BZ1|
| 1 | MH breadboard power module supply module |power suply|
| 3 | HC-SR04 ultrasonic sensor |U|
| 1 | ESP32-S3-DevKitC-1 |ESP|
| 7 | Green LED |LED G|
| 7 | red LED | LED R|
| 3 | orange LED |LED O|
|3|NPN Transistor 2N3904|Q|
|1 |SN74HC595N|S|