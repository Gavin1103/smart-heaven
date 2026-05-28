# Reliable Device Monitoring - Advice

- **Written by:** Gavin Tjin, software engineer
- **Date:** 28-05-2026
- **Classifications:** Public
- **Version:** 1.0
- **Target audience:** Embedded engineers
- **Keywords:** IoT, heartbeat, telemetry, ESP32, monitoring, Smart City, firmware
- **Client:** Gerald Stap (mayor)
- **Company:** Smart Heaven

# Table of contents

1. Introduction
2. Heartbeat interval
    - 2.1 Introduction
    - 2.2 What determines the right interval
    - 2.3 Recommended interval for Smart Heaven
    - 2.4 Partial conclusion
3. Monitoring payload
    - 3.1 Introduction
    - 3.2 Required monitoring fields
    - 3.3 Recommended monitoring payload structure
    - 3.4 Partial conclusion
4. Connectivity and error handling
    - 4.1 Introduction
    - 4.2 Handling failed requests
    - 4.3 Recommended approach for Smart Heaven
    - 4.4 Partial conclusion
5. Firmware structure
    - 5.1 Introduction
    - 5.2 Separating event-driven and timer-driven logic
    - 5.3 Recommended firmware structure for Smart Heaven
    - 5.4 Partial conclusion
6. Request examples
    - 6.1 Introduction
    - 6.2 Heartbeat request example
    - 6.3 Health metrics in a telemetry event
7. Conclusion
8. Recommendations
9. References

---

# 1. Introduction

In the Smart City project **Smart Heaven**, embedded devices such as railway barriers, traffic lights, and parking
sensors communicate with the backend API via HTTP POST requests to the telemetry endpoint. The previous analysis
established that push-based monitoring is the most suitable method for these devices and identified three gaps in the
current implementation: no heartbeat events, no last-seen tracking, and no automated alerting.

This advice document builds on that analysis and focuses specifically on the embedded side. It is aimed at **embedded
engineers** who are responsible for implementing the firmware on ESP32-S3 devices. The backend side — including
last-seen tracking and alerting — is addressed separately in the design and realisation phases.

The following main question is central to this advice document:

**How should the embedded Smart Heaven devices send monitoring data to the Smart Heaven API?**

To answer this question, the following subquestions are defined:

1. What heartbeat interval is suitable for Smart Heaven devices?
2. Which payload fields should an embedded engineer include for monitoring purposes?
3. How should the embedded device handle connectivity failures when sending monitoring data?
4. How should the firmware be structured to combine event-driven telemetry and periodic heartbeats?

This document first addresses the heartbeat interval, then the payload structure, followed by connectivity handling,
and finally the firmware structure that combines these elements.

---

# 2. Heartbeat interval

## 2.1 Introduction

This chapter examines what heartbeat interval is appropriate for Smart Heaven devices. The interval determines how
quickly the backend can detect that a device has gone offline and must be chosen carefully to balance detection speed
against network load.

## 2.2 What determines the right interval

According to Wallace (2018), a commonly used rule of thumb for heartbeat intervals is to set the interval to one
third of the minimum acceptable notification time. This ensures that even if one or two heartbeats are missed due to
brief network instability, the backend can still detect a problem within the target window without triggering false
alerts.

For example: if engineers want to be notified when a device has been offline for more than 3 minutes, the heartbeat
interval should be set to 1 minute. This way, a genuine offline situation is still detected within the target window
even if a single heartbeat is dropped.

PUSR IoT (2026) adds that static intervals work well for stable networks, but that the interval should be chosen
based on the expected network reliability at the deployment location. In environments with occasional network jitter,
a slightly longer interval reduces the risk of false offline detections caused by brief packet loss.

Memfault (n.d.) recommends that heartbeats be collected at a regular fixed interval and notes that the default
interval used in production IoT systems is commonly set to 3600 seconds (1 hour) for bandwidth-constrained devices.
For devices with stable WiFi connections — such as the ESP32-S3 devices in Smart Heaven — shorter intervals are
practical and preferred for faster detection.

## 2.3 Recommended interval for Smart Heaven

For Smart Heaven, the recommended heartbeat interval is **30 seconds**. This is based on the following reasoning:

- Smart Heaven devices are deployed on a local WiFi network with a stable connection to the Raspberry Pi backend,
  so bandwidth is not a significant constraint.
