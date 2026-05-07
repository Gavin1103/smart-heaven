# Raspberry PI Deployment - Advise

- **Written by:** Gavin Tjin, software engineer
- **Date:** 22-04-2026
- **Classifications:** Public
- **Version:** 1.1
- **Target audience:** Embedded engineers
- **Keywords:** API, JSON, HTTP, Security, IoT, ESP32

# Table of contents

1. Introduction
2. Communication with the API
3. Data structure and JSON payloads
4. Logging and device states
5. Reliability and retry handling
6. Heartbeat/status updates
7. Security considerations
8. Conclusion
9. References

# 1. Introduction

Based on the results of the analysis, a Raspberry Pi can be used as an edge device to host a NestJS API. This means that
embedded systems, such as ESP32-based devices, need a reliable and structured way to communicate with this API.

This report provides design recommendations for embedded engineers on how data should be sent to the API, based on the
system design and database structure shown in the ERD.

The goal of these recommendations is to ensure that hardware devices can communicate with the backend in a consistent,
maintainable, and reliable way.

# 2. Communication with the API

The backend system is built around a REST-based NestJS API. Embedded devices should therefore communicate with the
backend using HTTP requests. According to Espressif Systems documentation, HTTP is widely supported on microcontrollers
such as the ESP32 and is relatively simple to implement.

Example endpoints:

```
POST /device-state
POST /logs
POST /heartbeat
```

All data should be sent in JSON format. JSON is lightweight, readable, and easy to process within a NestJS backend
application. (What Is JSON? | Oracle, n.d.)

## Authentication header

Every request must include an authentication header. The recommended approach is to use a Bearer token:

```
Authorization: Bearer <device-token>
```

Alternatively, an API key header can be used:

```
x-api-key: <device-api-key>
```

Although alternatives such as MQTT exist for IoT communication, this project uses an HTTP REST-based architecture
because the backend system is built around a NestJS API.

# 3. Data structure and JSON payloads

Data sent by embedded devices should directly map to the backend data model to ensure consistency and simplicity. Each
device must be uniquely identified using a `deviceCode`, which corresponds to the DEVICE entity in the database.

## Device state payload

```json
{
  "deviceCode": "TL 01-04",
  "state": "GREEN",
  "statusMessage": "Traffic flowing normally",
  "data": {
    "duration": 30
  }
}
```

This payload maps directly to the DEVICE_STATE entity in the database:

- `DEVICE_STATE.state`
- `DEVICE_STATE.status_message`
- `DEVICE_STATE.data`

## Log message payload

```json
{
  "deviceCode": "RB 02-01",
  "level": "WARNING",
  "eventType": "SENSOR_TIMEOUT",
  "message": "Ultrasonic sensor did not respond",
  "payload": {
    "sensor": "HC-SR04"
  }
}
```

This payload maps directly to the LOG entity in the database:

- `LOG.level`
- `LOG.event_type`
- `LOG.message`
- `LOG.payload`

Using structured payloads ensures that devices communicate consistently with the backend system.

# 4. Logging and device states

Embedded devices should separate device states from logs. A device state represents the current state of the device,
such as:

- `GREEN`
- `RED`
- `OPEN`
- `CLOSED`
- `ACTIVE`
- `INACTIVE`

Logs should only be used for events, warnings, and errors. Examples:

- Sensor failures
- Unexpected behavior
- Connection issues
- Startup events

This separation keeps the system organised and improves maintainability within the backend.

# 5. Reliability and retry handling

Because the system operates in a smart city environment, reliability is important. Embedded devices should implement:

- Retry mechanisms when a request fails
- Request timeouts (recommended: 5 seconds)
- Basic error handling for HTTP error codes (4xx / 5xx)

## Exponential backoff

There are several retry strategies available, such as fixed delay, linear backoff, and immediate retry. For this system,
exponential backoff is recommended. The main advantage over alternatives is that it doubles the wait time after each
failed attempt, which significantly reduces the risk of overloading the backend during an outage. Fixed delay and
immediate retry strategies do not offer this protection, as they keep sending requests at a constant rate even when the
server is struggling to recover (Gupta, 2024).

When a request fails, devices should therefore not immediately retry. Instead, use exponential backoff:

```
Attempt 1: retry after 1 second
Attempt 2: retry after 2 seconds
Attempt 3: retry after 4 seconds
Max attempts: After the maximum number of retry attempts, the device should queue the data locally until the connection is restored.
```

