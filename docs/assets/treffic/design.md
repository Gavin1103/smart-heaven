# smart traffic light system

| Information | Details |
|---|---|
| Made by | juniar developer enbaded and robitcs engeneer |
| Date | 31-05-2026 |
| Version | 0.1 |
| Classification | Public |
| Client | Mayor of the City |
| Company | Smart Heaven |

# Table of Contents

1.[ Introduction](#1-introduction)
2.[ Video Demonstration](#2-video-demonstration)
    2.1 [Content of the Video](#21-content-of-the-video)
    2.2 [Purpose of the Video](#22-purpose-of-the-video)
    2.3[ Sub-conclusion](#23-sub-conclusion)
3.[ Code Validation](#3-code-validation)
    3.1[ Linter Results](#31-linter-results)
    3.2[ Purpose of Code Validation](#32-purpose-of-code-validation)
    3.3[ Sub-conclusion](#33-sub-conclusion)
4.[ Unit Testing](#4-unit-testing)
    4.1[ Test Results](#41-test-results)
    4.2 [ Purpose of Unit Testing](#42-purpose-of-unit-testing)
4.3  [Sub-conclusion](#43-sub-conclusion)
5. [ Conclusion](#5-conclusion)
6. [ Recommendation](#6-recommendation)

---
# 1. Introduction

I am a Junior Developer Embedded and Robotics Engineer at Smart Heaven. As part of the development of intelligent traffic solutions for modern cities, a Smart Traffic Light System was designed and realised to improve traffic flow and pedestrian safety.

This report demonstrates the realisation of the Smart Traffic Light System. The purpose of this phase is to prove that the designed system has been successfully implemented and tested.

This document is intended for embedded engineers, junior developers, and Smart City researchers interested in the design and implementation of intelligent traffic systems. It provides evidence that the proposed solution has been realised and operates according to the design requirements.


## 1.1 Problem Analysis
Designing a smart traffic light system is only one part of the development process. Before such a system can be considered reliable, it must be demonstrated that the realised hardware and software operate according to the design requirements.

A smart traffic light system consists of multiple components, including sensors, a microcontroller, traffic light outputs, and software that controls the behaviour of the intersection. If one of these components does not function correctly, the system may make incorrect decisions, resulting in inefficient traffic flow or unsafe situations.

Because the system is intended for use in a Smart City environment, it is important to verify that the prototype behaves as expected. This includes validating that vehicles are correctly detected, that traffic lights switch according to the programmed logic, and that the software is reliable and maintainable.

## 1.2 Main- and Sub-Questions
To verify that the Smart Traffic Light System has been successfully realised and operates according to the design requirements, the following main question is defined:
The main question of this report is:

**How can it be demonstrated that the Smart Traffic Light System has been successfully realised and operates correctly?**

To answer this question, the following sub-questions are used:

1. Does the implemented system function correctly in practice?
2. Does the source code meet quality standards?
3. Do the individual software components function as intended?




# 2. System Validation in Practice

To determine whether the implemented Smart Traffic Light System functions correctly in practice, a video demonstration was created. The video provides visual evidence that the realised system operates according to the design requirements and demonstrates how the different hardware and software components work together.
A video demonstration was created to provide visual evidence that the Smart Traffic Light System has been successfully realised and functions according to the design requirements. While technical documentation, code validation, and unit tests provide proof of correctness, a practical demonstration allows stakeholders to observe the system operating in a realistic environment.

The video focuses on the interaction between the ultrasonic sensors and the traffic light controller. It demonstrates how the system detects vehicles, processes sensor input, and adjusts the traffic lights based on current traffic conditions. By showing the prototype in operation, the video provides a clear understanding of the behaviour, functionality, and reliability of the system.

## 2.1 Content of the Video

The video demonstrates the operation of the Smart Traffic Light System. To simulate vehicles, a hand is placed in front of the ultrasonic sensors. When a vehicle is detected, the system automatically changes the traffic lights according to the programmed traffic rules.

The demonstration covers all directions of the T-crossing and shows how the traffic lights react to different traffic situations while maintaining pedestrian priority whenever possible.

## 2.2 Purpose of the Video

The purpose of the video is to demonstrate that the prototype functions correctly in a realistic scenario. It provides visual proof that the system can detect vehicles and dynamically adjust traffic lights based on real-time sensor input.

## 2.3 Demonstration Video

The complete demonstration video can be viewed using the link below.
👉 [Watch the video](./trafficlight_demo.mp4)


## 2.4 Sub-conclusion

The video demonstrates that the Smart Traffic Light System successfully detects vehicles and responds according to the programmed traffic logic.


---
# 3. coding quality standards

## 3.1 introduction 
To validate the quality of the source code, a linter was used. A linter is a software tool that performs static code analysis by examining the source code without executing it. The purpose of this analysis is to identify potential programming errors, coding style issues, unused code, and other problems that may affect the maintainability and readability of the software.

to check this we will be using Cppcheck as the linter. The tool was run on the traffic light source code to verify that the code follows good programming practices and does not contain major static analysis warnings. The results of the analysis are included in the linter log file and are discussed in this chapter.

## 3.2 the linter log

The linter log contains the complete output generated by Cppcheck during the static analysis of the source code. The file shows all warnings, style recommendations, and informational messages detected by the linter.

These results are important because they provide evidence that the code has been checked for potential quality issues before deployment. The log helps identify unused code, maintainability concerns, and possible programming mistakes that could affect the reliability of the system. By reviewing and resolving these findings, the overall quality, readability, and maintainability of the software can be improved.

The complete output generated by Cppcheck can be found in the linter log file below:



[Klik here to go to the LinterLog file](../../../apps/embedded/traffic-light/src/linterlog.txt)

## 3.3 summery of the linter 
The linter did not report any critical errors or potential bugs in the source code. The reported messages are informational and are related to the Arduino development environment rather than problems in the code itself.

The messages indicating that esp32-hal.h and Arduino.h could not be found are expected when using Cppcheck. The tool performs static analysis and does not automatically include the Arduino and ESP32 libraries that are available during compilation.

Cppcheck also reports that the setup() and loop() functions are unused. This warning occurs because these functions are called automatically by the Arduino framework and are therefore not directly referenced within the source code. As a result, this warning does not indicate a problem with the implementation.

## 3.4 Sub Conclusion

The results of the Cppcheck analysis show that no critical errors or major code quality issues were found in the traffic light source code. The reported messages are related to the Arduino and ESP32 environment and are expected when performing static analysis outside the Arduino build system. This indicates that the code is well-structured, readable, and maintainable. While the linter cannot verify the functional behaviour of the system, it provides evidence that the code meets basic software quality requirements and is suitable for further testing and validation


---

# 4. Functional Testing

## 4.1 Introduction 

To verify that the Smart Traffic Light System functions correctly in practice, a series of system validation tests were performed. These tests were designed to validate the interaction between the hardware and software components and to confirm that the system behaves according to the specified requirements.

The tests focus on key functionalities such as vehicle detection, traffic light control, pedestrian priority, traffic sequencing, and sensor failure handling. By testing the complete system in realistic scenarios, it is possible to determine whether the implemented solution operates safely, reliably, and as intended.

## 4.2 Why Do We Perform a System Test?

A system test is performed to verify that the complete Smart Traffic Light System functions correctly as a whole. While individual components such as sensors, LEDs, and the microcontroller can be tested separately, a system test validates that all hardware and software components work together as intended.

The purpose of the system test is to confirm that the traffic light system meets its functional requirements, correctly responds to vehicle detection, follows the programmed traffic light sequence, provides pedestrian priority when appropriate, and remains operational in failure scenarios. By testing the complete system in realistic situations, evidence is provided that the implemented solution is reliable, safe, and ready for practical use.

## 4.3 system test 

### Smart Traffic Light T-Split – System Test Table

The following table contains the results of the system tests performed on the Smart Traffic Light System. These tests were carried out to verify that the system functions according to the specified requirements and that the hardware and software components operate correctly together.

The tests cover key functionalities such as vehicle detection, traffic light sequencing, pedestrian priority, and sensor failure handling. The date of execution is recorded to provide traceability and evidence of when the validation activities were performed.
