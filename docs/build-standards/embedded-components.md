Here is an overview of all the embedded components that Gerald explained on 18 February 2026.

## ESP32-S3 (with male headers)
![esp32-s3](/docs/assets/Embedded-components%20assets/Esp32s.jpg)

A powerful microcontroller with Wi-Fi and Bluetooth.
It is used to control electronic projects.
Male headers are metal pins so you can plug it into a breadboard.

## ESP32-C3
A smaller ESP32 microcontroller with Wi-Fi and Bluetooth.
It is used for IoT (Internet of Things) projects. They got buttons for boot

## Breadboards
Solderless Breadboard (big & small)
Used to build circuits without soldering.
You can connect components easily and test your project. Power rails (+/) are connected horizontally below that vertically f

## Jumper Wires (Dupont Wires)
Used to connect components on a breadboard or to the ESP32.
•	Male to Male → both sides have a pin
•	Male to Female → one side has a pin, the other side has a hole
•	Female to Female → both sides have holes
They are used to connect power and signals.
•	Red = power (for example 3.3V or 5V)
•	Black = GND (0 volts)
•	Other colors = signal wires

# Motors

## Stepper motor with ULN2003AN motor controller
A motor that moves in small steps (very precise).
The ULN2003AN board controls the motor.

## SG90 Mini Servo
A small motor that can rotate to a specific angle (for example 0°–180°).
Often used in robots.

# Sensors with the LDR

## HC-SR04 Ultrasonic Sensor
Measures distance using sound waves.

## DHT11 Temperature & Humidity Sensor
Measures temperature and air humidity.
## PIR Sensor Module
Detects movement (used in alarm systems).
## KY-037 Sound Sensor
Detects sound (like clapping).
## MPU-6050
Measures acceleration and rotation (used in drones and balancing robots).
## Photoresistor (LDR)
Changes resistance depending on light.
Used to turn lights on/off automatically.


# Displays
## OLED Display
Small screen to show text or graphics. Black and white 
## 4-Digit 7-Segment Display
Shows numbers (like a digital clock).

# LEDs
Red, Green, Yellow, Blue, White LEDs
Used to produce light.

•	Long leg = positive (anode)

•	Short leg = negative (cathode)

•	Must use a resistor, otherwise it can break.

## RGB LED Strip (WS2812, 8 LEDs)
RGB LEDs can change color (Red, Green, Blue combined).
Each LED can be controlled individually.

# Power Supply
USB-C Breadboard Power Supply
Gives power (3.3V or 5V) to your breadboard.

# Electronic Components
## Push Buttons
Used to turn something on/off or send a signal.
Capacitors
## Store electrical energy.
Often used to filter signals or smooth power.
## Transistors (NPN / PNP)
Used as electronic switches or amplifiers.
They can control large power using a small signal.

# Resistors
•	220 Ohm ±1%

•	1k Ohm ±1%

•	10k Ohm ±1%

Resistors limit current in a circuit.
The color bands show the resistance value..

# Potentiometer (10k Ohm)
A variable resistor.
You can change the resistance by turning it.
Used to control volume, brightness, etc.

# Buzzers
## Active Buzzer
Has a built-in oscillator.
Makes sound when you connect DC power.
(Usually has a sticker on it.)
## Passive Buzzer
No built-in oscillator.
Needs a PWM signal to make sound.
(No sticker.)

# Laser Module (KY-008)
Small red laser diode module.
Used for light detection or simple laser projects.
