# Raspberry PI deployment - Advise

- **Written by:** Gavin Tjin, software engineer
- **Date:** 22-04-2026
- **Classifications:** Public
- **Version:** 1.0
- **Target audience:** Embedded engineers
- **Keywords:** Raspberry Pi, API

# Table of contents

1. Introduction
2. Communication protocol comparison
   2.1 HTTP (REST)
   2.2 MQTT
   2.3 Recommended approach
   2.4 Communication protocol alternatives
3. Data structure and API design
4. Data sending strategy
5. Reliability and fault tolerance
6. Device status and heartbeat
7. Security considerations
8. Conclusion

# 1. Introduction

Based on the result of the analysis, a Raspberry Pi can be used as an edge device to host a NestJS API. This means that
embedded systems, such as ESP32-based devices, need a reliable and structured way to communicate with this API.

This rapport provides design recommendations for embedded engineers on how data should
be sent to the API, based on the system design and database structure shown in the ERD.

# 2. Communication protocol

It is recommended to use HTTP with a REST-based API for communication between embedded devices
and the backend.

HTTP is widely supported in microcontrollers such as the ESP32 and is relatively simple to implement.
In combination with REST, this allows for clear and structured endpoints such as:

- POST /device-state
- POST /logs
- POST /device/config

All data should be sent in JSON format, as this is lightweight and easily processed by a NestJS backend.

# References
- https://www.geeksforgeeks.org/computer-networks/difference-between-mqtt-and-http-protocols/
- https://mqtt.org/