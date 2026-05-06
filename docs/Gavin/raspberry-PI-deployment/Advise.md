# Raspberry PI deployment - Advise

- **Written by:** Gavin Tjin, software engineer
- **Date:** 22-04-2026
- **Classifications:** Public
- **Version:** 1.0
- **Target audience:** Embedded engineers
- **Keywords:** API, JSON

# Table of contents

1. Introduction
2. Communication with the API
3. Data structure and JSON payloads
4. Logging and device states
5. Reliability and retry handling
6. Heartbeat/status updates
7. Security considerations
8. Conclusion

# 1. Introduction

Based on the results of the analysis, a Raspberry Pi can be used as an edge device to host a NestJS API. This means that
embedded systems, such as ESP32-based devices, need a reliable and structured way to communicate with this API.

This report provides design recommendations for embedded engineers on how data should be sent to the API, based on the
system design and database structure shown in the ERD.

The goal of these recommendations is to ensure that hardware devices can communicate with the backend in a consistent,
maintainable, and reliable way.

# 2. Communication with the API

The backend system is built around a REST-based NestJS API. Embedded devices should therefore communicate with the
backend using HTTP requests. HTTP is widely supported on microcontrollers such as the ESP32 and is relatively simple to
implement. Devices can send data directly to the API using structured endpoints.

Example of endpoints:

````
POST /device-state
POST /logs
POST /heartbeat
````

All data should be sent in JSON format. JSON is lightweight, readable, and easy to process within a NestJS backend
application.

Although alternatives such as MQTT exist for IoT communication, this project uses an HTTP REST-based architecture
because the backend system is built around a NestJS API.

# 3. Data structure and JSON payloads

Data sent by embedded devices should directly map to the backend data model to ensure consistency and simplicity. Each
device must be uniquely identified using a deviceCode, which corresponds to the DEVICE entity in the database.

Example of JSON payload: Device state:

````json
{
  "deviceCode": "TL 01-04",
  "state": "GREEN",
  "statusMessage": "Traffic flowing normally",
  "data": {
    "duration": 30
  }
}
````

This payload maps directly to the DEVICE entity in the database:

- DEVICE_STATE.state
- DEVICE_STATE.statusMessage
- DEVICE_STATE.data

Example of JSON payload: log message:

````json
{
  "deviceCode": "RB 02-01",
  "level": "WARNING",
  "eventType": "SENSOR_TIMEOUT",
  "message": "Ultrasonic sensor did not respond",
  "payload": {
    "sensor": "HC-SR04"
  }
}
````

This payload maps directly to the LOG entity in the database:

- LOG.level
- LOG.eventType
- LOG.message
- LOG.payload

Using structured payloads ensures that devices communicate consistently with the backend system.

# 4. Logging and device states

Embedded devices should separate device states from logs. A device state represents the current state of the device,
such as:

- GREEN
- RED
- OPEN
- CLOSED
- ACTIVE
- INACTIVE

Logs should only be used for events, warnings, and errors.

Examples:

- Sensor failures
- Unexpected behaviour
- Connection issues
- Startup events

This separation keeps the system organised and improves maintainability within the backend.

# 5. Reliability and retry handling

Because the system operates in a smart city environment, reliability is important. Embedded devices should implement:

- Retry mechanisms when a request fails
- Request timeouts
- Basic error handling

If the Raspberry Pi or API is temporarily unavailable, devices should retry the request after a short delay.
It is also recommended to store important data temporarily in memory until the request succeeds. This prevents data loss
during temporary connection failures.

# 6. Heartbeat/status updates

Devices should periodically send a heartbeat request to indicate that they are still online.

example:

````json
{
  "deviceCode": "PS 01-02",
  "status": "ONLINE"
}  
````

This allows the backend to update:

- DEVICE.status
- DEVICE.last_seen_at

Heartbeat requests help the backend detect offline or malfunctioning devices. It is recommended to send a heartbeat
every 30–60 seconds.

# 7. Security considerations

To prevent unauthorised access, embedded devices should authenticate when communicating with the API.

Recommended approaches:

- Use an API key or authentication token per device
- Validate incoming requests on the backend
- Avoid public endpoints without authentication

Sensitive information such as API keys should not be hardcoded in publicy accessible repositories.
Basic security measures improve the reliability and security of the smart city system.

# 8. Conclusion

Embedded devices can reliably communicate with the NestJS API on a Raspberry Pi by using HTTP-based communication with
structured JSON payloads.

By following consistent payload structures, separating logs from device states, implementing retry handling, and using
heartbeat updates, the system becomes easier to maintain and more reliable.

These recommendations ensure that data from hardware devices can be processed efficiently and consistently within the
smart city platform.

# References

- https://www.geeksforgeeks.org/computer-networks/difference-between-mqtt-and-http-protocols/
- https://mqtt.org/
- https://www.linkedin.com/pulse/battle-between-mqtt-http-rest-api-iot-system-mostafizur-rahman/