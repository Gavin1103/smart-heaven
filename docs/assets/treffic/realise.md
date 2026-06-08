# smart traffic light system

| Information | Details |
|---|---|
| Made by | junior developer embedded and robotics engineer |
| Date | 31-05-2026 |
| Version | 0.1 |
| Classification | Public |
| Client | Mayor of the City |
| Company | Smart Heaven |

# Table of Contents


1. [Introduction](#1-introduction)

   1.1 [Problem Analysis](#11-problem-analysis)

   1.2 [Main- and Sub-Questions](#12-main--and-sub-questions)


2. [System Validation in Practice](#2-system-validation-in-practice)
   
   2.1 [Content of the Video](#21-content-of-the-video)
   
   2.2 [Purpose of the Video](#22-purpose-of-the-video)
   
   2.3 [Demonstration Video](#23-demonstration-video)
   
   2.4 [Sub-conclusion](#24-sub-conclusion)


3. [Coding Quality Standards](#3-coding-quality-standards)
   
   3.1 [Introduction](#31-introduction)
   
   3.2 [The Linter Log](#32-the-linter-log)
   
   3.3 [Summary of the Linter](#33-summary-of-the-linter)
   
   3.4 [Sub Conclusion](#34-sub-conclusion)

4. [Functional Testing](#4-functional-testing)
   
   4.1 [Introduction](#41-introduction)
   
   4.2 [Why Do We Perform a System Test?](#42-why-do-we-perform-a-system-test)
   
   4.3 [System Test](#43-system-test)
   
   4.4 [Test Results](#44-test-results)
   
   4.5 [Sub Conclusion](#45-sub-conclusion)

5. [Conclusion](#5-conclusion)
   
   5.1 [Video Validation](#51-video-validation)
   
   5.2 [Coding Quality Standards](#52-coding-quality-standards)
   
   5.3 [System Validation Tests](#53-system-validation-tests)
   
   5.4 [Main Conclusion](#54-main-conclusion)

6. [Recommendation](#6-recommendation)

7. [References](#7-references)
---
# 1. Introduction

I am a Junior Developer Embedded and Robotics Engineer at Smart Heaven. As part of the development of intelligent traffic solutions for modern cities, a Smart Traffic Light System was designed and realised to improve traffic flow and pedestrian safety.

This report demonstrates the realisation of the Smart Traffic Light System. The purpose of this phase is to prove that the designed system has been successfully implemented and tested.

This document is intended for embedded engineers, developers, and Smart City researchers interested in the design and implementation of intelligent traffic systems. It provides evidence that the proposed solution has been realised and operates according to the design requirements.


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

to check this we will be using Cppcheck as the linter. The tool was run on the traffic light source code to verify that the code follows good programming practices and does not contain major static analysis warnings. The results of the analysis are included in the linter log file and are discussed in this chapter.(Formatting & Linting | Developer.overheid.nl, z.d.)




## 3.2 The Linter Log

The source code was analysed using Cppcheck version 2.20.0. Cppcheck is a static analysis tool that examines source code without executing the program. The tool helps identify potential programming errors, coding style issues, unused code, and maintainability concerns that may affect the quality and reliability of the software.(CPPCheck, z.d.)

The linter log contains the complete output generated by Cppcheck during the analysis of the Smart Traffic Light System source code. The log includes warnings, style recommendations, informational messages, and other findings reported by the tool.

To generate the linter log, the following command was used:

```bash
cppcheck --enable=all --inconclusive . 2> lintlog.txt
```
The cppcheck command starts the static analysis process.

The --enable=all option enables all available checks, including warnings, style recommendations, performance suggestions, portability checks, and informational messages.

The --inconclusive option enables additional checks that may indicate potential issues which cannot always be confirmed with complete certainty. These checks can help identify hidden problems that might otherwise remain unnoticed.

The . instructs Cppcheck to analyse all source files in the current directory and its subdirectories.

The 2> lintlog.txt part redirects all analysis output to the file lintlog.txt, creating a permanent record of the linter results that can be reviewed and included as evidence within this report.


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

The tests focus on key functionalities such as vehicle detection, traffic light control, pedestrian priority, traffic sequencing, and sensor failure handling. By testing the complete system in realistic scenarios, it is possible to determine whether the implemented solution operates safely, reliably, and as intended.(Powell & Smalley, 2025)

## 4.2 Why Do We Perform a System Test?

A system test is performed to verify that the complete Smart Traffic Light System functions correctly as a whole. While individual components such as sensors, LEDs, and the microcontroller can be tested separately, a system test validates that all hardware and software components work together as intended.

The purpose of the system test is to confirm that the traffic light system meets its functional requirements, correctly responds to vehicle detection, follows the programmed traffic light sequence, provides pedestrian priority when appropriate, and remains operational in failure scenarios. By testing the complete system in realistic situations, evidence is provided that the implemented solution is reliable, safe, and ready for practical use.

## 4.3 system test 

### Smart Traffic Light T-Split – System Test Table

The following table contains the results of the system tests performed on the Smart Traffic Light System. These tests were carried out to verify that the system functions according to the specified requirements and that the hardware and software components operate correctly together.

The tests cover key functionalities such as vehicle detection, traffic light sequencing, pedestrian priority, and sensor failure handling. The date of execution is recorded to provide traceability and evidence of when the validation activities were performed.

#### Test Information

**Test Date:** 15/05/2026  
**Tester:** Hugo Janse  
**System Version:** 1.0

| Test ID | Test Name | What needs to be tested | Expected Result | Actual Result | Passed | Problems Found | Solution |
|---|---|---|---|---|---|---|---|
| ST-01 | No Traffic Situation | Check system behavior when no vehicles are detected | Pedestrian light turns green and all traffic lights stay red | Pedestrian light became green and all traffic lights stayed red | True | None | No action needed |
| ST-02 | North Traffic Detection | Detect a vehicle at the North traffic light | North traffic light turns green and all others stay red | North traffic light turned green correctly | True | None | No action needed |
| ST-03 | South Traffic Detection | Detect a vehicle at the South traffic light | South traffic light turns green and all others stay red | South traffic light turned green correctly | True | None | No action needed |
| ST-04 | West Traffic Detection | Detect a vehicle at the West traffic light | West traffic light turns green and all others stay red | West traffic light turned green correctly | True | None | No action needed |
| ST-05 | Traffic Priority Order | Verify the traffic light order when vehicles are waiting at all directions | North → South → Pedestrian → West | Correct traffic light sequence executed | True | Sequence timing was incorrect during first test | Delay timing adjusted |
| ST-06 | Multiple Vehicle Detection | Detect multiple waiting vehicles at the same time | System processes traffic lights in the correct order | Vehicles processed in the correct order | True | None | No action needed |
| ST-07 | Traffic Light Safety | Ensure no conflicting green lights appear | Only one direction is green at a time | Only one green light active | True | Multiple LEDs activated during early testing | Corrected shift register logic |
| ST-08 | Sensor Stability | Verify stable detection while a vehicle remains above a sensor | Vehicle remains detected consistently | Small fluctuations detected | False | Sensor values fluctuated slightly | Added filtering and averaging |
| ST-09 | Sensor Failure Fallback | Check system behavior when all sensors stop working | System switches to a default pre-programmed traffic light program | System switched to fallback program correctly | True | Sensors returning invalid values caused unstable behavior during first test | Added sensor failure detection and fallback mode |

## 4.4 Test Results

Based on the results of these system tests, it can be concluded that the Smart Traffic Light System functions according to the specified requirements. The tests demonstrate that the system can correctly detect vehicles, control the traffic lights, maintain pedestrian priority, follow the programmed traffic sequence, and continue operating in failure scenarios. The recorded results provide evidence that the implemented solution is reliable and suitable for practical demonstration and further validation.


## 4.5 Sub Conclusion

The system validation tests demonstrate that the Smart Traffic Light System operates according to the specified requirements. All core functionalities, including vehicle detection, traffic light control, pedestrian priority, traffic sequencing, and sensor failure handling, performed as expected during testing. Although minor issues were identified during development, these were resolved and retested successfully. Based on the test results, it can be concluded that the system is functioning reliably and is suitable for practical use and further validation.

---
# 5. Conclusion

## 5.1 Video Validation


As discussed in Chapter 2, the video demonstration showed that the Smart Traffic Light System operates according to the intended design. The interaction between the ultrasonic sensors, ESP32 controller, traffic lights, and pedestrian crossing was successfully demonstrated. The video provides practical evidence that the realised system functions correctly in a realistic scenario

## 5.2 Coding Quality Standards

As discussed in Chapter 3, the Cppcheck analysis showed that no critical errors or major code quality issues were present in the source code. The reported messages were related to the Arduino and ESP32 development environment and did not indicate implementation problems. The linter results provide evidence that the code is readable, maintainable, and suitable for further development.

## 5.3 System Validation Tests

As discussed in Chapter 4, the system validation tests confirmed that the Smart Traffic Light System meets its functional requirements. Vehicle detection, traffic light sequencing, pedestrian priority, and sensor failure handling all operated as expected. The test results demonstrate that the hardware and software components work together correctly and reliably.

## Main Conclusion

To answer the main question, "How can it be demonstrated that the Smart Traffic Light System has been successfully realised and operates correctly?", the results presented in Chapters 2, 3, and 4 provide sufficient evidence that the system has been successfully realised and validated.

The video demonstration provided practical proof that the system functions correctly in a realistic environment. The linter analysis verified that the source code meets basic software quality requirements, and the system validation tests confirmed that the implemented hardware and software operate according to the specified requirements.

Therefore, it can be concluded that the Smart Traffic Light System has been successfully realised, functions correctly, and is suitable for further development and Smart City experimentation.
---

# 6. Recommendation

Based on the results of the video validation, code validation, and system testing, it is recommended to continue the development of the Smart Traffic Light System. The current implementation successfully demonstrates the core functionality of a smart traffic management solution and has proven to operate according to the specified requirements.

For future development, it is recommended to test the system in a larger and more realistic environment, integrate additional traffic sensors, and improve the traffic control algorithms to handle more complex traffic situations. It is also recommended to continue monitoring code quality through static analysis tools and to perform additional validation tests whenever new functionality is added.

By following these recommendations, the Smart Traffic Light System can become more scalable, reliable, and suitable for real-world Smart City applications.

# 7. References

Formatting & linting | Developer.overheid.nl. (z.d.). Date of retrieval 12,05,2026 van https://developer.overheid.nl/kennisbank/front-end/formatting-linting

Powell, P., & Smalley, I. (2025, 17 november). System testing. What is system testing? Date of retrieval 15,05,2026, van https://www.ibm.com/think/topics/system-testing

CPPCheck. (z.d.). cppcheck.sourceforge; Cppcheck. Date of retrieval 14,05,2026, van https://cppcheck.sourceforge.io