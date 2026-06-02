| Information | Details |
|---|---|
| Made by | junior developer embedded and robotics engineer |
| Date | 02-06-2026 |
| Version | 0.1|
| Classification | Public |
| Client | Mayor of the City |
| Company | Smart Heaven |


# Smart Traffic Light System – Sensor Recommendation Report

## Table of Contents

1. [Introduction](#1-introduction)  
   1.1 [Problem Analysis](#11-problem-analysis)  
   1.2 [Main and Sub Questions](#12-main-and-sub-questions)  

2. [Advantages and disadvantages](#2-vehicle-detection-technologies)  
   2.1 [Introduction](#21-introduction)  
   2.2 [Inductive Loop Sensors](#22-inductive-loop-sensors)  
   2.3 [Ultrasonic Sensors](#23-ultrasonic-sensors)  
   2.4 [Camera Detection Systems](#24-camera-detection-systems)  
   2.5 [Partial Conclusion](#25-partial-conclusion)  

3. [Which sensor best meets the requirements of the Smart Traffic Light System?](#3-traffic-light-control)  
   3.1 [Introduction](#31-introduction)  
   3.2 [Direct GPIO Control](#32-direct-gpio-control)  
   3.3 [Shift Register Control](#33-shift-register-control)  
   3.4 [Partial Conclusion](#34-partial-conclusion)  

4. [Conclusion](#4-hardware-reliability)  
   4.1 [Introduction](#41-introduction)  
   4.2 [Breadboard](#42-breadboard)  
   4.3 [Perfboard](#43-perfboard)  
   4.4 [Printed Circuit Board PCB](#44-printed-circuit-board-pcb)  
   4.5 [Partial Conclusion](#45-partial-conclusion)  


# 1. Introduction

I am a Junior Developer Embedded and Robotics Engineer at Smart Heaven. This advice report is intended for the Mayor of the City. The purpose of this report is to determine which sensor should be used in the Smart Traffic Light System.

A Smart Traffic Light System depends on accurate vehicle detection to make traffic decisions. Different sensor technologies can be used to detect vehicles, each with its own advantages and disadvantages. The choice of sensor affects the reliability, cost, maintenance, and scalability of the system.

This report evaluates three sensor technologies: inductive loops, ultrasonic sensors, and camera detection systems. Based on the findings, a recommendation will be provided for future implementation of the Smart Traffic Light System within a Smart City environment.

## 1.1 Problem Analysis

The Smart Traffic Light System requires a reliable method for detecting vehicles. Without accurate vehicle detection, the system cannot correctly adjust traffic lights based on current traffic conditions. This may lead to increased waiting times, reduced traffic flow, and inefficient operation of the intersection.

Several sensor technologies are available for vehicle detection. However, not every sensor is equally suitable for a Smart City environment. Factors such as installation complexity, maintenance requirements, reliability, scalability, and cost must all be considered before selecting a sensor technology.

Therefore, it is important to determine which sensor technology is the most suitable choice for the Smart Traffic Light System and which option should be recommended for future implementation within the city.
---
# 2. Main- and Sub-Questions
## 2.1 Main Question

Which sensor should be recommended for the future implementation of the Smart Traffic Light System in the city?

## 2.2 Sub-Questions

1. What are the advantages and disadvantages of inductive loop sensors, ultrasonic sensors, and camera detection systems?

2. Which sensor best meets the requirements of the Smart Traffic Light System?

3. Which sensor should be recommended for future implementation in the city?

# 3. Advantages and disadvantages.
As discussed in the Traffic Light Analysis Report, three sensor technologies were identified as potential solutions for vehicle detection within the Smart Traffic Light System: inductive loop sensors, ultrasonic sensors, and camera detection systems. Each of these technologies offers different advantages and disadvantages regarding reliability, installation complexity, maintenance, scalability, and cost.

To determine which sensor should be recommended for future implementation of the Smart Traffic Light System, the three sensor technologies will be evaluated and compared in more detail.


## 3.1 Inductive Loop Sensors
---
Inductive loop sensors are one of the most commonly used vehicle detection technologies in professional traffic management systems. The system consists of a wire loop installed underneath the road surface that generates a magnetic field. When a vehicle passes over the loop, the magnetic field changes, allowing the system to detect the presence of the vehicle (Eberle Design Inc., 2004).


### Advantages

- Highly reliable vehicle detection.
- Widely used in real-world traffic management systems.
- Accurate detection of vehicles, including vehicles that are standing still.
- Proven technology that has been used for many years in traffic control applications.

### Disadvantages

- Installation requires cutting into the road surface.
- Maintenance and replacement can disrupt traffic operations.
- Difficult and expensive to modify after installation.
- Only detects the presence of vehicles and provides limited additional traffic information.

Inductive loop sensors provide highly reliable vehicle detection and are commonly used in professional traffic systems. However, the installation and maintenance costs are relatively high because the sensors must be embedded in the road surface. As a result, inductive loop sensors are well suited for permanent traffic installations but are less suitable for low-cost prototypes and experimental Smart City projects.

## 3.2 Ultrasonic Sensors

Ultrasonic sensors detect objects by emitting high-frequency sound waves and measuring the time required for the echo to return. Using this information, the sensor can calculate the distance between itself and an object. In a Smart Traffic Light System, ultrasonic sensors can be used to detect the presence of vehicles at an intersection.

Unlike inductive loop sensors, ultrasonic sensors do not need to be installed underneath the road surface. This makes them easier to install and maintain. Because of their low cost and simple implementation, ultrasonic sensors are commonly used in prototype and research projects.(MaxBotix Inc., z.d.)

### Advantages

- Low purchase and installation cost.
- Easy to install and replace.
- Does not require modifications to the road surface.
- Suitable for prototype development and testing.
- Can measure the distance between the sensor and a vehicle.

### Disadvantages

- Less accurate than inductive loop sensors.
- Limited detection range.
- Performance can be affected by environmental conditions.
- May experience measurement fluctuations.

Ultrasonic sensors provide a practical and affordable solution for vehicle detection. Although they are not as reliable as inductive loop sensors in all situations, they offer a good balance between cost, ease of installation, and functionality. This makes them particularly suitable for prototype development and Smart City research projects.

## 3.3 Camera Detection Systems

Camera detection systems use cameras and image processing software to monitor traffic conditions and detect vehicles. Unlike inductive loops and ultrasonic sensors, camera systems can collect a large amount of information about the traffic situation, including vehicle presence, traffic density, and vehicle movements.

Because a camera can monitor a larger area, a single camera system can often replace multiple traditional sensors. This makes camera detection a flexible solution for modern Smart City applications.(Chen, 2026)

### Advantages

- Can detect multiple vehicles simultaneously.
- Provides detailed traffic information.
- Covers a large area with a single sensor.
- Flexible and easy to reconfigure through software updates.
- Suitable for advanced Smart City applications.

### Disadvantages

- High implementation cost.
- Requires image processing hardware and software.
- Performance can be affected by weather conditions.
- Performance can be affected by lighting conditions.
- Raises privacy concerns because images are captured and processed.

Camera detection systems provide the most advanced traffic monitoring capabilities of the three technologies analysed. However, the increased functionality comes at the cost of higher complexity, higher implementation costs, and greater maintenance requirements. As a result, camera systems are often used in large-scale traffic management projects rather than low-cost prototype systems.


## 3.4 Sub Conclusion


   
The analysis of the three sensor technologies shows that each option has its own strengths and weaknesses.
#### Inductive loop sensors 
Inductive loop sensors provide highly reliable vehicle detection and are widely used in professional traffic management systems. However, they require road construction and have relatively high installation and maintenance costs. Although inductive loop sensors are well suited for large-scale traffic deployments, implementing them in the Smart Heaven miniature city is not practical because the roads would need to be modified to embed the sensors.

#### Ultrasonic sensors 
Ultrasonic sensors offer a low-cost and easy-to-install solution for vehicle detection. Although they are less accurate than inductive loop sensors and can be affected by environmental conditions, they provide sufficient functionality for prototype development and Smart City research projects.

#### Camera detection systems
Camera detection systems provide the most advanced traffic monitoring capabilities and can collect detailed traffic information. However, they require additional hardware and software, are more expensive to implement, and may be affected by weather and lighting conditions.

### Summery 
Based on this analysis, none of the sensors is perfect for every situation. Inductive loop sensors are better suited for permanent large-scale traffic installations, while ultrasonic sensors are more suitable for prototype development and experimentation. Camera detection systems provide advanced functionality but introduce additional complexity and costs.

Therefore, a direct comparison is required to determine which sensor best meets the requirements of the Smart Traffic Light System and should be recommended for future implementation.






Eberle Design Inc. (2004). Inductive Loop Detector Basics. Geraadpleegd op 2 juni 2026, van https://www.editraffic.com/wp-content/uploads/2023/07/Inductive-Loop-Detector-Basics.pdf


MaxBotix Inc. (z.d.). MaxBotix Ultrasonic Sensors. MaxBotix. Geraadpleegd op 2 juni 2026, van https://maxbotix.com/blogs/blog/how-ultrasonic-sensors-work


Chen, J. (2026, 19 mei). Detailed Guide About the Cameras on Top of Traffic Lights​. JACKWIN-Traffic|Road Safety And Parking Product Manufacturer in China. Geraadpleegd op 2 juni 2026, van https://jackwinsafety.com/what-are-the-cameras-on-top-of-traffic-lights/