It is also recommended to store important data temporarily in memory until the request succeeds. This prevents data loss
during temporary connection failures.

## Rate limiting awareness

In environments with many devices communicating simultaneously, the backend May apply rate limiting. Devices should
handle HTTP `429 Too Many Requests` responses by respecting the `Retry-After` header value if provided, or by applying
an additional backoff delay.

# 6. Heartbeat/status updates

In IoT environments, devices can unexpectedly disconnect due to network fluctuations or hardware failures. Without a
heartbeat mechanism, the backend has no way of knowing whether a device is still operational. By periodically sending a
status signal, the backend can detect offline or malfunctioning devices in time and trigger the appropriate
response (The Practical Application Value of Heartbeat Packet Function in 4g Industrial Router, n.d.).

Devices should therefore periodically send a heartbeat request to indicate that they are still online:

```json
{
  "deviceCode": "PS 01-02",
  "status": "ONLINE"
}
```

This allows the backend to update:

- `DEVICE.status`
- `DEVICE.last_seen_at`

Heartbeat requests help the backend detect offline or malfunctioning devices. It is recommended to send a heartbeat
every 30–60 seconds.

# 7. Security considerations

To prevent unauthorised access, embedded devices must authenticate when communicating with the API. Security is a
first-class concern in a smart city deployment.

## Authentication options

According to Userfront and Zuplo, API keys are a simpler and more lightweight authentication method for
machine-to-machine communication, while JWT tokens are more suitable for scalable systems that require identity
validation, token expiration, and granular access control.

The following authentication approaches are recommended:

- **Bearer token (JWT)** – suitable for user-facing applications such as dashboards or web interfaces, where token
  expiry, identity validation, and role-based access control are required
- **API key per device** – recommended for embedded devices because it is lightweight, straightforward to implement, and
  easier to manage on microcontrollers such as the ESP32

Example requests using a Bearer token and an API key:

```http
POST /device-state HTTP/1.1
Host: api.smartcity.local
Content-Type: application/json
Authorization: Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...
```

```http
POST /device-state HTTP/1.1
Host: api.smartcity.local
Content-Type: application/json
x-api-key: device-secret-key
```

## HTTPS required

All communication between embedded devices and the API must use HTTPS. Plain HTTP must not be used in production, as
credentials and payload data would be transmitted in plaintext and could be intercepted.

## Backend validation

The backend should validate all incoming requests:

- Reject requests with missing or invalid authentication tokens
- Validate `deviceCode` against a known device registry
- Sanitize and validate all incoming JSON fields

## API key management

Sensitive information such as API keys and tokens must not be hardcoded in publicly accessible repositories. Use
environment variables or a secrets manager and rotate keys periodically.

# 8. Conclusion

Embedded devices can reliably communicate with the NestJS API on a Raspberry Pi by using HTTP-based communication with
structured JSON payloads.

By following consistent payload structures, separating logs from device states, implementing retry handling with
exponential backoff, and using heartbeat updates, the system becomes easier to maintain and more reliable.

Security must be enforced from the start: all endpoints should require authentication via Bearer token or API key, and
HTTPS must be used in production. Rate-limiting awareness and backend validation further strengthen the system against
misuse.

These recommendations ensure that data from hardware devices can be processed efficiently and consistently within the
smart city platform.

# 9. References

- ESP HTTP Client - ESP32 - — ESP-IDF Programming Guide v6.0.1 documentation. (
  n.d.). Retrieved May 2, 2026,
  from https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/protocols/esp_http_client.html
- What is JSON? | Oracle. (n.d.). Retrieved May 7, 2026, from https://www.oracle.com/database/what-is-json/
- Gupta, A. (2024, May 3). JavaScript Secrets: How to implement retry logic like a Pro. DEV
  Community. Retrieved May 5, 2026,
  from https://dev.to/officialanurag/javascript-secrets-how-to-implement-retry-logic-like-a-pro-g57
- The Practical Application Value of Heartbeat Packet Function in 4g industrial router. (
  n.d.). Retrieved May 6, 2026,
  from https://www.pusr.com/blog/The-Practical-Application-Value-of-Heartbeat-Packet-Function-in-4g-industrial-router
- Kumar, K. V. D. (2026, March 6). OAuth vs JWT vs API Keys: Which Authentication Should You Use? DEV
  Community. Retrieved May 6, 2026, https://dev.to/kancherla_venkatadileep/oauth-vs-jwt-vs-api-keys-which-authentication-should-you-use-e46?utm_source=chatgpt.com