- A 30-second interval means that a genuinely offline device will be detected by the backend within approximately
  90 seconds (three missed heartbeats), which is acceptable for a Smart City model environment.
- The interval is short enough to provide meaningful online/offline feedback in the dashboard without generating
  excessive network traffic.

The backend offline detection threshold should be set to **90 seconds** — if no telemetry or heartbeat has been
received within that window, the device is considered offline.

## 2.4 Partial conclusion

Subquestion 1 — *What heartbeat interval is suitable for Smart Heaven devices?*
A 30-second heartbeat interval is recommended for Smart Heaven, based on the one-third rule applied to a 90-second
target detection window. This interval is appropriate for devices on a local WiFi network and provides fast offline
detection without excessive network load.

---

# 3. Monitoring payload

## 3.1 Introduction

This chapter examines which fields an embedded engineer should include in monitoring payloads. The goal is to give the
backend enough data to detect connectivity problems, gradual hardware degradation, and unexpected device behaviour —
without overloading the device or the network.

## 3.2 Required monitoring fields

The previous analysis identified three categories of data to monitor: connectivity, telemetry events, and system
health metrics. From the embedded perspective, the most practical health metrics for ESP32-S3 devices are:

- **WiFi signal strength (RSSI)** — the ESP32 can read RSSI directly from the WiFi API. According to XDA Developers
  (2026), continuously reporting RSSI values allows the backend to detect wireless degradation or interference before
  a device goes fully offline.
- **Device uptime (ms)** — the time in milliseconds since the last firmware boot. According to Memfault (2026),
  uptime is a fundamental device health metric because an unexpected uptime reset indicates a crash or power
  instability.
- **Free heap memory** — the amount of RAM currently available. According to STS Collective (2025), capturing heap
  metrics is recommended for ESP32 devices because memory exhaustion is a common cause of firmware instability in
  long-running deployments.
- **Restart count** — the number of times the device has rebooted since it was first deployed. A rising restart count
  indicates firmware crashes or power instability that may not yet have caused a full offline event.

According to Memfault (2026), observability should be designed into the firmware from the beginning. Firmware-level
data such as reboot reasons, connectivity state transitions, and memory usage are the most useful signals for
diagnosing device problems remotely.

## 3.3 Recommended monitoring payload structure

The monitoring payload reuses the existing telemetry endpoint and structure defined in the advice document on
telemetry communication. The `eventType` is set to `HEARTBEAT` and the `level` is set to `INFO`. All monitoring
fields are placed inside the existing `data` object.

```json
{
  "deviceCode": "bridge-01",
  "eventType": "HEARTBEAT",
  "state": "IdleClosed",
  "level": "INFO",
  "message": "Heartbeat",
  "data": {
    "uptimeMs": 125400,
    "rssi": -58,
    "freeHeap": 182340,
    "restartCount": 2
  }
}
```

### Field explanation

| Field          | Type   | Source on ESP32              | Description                                      |
|----------------|--------|------------------------------|--------------------------------------------------|
| `uptimeMs`     | number | `esp_timer_get_time() / 1000`| Milliseconds since last firmware boot            |
| `rssi`         | number | `esp_wifi_sta_get_ap_info()` | WiFi signal strength in dBm                      |
| `freeHeap`     | number | `esp_get_free_heap_size()`   | Available RAM in bytes                           |
| `restartCount` | number | Stored in NVS, incremented on boot | Number of reboots since first deployment   |

The `state` field should reflect the current functional state of the device at the moment the heartbeat is sent. This
ensures that even a heartbeat provides useful state information, not just a liveness signal.

## 3.4 Partial conclusion

Subquestion 2 — *Which payload fields should an embedded engineer include for monitoring purposes?*
The recommended monitoring payload uses the existing telemetry structure with `eventType: HEARTBEAT`. The `data`
object should include `uptimeMs`, `rssi`, `freeHeap`, and `restartCount`. These four fields are readable directly
from the ESP32 firmware and together provide enough information to detect connectivity degradation, memory pressure,
and firmware instability.

---

# 4. Connectivity and error handling

## 4.1 Introduction

This chapter examines how the embedded device should behave when a telemetry or heartbeat request fails. Because the
backend cannot distinguish between "device sent and API returned an error" and "device never sent", the embedded
engineer must decide what to do when a request does not succeed.

## 4.2 Handling failed requests

