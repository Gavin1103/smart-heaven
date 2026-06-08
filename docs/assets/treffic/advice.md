
# Smart Traffic Light System – Sensor Recommendation Report
| Information | Details |
|---|---|
| Author | Hugo Janse, junior developer embedded and robotics engineer |
| Date | 02-06-2026 |
| Version | 0.2|
| Classification | Public |
| Client | Mayor of the City |
| Company | Smart Heaven |

## Table of Contents

1. [Introduction](#1-introduction)  
   1.1 [Problem Analysis](#11-problem-analysis)  

2. [Main- and Sub-Questions](#2-main--and-sub-questions)  
   2.1 [Main Question](#21-main-question)  
   2.2 [Sub-Questions](#22-sub-questions)  

3. [Advantages and Disadvantages of Vehicle Detection Sensors](#3-advantages-and-disadvantages-of-vehicle-detection-sensors)  
   3.1 [Inductive Loop Sensors](#31-inductive-loop-sensors)  
   3.2 [Ultrasonic Sensors](#32-ultrasonic-sensors)  
   3.3 [Camera Detection Systems](#33-camera-detection-systems)  
   3.4 [Sub Conclusion](#34-sub-conclusion)  

4. [Requirements of the Smart Traffic Light System](#4-requirements-of-the-smart-traffic-light-system)  
   4.1 [Comparison Table](#41-comparison-table)  
   4.2 [Cost Analysis](#42-cost-analysis)  
   4.3 [Reliability Analysis](#43-reliability-analysis)  
   4.4 [Installation and Maintenance Analysis](#44-installation-and-maintenance-analysis)  
   4.5 [Sub Conclusion](#45-sub-conclusion)  

5. [Conclusion](#5-conclusion)  
   5.1 [Advantages and Disadvantages of Vehicle Detection Sensors](#51-advantages-and-disadvantages-of-vehicle-detection-sensors)  
   5.2 [Recommended Sensor for the Smart Traffic Light System](#52-recommended-sensor-for-the-smart-traffic-light-system)  
   5.3 [Main Conclusion and Recommendation](#53-main-conclusion-and-recommendation)  

6. [Recommendation](#6-recommendation)  

7. [References](#7-references)


# 1. Introduction

 This advice report is intended for the Mayor of the City. The purpose of this report is to determine which sensor should be used in the Smart Traffic Light System.

A Smart Traffic Light System depends on accurate vehicle detection to make traffic decisions. Different sensor technologies can be used to detect vehicles, each with its own advantages and disadvantages. The choice of sensor affects the reliability, cost, maintenance, and scalability of the system.

The findings of [the Smart Traffic Light Analysis Report](../../features/traffic-light2.md) showed that inductive loop sensors, ultrasonic sensors, and camera detection systems are the most promising vehicle detection technologies for the Smart Traffic Light System. Therefore, this report evaluates and compares these technologies to determine which sensor should be recommended for future implementation within a Smart City environment. (Janse, 2026)




## 1.1 Problem Analysis

The Smart Traffic Light System requires a reliable method for detecting vehicles. Without accurate vehicle detection, the system cannot correctly adjust traffic lights based on current traffic conditions. This may lead to increased waiting times, reduced traffic flow, and inefficient operation of the intersection.

Several sensor technologies are available for vehicle detection. However, not every sensor is equally suitable for a Smart City environment. Factors such as installation complexity, maintenance requirements, reliability, scalability, and cost must all be considered before selecting a sensor technology.

Therefore, it is important to determine which sensor technology is the most suitable choice for the Smart Traffic Light System and which option should be recommended for future implementation within the city.

# 2. Main- and Sub-Questions

# 2. Main- and Sub-Questions

To determine which sensor should be recommended for the future implementation of the Smart Traffic Light System, a main question and several sub-questions were formulated. These questions provide structure for the research and ensure that all relevant sensor technologies are evaluated before a final recommendation is made.

## 2.1 Main Question

The main question of this report is:

**Which sensor should be recommended for the future implementation of the Smart Traffic Light System in the city?**

## 2.2 Sub-Questions

To answer the main question, several sub-questions were formulated. These sub-questions focus on the characteristics of the selected sensor technologies, their suitability for the Smart Traffic Light System, and their potential for future implementation within a Smart City environment.

1. How do inductive loop sensors, ultrasonic sensors, and camera detection systems differ in terms of advantages and disadvantages?

2. How do inductive loop sensors, ultrasonic sensors, and camera detection systems compare regarding the requirements of the Smart Traffic Light System?

3. How can the most suitable sensor technology be recommended for future implementation within the city?

# 3. Advantages and Disadvantages of Vehicle Detection Sensors.
As discussed in the Traffic Light Analysis Report(Janse, 2026), three sensor technologies were identified as potential solutions for vehicle detection within the Smart Traffic Light System: inductive loop sensors, ultrasonic sensors, and camera detection systems. Each of these technologies offers different advantages and disadvantages regarding reliability, installation complexity, maintenance, scalability, and cost.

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

Inductive loop sensors provide highly reliable vehicle detection and are commonly used in professional traffic systems. However, the installation and maintenance costs are relatively high because the sensors must be embedded in the road surface. As a result, inductive loop sensors are well suited for permanent traffic installations but are less suitable for low-cost prototypes and experimental Smart City projects (Eberle Design Inc., 2004).

## 3.2 Ultrasonic Sensors

Ultrasonic sensors detect objects by emitting high-frequency sound waves and measuring the time required for the echo to return. Using this information, the sensor can calculate the distance between itself and an object. In a Smart Traffic Light System, ultrasonic sensors can be used to detect the presence of vehicles at an intersection.

Unlike inductive loop sensors, ultrasonic sensors do not need to be installed underneath the road surface. This makes them easier to install and maintain. Because of their low cost and simple implementation, ultrasonic sensors are commonly used in prototype and research projects. (MaxBotix Inc., z.d.)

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

Ultrasonic sensors provide a practical and affordable solution for vehicle detection. Although they are not as reliable as inductive loop sensors in all situations, they offer a good balance between cost, ease of installation, and functionality. This makes them particularly suitable for prototype development and Smart City research projects (MaxBotix Inc., z.d.).

## 3.3 Camera Detection Systems

Camera detection systems use cameras and image processing software to monitor traffic conditions and detect vehicles. Unlike inductive loops and ultrasonic sensors, camera systems can collect a large amount of information about the traffic situation, including vehicle presence, traffic density, and vehicle movements.

Because a camera can monitor a larger area, a single camera system can often replace multiple traditional sensors. This makes camera detection a flexible solution for modern Smart City applications. (Chen, 2026)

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

Camera detection systems provide the most advanced traffic monitoring capabilities of the three technologies analysed. However, the increased functionality comes at the cost of higher complexity, higher implementation costs, and greater maintenance requirements. As a result, camera systems are often used in large-scale traffic management projects rather than low-cost prototype systems (Chen, 2026).


## 3.4 Sub Conclusion

The analysis of the three sensor technologies shows that each option has its own strengths and weaknesses.

#### Inductive loop sensors 
Inductive loop sensors provide highly reliable vehicle detection and are widely used in professional traffic management systems. However, they require road construction and have relatively high installation and maintenance costs. Although inductive loop sensors are well suited for large-scale traffic deployments, implementing them in the Smart Heaven miniature city is not practical because the roads would need to be modified to embed the sensors (Eberle Design Inc., 2004).

#### Ultrasonic sensors 
Ultrasonic sensors offer a low-cost and easy-to-install solution for vehicle detection. Although they are less accurate than inductive loop sensors and can be affected by environmental conditions, they provide sufficient functionality for prototype development and Smart City research projects (MaxBotix Inc., z.d.).

#### Camera detection systems
Camera detection systems provide the most advanced traffic monitoring capabilities and can collect detailed traffic information. However, they require additional hardware and software, are more expensive to implement, and may be affected by weather and lighting conditions (Chen, 2026).

### Summary
Based on this analysis, none of the sensors is perfect for every situation. Inductive loop sensors are better suited for permanent large-scale traffic installations, while ultrasonic sensors are more suitable for prototype development and experimentation. Camera detection systems provide advanced functionality but introduce additional complexity and costs (Janse, 2026).


### Conclusion

Based on the analysis, ultrasonic sensors are considered the most promising option for further evaluation. Although inductive loop sensors provide the highest reliability and camera detection systems offer the most advanced functionality, ultrasonic sensors provide the best balance between cost, installation complexity, maintenance requirements, and functionality. In addition, they can be implemented within the Smart Heaven miniature city without requiring modifications to the road infrastructure.

# 4. Requirements of the Smart Traffic Light System


As discussed in Chapter 3, inductive loop sensors, ultrasonic sensors, and camera detection systems all have different advantages and disadvantages. However, selecting the most suitable sensor requires more than simply listing their characteristics.

To determine which sensor best meets the requirements of the Smart Traffic Light System, the three technologies will be compared based on the most important criteria for this project. These criteria include cost, reliability, installation complexity, maintenance requirements, and suitability for prototype development.

By comparing the sensors using the same criteria, it becomes possible to identify which technology provides the best balance between functionality, practicality, and future scalability.

## 4.1 Comparison Table

To determine which sensor best meets the requirements of the Smart Traffic Light System, the three sensor technologies were compared using several important criteria. These criteria were selected because they directly influence the feasibility, reliability, and future scalability of the system.

The ratings shown in the table are relative comparisons between the three sensor technologies. They do not represent exact measurements or costs but indicate how each sensor performs compared to the other options within the context of this project.

The comparison presented in this chapter is based on the findings of the Smart Traffic Light Analysis Report (Janse, 2026) and the project requirements provided by the Mayor of the City.

| Requirement | Inductive Loop Sensor | Ultrasonic Sensor (HC-SR04) | Camera Detection System |
|---|---|---|---|
| Approximate Hardware Cost | €150 - €500 | €3 - €10 | €100 - €1000+ |
| Installation Complexity | High | Low | Medium |
| Reliability | High | Medium | Medium |
| Maintenance | Difficult | Easy | Medium |
| Prototype Suitability | Low | High | Low |
| Scalability | High | Medium | High |
| Traffic Information | Low | Medium | High |
| Road Modification Required | Yes | No | No |


The prices shown in this table are approximate market prices for commonly available products. The HC-SR04 ultrasonic sensor used in the Smart Traffic Light System typically costs between €3 and €10 per sensor. Inductive loop systems require specialised detection hardware and loop installation equipment, resulting in costs ranging from approximately €150 to €500. Camera detection systems vary significantly depending on the selected camera and processing capabilities and typically range from €100 to more than €1000 per unit (Eberle Design Inc., 2004; MaxBotix Inc., z.d.; Chen, 2026).

### Summary
The comparison shows that each sensor technology performs differently depending on the selected criterion. Inductive loop sensors provide the highest reliability but require modifications to the road infrastructure. Camera detection systems offer the most advanced traffic monitoring capabilities but are the most expensive and complex solution. Ultrasonic sensors provide a balance between functionality, simplicity, and cost, making them a strong candidate for the Smart Traffic Light System(Eberle Design Inc., 2004; MaxBotix Inc., z.d.; Chen, 2026).

## 4.2 Cost Analysis

Cost is an important factor when selecting a sensor technology for the Smart Traffic Light System. The purchase price of the sensor is only one part of the total cost. Installation, maintenance, and future expansion must also be considered.

#### Inductive loop sensors

Inductive loop systems typically cost between €150 and €500 per lane, depending on the detector hardware and installation requirements. In addition to the hardware costs, the sensors must be installed underneath the road surface, which requires road construction work and specialised equipment. As a result, the total implementation cost is relatively high (Eberle Design Inc., 2004).

#### Ultrasonic sensors

The HC-SR04 ultrasonic sensor used in this project typically costs between €3 and €10 per sensor. Installation is simple and does not require modifications to the road infrastructure. Because both the hardware and installation costs are low, ultrasonic sensors are particularly attractive for prototype development and pilot projects (MaxBotix Inc., z.d.).

#### Camera detection

Camera detection systems typically cost between €100 and more than €1000 per unit, depending on the camera specifications and image-processing capabilities. Additional costs may include networking infrastructure, software, and maintenance. Although camera systems provide advanced functionality, these benefits come at a significantly higher cost (Chen, 2026).

### Summary

From a cost perspective, ultrasonic sensors provide the most affordable solution, with typical hardware costs of only a few euros per sensor. Inductive loop systems require a significantly larger investment due to installation requirements, while camera systems are the most expensive option because of their hardware and software requirements (Eberle Design Inc., 2004; MaxBotix Inc., z.d.; Chen, 2026).


## 4.3 Reliability Analysis

Reliability is one of the most important requirements for a Smart Traffic Light System. The sensor must be able to consistently detect vehicles and provide accurate information to the traffic controller. Unreliable detection may result in incorrect traffic light decisions, reduced traffic flow, or unsafe situations.

#### Inductive loop sensors
Inductive loop sensors are generally considered the most reliable of the three technologies. Because the sensors are installed underneath the road surface, they are less affected by weather conditions and environmental influences. This makes them a popular choice for professional traffic management systems. (Eberle Design Inc., 2004)

#### Ultrasonic sensors
Ultrasonic sensors provide reliable vehicle detection in controlled environments and prototype applications. However, their performance can be affected by environmental factors such as temperature, moisture, and the position of the detected object. Despite these limitations, ultrasonic sensors provide sufficient reliability for the Smart Heaven prototype and small-scale Smart City projects. (MaxBotix Inc., z.d.)


#### Camera detection
Camera detection systems can provide accurate vehicle detection and detailed traffic information. However, their reliability depends heavily on environmental conditions. Factors such as rain, fog, snow, shadows, and poor lighting can reduce detection accuracy. In addition, camera systems rely on image processing software, which introduces additional complexity and potential points of failure.(Chen, 2026)

### Summary
From a reliability perspective, inductive loop sensors perform best because they are less affected by external conditions. Ultrasonic sensors provide acceptable reliability for prototype development, while camera systems offer advanced functionality but are more sensitive to environmental influences(Eberle Design Inc., 2004; MaxBotix Inc., z.d.; Chen, 2026).

## 4.4 Installation and Maintenance Analysis

Installation and maintenance are important factors when selecting a sensor technology for a Smart Traffic Light System. A sensor that is difficult to install or maintain may increase operational costs and reduce the practicality of the system.

#### Inductive loop sensors
Inductive loop sensors require the most complex installation process. The sensors must be embedded underneath the road surface, which requires road construction and specialised equipment. Maintenance can also be difficult because repairs often require the road to be reopened. (Eberle Design Inc., 2004)


#### Ultrasonic sensors
Ultrasonic sensors are the easiest sensors to install and maintain. They can be mounted above, beside, or underneath the road without major modifications to the infrastructure. If a sensor fails, it can be replaced quickly with minimal disruption to traffic operations. (MaxBotix Inc., z.d.)


#### Camera detection
Camera detection systems are easier to install than inductive loop sensors because they do not require modifications to the road surface. However, they require mounting structures, power connections, networking infrastructure, and software configuration. Maintenance may also involve cleaning the camera, updating software, and troubleshooting image processing systems. (Chen, 2026)

### Summary
From an installation and maintenance perspective, ultrasonic sensors provide the most practical solution. They require the least amount of infrastructure changes, are easy to replace, and have low maintenance requirements. Inductive loop sensors are the most difficult to install and maintain, while camera systems fall between the two alternatives.

## 4.5 Sub Conclusion

The comparison of the three sensor technologies shows that each option performs differently depending on the selected criteria (Janse, 2026; Eberle Design Inc., 2004; MaxBotix Inc., z.d.; Chen, 2026).

#### Inductive loop sensors

Inductive loop sensors provide the highest level of reliability and are widely used in professional traffic management systems. However, they require road construction, specialised installation, and ongoing maintenance. Although they are highly suitable for permanent large-scale traffic deployments, they are less practical for prototype development and small-scale Smart City projects.

#### Ultrasonic sensors

Ultrasonic sensors provide a good balance between cost, reliability, installation complexity, and maintenance requirements. They are affordable, easy to install, and simple to replace when needed. Although they are not as reliable as inductive loop sensors, they provide sufficient performance for the Smart Traffic Light System and are well suited for prototype development and Smart City research projects.

#### Camera detection systems

Camera detection systems provide advanced traffic monitoring capabilities and can collect detailed traffic information. However, they require additional hardware and software, have higher implementation costs, and require more maintenance. Their performance can also be affected by weather and lighting conditions.

### Summary

Based on the comparison, ultrasonic sensors provide the best balance between functionality, cost, reliability, and ease of implementation. Inductive loop sensors are better suited for permanent large-scale traffic installations, while camera detection systems are more suitable for advanced traffic monitoring applications where additional traffic data is required (Janse, 2026; Eberle Design Inc., 2004; MaxBotix Inc., z.d.; Chen, 2026).


### Conclusion

Therefore, ultrasonic sensors are selected as the most suitable sensor technology for the Smart Traffic Light System. They provide the best balance between cost, reliability, installation complexity, and maintenance requirements while remaining suitable for prototype development and future Smart City projects. (Janse, 2026; Eberle Design Inc., 2004; MaxBotix Inc., z.d.; Chen, 2026).


# 5. Conclusion    
This chapter answers the main question and sub-questions presented in Chapter 2. Based on the analysis and comparison of the selected sensor technologies, a final recommendation is provided for the future implementation of the Smart Traffic Light System.

## 5.1 Advantages and Disadvantages of Vehicle Detection Sensors

As discussed in Chapter 3, each sensor technology has its own advantages and disadvantages. Inductive loop sensors provide highly reliable vehicle detection and are widely used in professional traffic management systems. However, they require road construction and have relatively high installation and maintenance costs (Eberle Design Inc., 2004).

Ultrasonic sensors provide a low-cost and easy-to-install solution for vehicle detection. Although they are less accurate than inductive loop sensors, they offer sufficient functionality for prototype development and Smart City research projects (MaxBotix Inc., z.d.).

Camera detection systems provide advanced traffic monitoring capabilities and can collect detailed traffic information. However, they require additional hardware and software, are more expensive to implement, and may be affected by weather and lighting conditions (Chen, 2026).

## 5.2 Recommended Sensor for the Smart Traffic Light System

As discussed in Chapter 4, the comparison of the three sensor technologies showed that ultrasonic sensors provide the best balance between cost, reliability, installation complexity, and maintenance requirements. While inductive loop sensors offer the highest reliability and camera systems provide the most advanced functionality, ultrasonic sensors best meet the requirements of the Smart Traffic Light System (Eberle Design Inc., 2004; MaxBotix Inc., z.d.; Chen, 2026).


## 5.3 Main Conclusion and Recommendation

To answer the main question, "Which sensor should be recommended for the future implementation of the Smart Traffic Light System in the city?", ultrasonic sensors should be recommended for the Smart Traffic Light System.

As discussed in Chapter 3, ultrasonic sensors provide a low-cost and easy-to-install solution for vehicle detection while offering sufficient functionality for Smart Traffic Light applications (MaxBotix Inc., z.d.). Furthermore, the comparison performed in Chapter 4 showed that ultrasonic sensors provide the best balance between cost, reliability, installation complexity, and maintenance requirements.

Although inductive loop sensors offer higher reliability and are commonly used in professional traffic management systems, they require modifications to the road infrastructure and are less suitable for prototype development and small-scale Smart City projects (Eberle Design Inc., 2004). Camera detection systems provide advanced traffic monitoring capabilities but introduce additional complexity, higher implementation costs, and increased maintenance requirements (Chen, 2026).

### Conclusion

Therefore, it is recommended that the city uses ultrasonic sensors for future Smart Traffic Light implementations. This technology provides sufficient vehicle detection capabilities while remaining affordable, easy to maintain, and suitable for further Smart City development and experimentation.

# 6. Recommendation

### Introduction 
Based on the findings presented in this report, it is recommended that the city implements ultrasonic sensors in future Smart Traffic Light projects (Janse, 2026; MaxBotix Inc., z.d.).

### Summary
Ultrasonic sensors provide the best balance between cost, reliability, installation complexity, and maintenance requirements. In addition, they can be installed without modifying existing road infrastructure, making them suitable for both prototype environments and future Smart City projects.

For future development, the city should continue testing ultrasonic sensors in larger pilot projects to evaluate their performance under different traffic and environmental conditions. If the system is later deployed on a large scale in critical traffic environments, the city should also investigate whether inductive loop sensors provide additional reliability benefits that justify their higher installation costs.


 ### Conclusion
Therefore, ultrasonic sensors should be used as the primary vehicle detection technology for future Smart Traffic Light System development and implementation. However, if the system is deployed on a large scale within the city, inductive loop sensors should be considered as a long-term solution due to their higher reliability and proven use in professional traffic management systems (Eberle Design Inc., 2004).

# 7. References

Chen, J. (2026, May 19). Detailed Guide About the Cameras on Top of Traffic Lights. JACKWIN-Traffic | Road Safety And Parking Product Manufacturer in China. Date of retrieval: June 2, 2026, from https://jackwinsafety.com/what-are-the-cameras-on-top-of-traffic-lights/

Eberle Design Inc. (2004). Inductive Loop Detector Basics. Date of retrieval: June 2, 2026, from https://www.editraffic.com/wp-content/uploads/2023/07/Inductive-Loop-Detector-Basics.pdf

Janse, H. (2026, January 6). What Are Smart Traffic Light Systems? Smart Heaven. Date of retrieval: June 2, 2026, from https://gitlab.fdmci.hva.nl/studio/smart-cities/projecten/2025-2026-semester-2/city-sim-learning-group/city-smart-heaven-city-sim-learning-group/-/blob/bc02aacaf17911aff8bba270817e91e51b5bdcd2/docs/features/traffic-light2.md#22-sub-questions

MaxBotix Inc. (n.d.). MaxBotix Ultrasonic Sensors. MaxBotix. Date of retrieval: June 2, 2026, from https://maxbotix.com/blogs/blog/how-ultrasonic-sensors-work