According to AWS (n.d.), when an IoT device is unable to send a message due to a network failure, the recommended
approach is to use exponential backoff with jitter for reconnection attempts. This means the device waits an
increasing amount of time between retries, with a small random variation added to prevent all devices from retrying
at the same moment after a shared network outage.

Microsoft Azure (n.d.) defines three retry policies for IoT devices: exponential backoff with jitter (the default),
custom retry logic, and no retry. The no-retry policy is described as suitable for scenarios with bandwidth or cost
constraints, or where the application explicitly accepts data loss. For devices on a stable local network — such as
Smart Heaven — some form of retry is preferable for events, but is less critical for heartbeats.

For heartbeats specifically, a failed send is less critical than a failed event send, because the next heartbeat will
arrive within 30 seconds regardless. For this reason, a single retry after a short delay (e.g. 5 seconds) is
sufficient for heartbeats. For state-change events, a single retry is also recommended to reduce the risk of
missing critical state transitions.

## 4.3 Recommended approach for Smart Heaven

The recommended error handling strategy for Smart Heaven is:

- **On a failed telemetry event** — wait 5 seconds and retry once. If the retry also fails, log the failure locally
  using `Serial.println` and continue normal operation. Do not attempt further retries, because the next telemetry
  event or heartbeat will update the backend within 30 seconds.
- **On a failed heartbeat** — do not retry. The next heartbeat will be sent within 30 seconds. According to Mohamadi (2025), retrying heartbeats increases the risk of sending duplicate entries to the backend, which adds unnecessary database load without improving monitoring accuracy.
- **On WiFi disconnection** — the ESP32 should use its built-in reconnect logic to re-establish the WiFi connection.
  Once reconnected, normal telemetry and heartbeat sending should resume automatically.

This approach is deliberately simple. Memfault (2026) notes that for embedded devices on local WiFi networks, the
monitoring strategy must respect hardware constraints and avoid complex buffering or queue logic unless the use case
explicitly requires guaranteed delivery.

## 4.4 Partial conclusion

Subquestion 3 — *How should the embedded device handle connectivity failures when sending monitoring data?*
For telemetry events, a single retry after 5 seconds is recommended. For heartbeats, no retry is needed because the
next heartbeat follows within 30 seconds. WiFi reconnection should be handled by the ESP32's built-in mechanism.
This approach keeps the firmware simple while reducing the risk of missing critical state-change events.

---

# 5. Firmware structure

## 5.1 Introduction

This chapter examines how the firmware should be structured to combine event-driven telemetry — which fires when
something happens — with periodic heartbeats — which fire on a timer regardless of whether anything happened.

## 5.2 Separating event-driven and timer-driven logic

According to Yalantis (2026), modern IoT firmware should be built around a modular architecture that separates
different responsibilities into distinct components. For a device that sends both events and heartbeats, this means
keeping the event-detection logic and the heartbeat-timer logic independent from each other.

Memfault (2026) emphasises that observability should be designed into the firmware from the start. For devices that
use a periodic heartbeat pattern, this means running two parallel loops: one that monitors sensors and fires events
when a state change is detected, and one that fires on a fixed timer to send a heartbeat regardless of what happened
in the event loop.

This separation is important because it prevents the heartbeat from being delayed or blocked by event processing. If
the device is handling a complex sensor event — such as a bridge detecting a boat and stepping through multiple
states — the heartbeat timer should still fire on schedule so that the backend continues to receive liveness signals.

## 5.3 Recommended firmware structure for Smart Heaven

The recommended firmware structure uses two independent tasks or loops:

```
Boot
  ↓
WiFi connect
  ↓
┌─────────────────────────────┐   ┌──────────────────────────────┐
│  Event loop (continuous)    │   │  Heartbeat timer (30s)       │
│                             │   │                              │
│  Read sensors               │   │  Read RSSI, heap, uptime     │
│  Detect state change        │   │  Build HEARTBEAT payload     │
│  Build telemetry payload    │   │  POST /api/v1/telemetry      │
│  POST /api/v1/telemetry     │   │  (no retry on failure)       │
│  Retry once on failure      │   └──────────────────────────────┘
└─────────────────────────────┘
```

In practice on an ESP32-S3, this can be implemented using either FreeRTOS tasks or `millis()`-based timing in the
main loop. According to Mechatronics LAB (n.d.), `millis()`-based timing is the recommended non-blocking approach
for ESP32 Arduino programming because it allows multiple tasks to run independently in the main loop without
blocking each other, which is exactly the separation needed here. Using `millis()` is simpler and avoids the
complexity of task synchronisation:

```cpp
unsigned long lastHeartbeat = 0;
const unsigned long HEARTBEAT_INTERVAL = 30000; // 30 seconds

void loop() {
  // Event-driven logic
  handleSensorsAndEvents();

  // Heartbeat timer
  if (millis() - lastHeartbeat >= HEARTBEAT_INTERVAL) {
    sendHeartbeat();
    lastHeartbeat = millis();
  }
}
```

The `handleSensorsAndEvents()` function handles state detection and sends telemetry events. The `sendHeartbeat()`
function reads system health metrics and sends the heartbeat payload. Both functions call the same telemetry
endpoint, keeping the firmware simple and consistent.

## 5.4 Partial conclusion

Subquestion 4 — *How should the firmware be structured to combine event-driven telemetry and periodic heartbeats?*
The recommended structure uses two independent loops: an event loop that detects state changes and sends telemetry
events, and a timer loop that fires every 30 seconds to send a heartbeat. On the ESP32, this can be implemented
using `millis()`-based timing in the main loop. This structure keeps event handling and heartbeat sending independent,
ensuring that heartbeats are sent reliably even during active event processing.

---

# 6. Request examples

## 6.1 Introduction

This chapter provides concrete request examples for embedded engineers. These examples show what a heartbeat request
looks like for two different device types, and how health metrics should be included alongside a regular telemetry
event.

## 6.2 Heartbeat request example

This example shows a heartbeat from `bridge-01` while the device is in its idle state.

```http
POST /api/v1/telemetry
Content-Type: application/json
x-api-key: <device-api-key>
```

```json
{
  "deviceCode": "bridge-01",
  "eventType": "HEARTBEAT",
  "state": "IdleClosed",
  "level": "INFO",
  "message": "Heartbeat",
  "data": {
    "uptimeMs": 125400,
    "rssi": -58,
    "freeHeap": 182340,
    "restartCount": 2
  }
}
```

This request results in the following backend behaviour:

```
DEVICE_STATE.state = IdleClosed (unchanged)
DEVICE.lastSeenAt = updated to current timestamp
LOG.eventType = HEARTBEAT
LOG.level = INFO
```

## 6.3 Health metrics in a telemetry event

Health metrics can also be included in a regular state-change event. This avoids a separate heartbeat request when
an event has just been sent and the `lastSeenAt` timestamp will already be updated.

```json
{
  "deviceCode": "traffic-light-01",
  "eventType": "TRAFFIC_LIGHT_CHANGED",
  "state": "GREEN",
  "level": "INFO",
  "message": "Traffic light changed from RED to GREEN",
  "data": {
    "previousState": "RED",
    "newState": "GREEN",
    "durationSeconds": 30,
    "pedestrianButtonPressed": false,
    "uptimeMs": 88200,
    "rssi": -62,
    "freeHeap": 175000,
    "restartCount": 0
  }
}
```

By including health metrics in every telemetry payload — not just in heartbeats — the backend receives more
frequent health data without requiring additional requests.

---

# 7. Conclusion

This advice document aimed to answer how embedded Smart Heaven devices should send monitoring data to the
Smart Heaven API.

From subquestion 1, it can be concluded that a 30-second heartbeat interval is suitable for Smart Heaven devices,
based on the one-third rule applied to a 90-second target detection window. This interval provides fast offline
detection on a local WiFi network without excessive network load.

Subquestion 2 showed that the recommended monitoring payload uses the existing telemetry structure with
`eventType: HEARTBEAT` and includes `uptimeMs`, `rssi`, `freeHeap`, and `restartCount` in the `data` object.
These four fields are directly readable from the ESP32 firmware and together cover the most important device health
signals.

Subquestion 3 demonstrated that for telemetry events, a single retry after 5 seconds is recommended. For heartbeats,
no retry is needed because the next one follows within 30 seconds. WiFi reconnection is handled by the ESP32's
built-in mechanism.

Subquestion 4 showed that the firmware should use two independent loops: an event loop for state-change detection
and a timer loop for heartbeats. On the ESP32, this can be implemented using `millis()`-based timing in the main
loop, which keeps the structure simple and avoids task synchronisation complexity.

**Based on these findings, the main question can be answered as follows:**
Embedded Smart Heaven devices should send monitoring data by extending their existing telemetry implementation with
a 30-second heartbeat that reports `uptimeMs`, `rssi`, `freeHeap`, and `restartCount`. Failed event requests
should be retried once after 5 seconds; failed heartbeats should not be retried. The firmware should use a
`millis()`-based timer loop alongside the existing event loop, keeping both independent and using the same
`POST /api/v1/telemetry` endpoint.

---

# 8. Recommendations

Based on the conclusions above, the following recommendations are made for embedded engineers implementing
device monitoring in Smart Heaven:

- Send a heartbeat every 30 seconds using `eventType: HEARTBEAT` and `level: INFO`, because this interval provides
  reliable offline detection within 90 seconds on a local WiFi network.

- Always include `uptimeMs`, `rssi`, `freeHeap`, and `restartCount` in the heartbeat payload, because these four
  fields are low-cost to read on the ESP32 and together cover the most common causes of device degradation.

- Include health metrics in regular telemetry events as well, because this gives the backend more frequent health
  data without requiring extra requests.

- Retry a failed telemetry event once after 5 seconds, but do not retry a failed heartbeat, because the next
  heartbeat will follow within 30 seconds regardless.

- Implement the heartbeat timer using `millis()` in the main loop rather than a separate FreeRTOS task, because
  this avoids task synchronisation complexity and is sufficient for a 30-second interval.

- Increment and persist a `restartCount` value in NVS (non-volatile storage) on every boot, because this allows
  the backend to detect firmware instability even when crashes are followed by a successful reconnect.

- Include the current device state in every heartbeat, because this ensures the backend always has an up-to-date
  state reference even during periods with no real events.

---

# 9. References

- Wallace, T. (2018, June 30). Monitoring AWS IoT connections. DevicePilot on Medium. Retrieved May 28, 2026,
  from https://medium.com/devicepilot/monitoring-aws-iot-connections-9f2b43c99cf8

- PUSR IoT. (2026, January 9). Optimization of heartbeat packet mechanism for serial to Ethernet converters.
  PUSR IoT. Retrieved May 28, 2026,
  from https://www.pusr.com/blog/Optimization-of-Heartbeat-Packet-Mechanism-for-Serial-to-Ethernet-Converters

- Memfault. (2026, January 22). The 2026 guide to monitoring IoT devices in the field. Memfault Blog. Retrieved May 28, 2026,
  from https://memfault.com/blog/the-2026-guide-to-monitoring-iot-devices-in-the-field/

- XDA Developers. (2026, January 2). I automated network monitoring my home with ESP32 boards. XDA Developers. Retrieved May 28, 2026,
  from https://www.xda-developers.com/i-automated-network-monitoring-my-home-with-esp32-boards/

- STS Collective. (2025, December 10). ESP32 IoT security guide. STS Collective. Retrieved May 28, 2026,
  from https://stscollective.com/blogs/blogging/esp32-security-essentials-secure-iot-projects-made-simple

- AWS. (n.d.). Failure management — Internet of Things (IoT) Lens. AWS Well-Architected Framework. Retrieved May 28, 2026,
  from https://docs.aws.amazon.com/wellarchitected/latest/iot-lens/failure-management.html

- Microsoft Azure. (n.d.). Manage device reconnections to create resilient applications. Microsoft Learn. Retrieved May 28, 2026,
  from https://learn.microsoft.com/en-us/azure/iot/concepts-manage-device-reconnections

- Yalantis. (2026, January 8). Firmware development for embedded IoT devices. Yalantis Blog. Retrieved May 28, 2026,
  from https://yalantis.com/blog/firmware-development-for-embedded-iot-devices/

- Interrupt / Memfault. (2020, September 2). Monitoring fleet health with heartbeat metrics. Interrupt Blog. Retrieved May 28, 2026,
  from https://interrupt.memfault.com/blog/device-heartbeat-metrics

- Mohamadi, Y. (2025, April 11). IoT device heartbeat tracking: Why rate limiting matters. Medium. Retrieved May 28, 2026,
  from https://medium.com/@yuseferi/iot-device-heartbeat-tracking-why-rate-limiting-matter-d8a9dd4cb76b

- Mechatronics LAB. (n.d.). Non-blocking delays with millis() for ESP32 Arduino programming. Mechatronics LAB. Retrieved May 28, 2026,
  from https://mechatronicslab.net/courses/esp32-arduino-programming-handbook/lessons/non-blocking-delays-with-millis-for-esp32-arduino-programming/