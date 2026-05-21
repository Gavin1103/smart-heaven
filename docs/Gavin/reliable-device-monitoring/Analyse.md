# Reliable Device Monitoring - Analyse

- **Written by:** Gavin Tjin, software engineer
- **Date:** 21-05-2026
- **Classifications:** Public
- **Version:** 1.0
- **Target audience:** Backend and embedded engineers
- **Keywords:** IoT, monitoring, telemetry, Smart City, device health, observability
- **Client:** Gerald Stap (mayor)
- **Company:** Smart Heaven

# Table of contents

1. Introduction
2. Monitoring in Smart City systems  
   2.1 Introduction  
   2.2 What is monitoring  
   2.3 Why monitoring is important for Smart City devices  
   2.4 Partial conclusion
3. What to monitor from Smart City devices  
   3.1 Introduction  
   3.2 Device connectivity and availability  
   3.3 Telemetry and event data  
   3.4 System health metrics  
   3.5 Partial conclusion
4. Monitoring methods for Smart City devices  
   4.1 Introduction  
   4.2 Push-based monitoring  
   4.3 Pull-based monitoring  
   4.4 Log aggregation  
   4.5 Alerting  
   4.6 Partial conclusion
5. Real-world monitoring in Smart City systems  
   5.1 Introduction  
   5.2 Industry monitoring approaches  
   5.3 Applying real-world approaches to Smart Heaven  
   5.4 Partial conclusion
6. Conclusion
7. Recommendations
8. References

# 1. Introduction

In the Smart City project **Smart Heaven**, multiple embedded devices such as railway barriers, traffic lights, and
parking sensors operate continuously in a physical environment. These devices send telemetry data to the backend API and
must remain operational to ensure the city model functions reliably.

As a backend developer, ensuring that these devices are monitored is essential. Without monitoring, it is impossible to
know whether a device is still online, whether it is sending data at the expected rate, or whether a fault has occurred.
A device can fail silently — its physical components may continue to operate while its data connection has dropped —
without monitoring this goes completely undetected.

This research is specifically aimed at backend developers and embedded engineers who are responsible for maintaining
reliable communication between Smart City devices and the backend. It provides insight into what monitoring means in an
IoT context, what data should be collected, and which methods can be used.

This research focuses on the following main question:

**How can Smart City (IoT) devices be monitored?**

To answer this, the following subquestions are defined:

- What is monitoring in Smart City systems?
- Why is monitoring important for Smart City (IoT) devices?
- What information should be monitored from Smart City devices?
- Which methods can be used to monitor Smart City (IoT) devices?
- How are Smart City (IoT) devices monitored in real-world systems?

This research first explores what monitoring means and why it is necessary, then examines what data should be collected,
followed by the methods available to collect and act on that data, and finally how this is applied in practice.

# 2. Monitoring in Smart City systems

## 2.1 Introduction

This chapter defines what monitoring means in the context of Smart City IoT devices and explains why it is a necessary
part of any reliable system.

## 2.2 What is monitoring

According to Spotflow (n.d.), monitoring and observability are two closely related but distinct concepts in IoT
systems.

**Monitoring** is the process of continuously collecting, recording, and analysing data from devices and systems to
determine their current status. It answers the question: *what is happening right now?* This includes tracking metrics
such as whether a device is online, how often it sends data, and whether errors have occurred.

**Observability** goes a step further. It is the ability to understand the internal state of a system based on the data
it produces externally. It answers the question: *why is this happening?* This is achieved through three types of data:
metrics (numerical measurements), logs (recorded events), and traces (the path of a request through a system).

In a Smart City context, monitoring means tracking the operational status and behaviour of all deployed IoT devices in
real time. For Smart Heaven this includes devices such as railway barriers, traffic lights, and parking sensors that
are physically installed and continuously active.

## 2.3 Why monitoring is important for Smart City devices

According to Splunk (n.d.), IoT monitoring is essential because IoT devices operate in physical environments that
are difficult to control. Devices can lose power, lose network connectivity, or malfunction without any visible
indication. Unlike a web application that shows an error page when it fails, an embedded device may simply stop
reporting data while appearing to operate normally.

Spotflow (n.d.) identifies several specific reasons why monitoring matters for IoT systems:

- **Silent failures** — devices can stop sending data without generating an error. Without monitoring, these failures
  go undetected until a human physically inspects the device.
- **Early fault detection** — monitoring allows anomalies such as unexpected state changes, increased error rates, or
  abnormal sensor values to be detected before they cause a larger problem.
- **Preventive maintenance** — by tracking device behaviour over time, patterns that indicate hardware degradation
  can be identified before complete failure.
- **System reliability** — in a Smart City where physical infrastructure such as traffic control depends on device
  data, unreliable devices can have real consequences for safety and operation.

UptimeRobot (n.d.) adds that device availability monitoring ensures that the backend can detect when a device has gone
offline and trigger an alert, allowing engineers to respond quickly instead of discovering the problem hours or days
later.

For Smart Heaven specifically, a railway barrier that loses connectivity could mean the system has no information about
whether the barrier is open or closed. Without monitoring, this situation would not be noticed until someone observes
the physical device.

## 2.4 Partial conclusion

Monitoring in Smart City systems is the continuous process of collecting and analysing data from IoT devices to track
their status and behaviour. It differs from observability in that monitoring focuses on the current state, while
observability focuses on understanding why a certain state occurred.

Monitoring is important for Smart City devices because embedded devices can fail silently, issues are difficult to
detect remotely without data, and the consequences of undetected failures can directly affect the reliability of
physical infrastructure. Therefore, monitoring is a required part of any Smart City deployment.

---

# 3. What to monitor from Smart City devices

## 3.1 Introduction

This chapter examines which data should be collected from Smart City devices. Monitoring is only effective when the
right information is captured — too little and failures go undetected, too much and the signal is lost in noise.

## 3.2 Device connectivity and availability

The most fundamental metric for any IoT device is whether it is connected and reachable.

According to UptimeRobot (n.d.), the first thing to monitor for any connected device is its availability. This means
tracking whether the device is actively communicating with the backend and when it was last seen.

In practice, this is tracked through a **last-seen timestamp** — the time at which the device last successfully
communicated with the backend. If this timestamp exceeds a defined threshold (for example, no contact in the last 5
minutes), the device is considered offline.

A related concept is the **heartbeat**: a periodic signal that a device sends purely to indicate it is still running,
even when there is no event to report. This allows the backend to distinguish between "no events, but alive" and
"completely offline".

For Smart Heaven, each device should report a last-seen time. If no data has arrived for a configurable period, this
indicates a connectivity problem.

## 3.3 Telemetry and event data

Beyond connectivity, devices should report what they are doing. According to Spotflow (n.d.),
telemetry is the automated collection and transmission of data from remote devices. In an IoT context, this includes:

- **State transitions** — recording when a device moves from one state to another (e.g. a railway barrier
  transitioning from `Closed` to `Opening`)
- **Event type and severity** — categorising events by type (e.g. `BRIDGE_OPENED`, `FAULT_ENTERED`) and by severity
  level (`INFO`, `WARN`, `ERROR`)
- **Sensor readings** — capturing sensor values at the moment an event occurs, such as whether a boat was detected,
  stepper motor position, or obstacle detection status
- **Device uptime** — how long the device has been running since its last restart, which can indicate unexpected
  reboots

Splunk (n.d.) emphasises that event-level telemetry is important because it provides the context needed to understand
why a device reached a certain state, not just what state it is in.

## 3.4 System health metrics

In addition to events, lower-level health metrics provide insight into how the device hardware is performing.

According to Spotflow (n.d.), useful system health metrics for IoT devices include:

- **WiFi signal strength (RSSI)** — a weak signal can cause intermittent connectivity problems before a device goes
  fully offline
- **Memory usage** — devices with limited RAM can become unstable if memory is exhausted
- **Restart count** — frequent restarts indicate firmware crashes or power instability
- **Error rate** — the ratio of error-level events to total events over a time window; a rising error rate signals
  degrading hardware or software

For embedded devices like the ESP32-S3 used in Smart Heaven, not all of these metrics are easily available, but uptime,
restart detection, and WiFi signal strength can be included in telemetry payloads with relatively little effort.

## 3.5 Partial conclusion

Effective monitoring of Smart City devices requires data across three categories: connectivity (is the device online
and when was it last seen?), telemetry (what events are occurring and in what states?), and system health (how is the
hardware performing?).

For Smart Heaven, the most important data points are last-seen timestamps, state transitions with event types and
severity levels, fault events, and sensor snapshots at the moment of each event. These together provide enough
information to detect both sudden failures and gradual degradation.

---

# 4. Monitoring methods for Smart City devices

## 4.1 Introduction

This chapter examines which methods can be used to collect and act on monitoring data from Smart City IoT devices.
Several approaches exist, each with different trade-offs in terms of implementation complexity, suitability for
embedded hardware, and the type of information they capture.

## 4.2 Push-based monitoring

In a push-based approach, the device initiates communication and sends data to the backend when an event occurs or at
a regular interval.

According to Spotflow (n.d.), push-based telemetry is the most common approach for IoT devices because it works well
with devices that are behind a firewall or NAT, do not have a fixed IP address, and only have outbound HTTP or MQTT
access — which describes most embedded WiFi devices.

The device sends a payload (typically JSON over HTTP or MQTT) to a backend endpoint. The backend stores the data and
can evaluate it against alerting rules.

Push-based monitoring is well-suited for Smart Heaven because the ESP32 devices already communicate outbound to the
backend API via HTTP POST. This pattern extends naturally to include heartbeats and health metrics in the same payloads.

A limitation of push-based monitoring is that it relies on the device being alive and connected. If the device is
offline, no data arrives and the backend must infer the failure from the absence of expected data.

## 4.3 Pull-based monitoring

In a pull-based approach, the backend periodically queries the device for its current status.

According to Splunk (n.d.), pull-based monitoring is common for services and servers where the backend has a stable
network path to the device. A monitoring agent sends a request to the device's endpoint and checks the response.

For embedded IoT devices, pull-based monitoring is generally less suitable because embedded devices typically do not
run an HTTP server, may be behind NAT, and have limited resources for handling inbound connections. For Smart Heaven's
ESP32 devices, this approach is not practical.

Pull-based monitoring is more applicable for monitoring the backend API itself — the backend can be polled from an
external monitoring service to verify it is responding correctly.

## 4.4 Log aggregation

Log aggregation is the collection of log output from all devices and services into a centralised store where it can
be searched and analysed.

According to Spotflow (n.d.), centralised logging is a core part of observability because it allows engineers to trace
the sequence of events that led to a fault. Without aggregated logs, diagnosing a problem requires accessing each
device or service individually.

For Smart Heaven, the backend already stores telemetry events per device in a PostgreSQL database. This acts as a
basic form of log aggregation for device events. Extending this with a structured log level (`INFO`, `WARN`, `ERROR`)
allows queries such as "show all ERROR events from the last hour across all devices".

## 4.5 Alerting

Alerting transforms raw monitoring data into actionable notifications. According to UptimeRobot (n.d.), effective
alerting requires defining thresholds and conditions that indicate a problem, then notifying the right person when
those conditions are met.

Common alerting conditions for IoT devices include:

- **Device offline** — no data received within a defined time window (e.g. last seen more than 5 minutes ago)
- **Error rate threshold** — more than a defined number of ERROR-level events in a time period
- **Unexpected state** — a device remains in a fault state for longer than expected
- **Missing heartbeat** — a device that normally reports every 30 seconds has not reported in 2 minutes

Alerting can be implemented at different levels: within the backend API (a scheduled job checks device last-seen
timestamps), using a dedicated monitoring service, or using platform-level alerting from the hosting provider.

## 4.6 Partial conclusion

The most suitable monitoring method for Smart City devices like the ESP32-based nodes in Smart Heaven is push-based
monitoring, because embedded devices naturally communicate outbound and cannot easily accept inbound connections. This
should be combined with centralised log aggregation in the backend database and alerting rules that detect offline
devices or elevated error rates.

Pull-based monitoring is not appropriate for the embedded devices themselves but can be used to monitor the backend
API's availability from an external service.

---

# 5. Real-world monitoring in Smart City systems

## 5.1 Introduction

This chapter examines how Smart City and IoT systems are monitored in practice. Real-world examples provide insight
into which approaches are most effective and what lessons can be applied to Smart Heaven.

## 5.2 Industry monitoring approaches

According to Splunk (n.d.), large-scale IoT deployments typically use a combination of time-series databases, event
streaming, and dashboards to monitor device fleets. Common patterns include:

- **Device shadow / digital twin** — maintaining a server-side record of the last known state of each device. When
  a device reconnects after being offline, it synchronises its state with the backend. This makes it possible to
  always query the "current" state of any device without the device needing to be online at the moment of the query.

- **Time-series storage** — storing telemetry events as timestamped records allows querying trends over time, such
  as how often a device faults per day or how signal strength has changed over a week.

- **Fleet-level dashboards** — displaying an overview of all devices at once, colour-coding devices by status
  (online, offline, fault), and allowing drill-down into individual device history.

Spotflow (n.d.) highlights that in production IoT systems, the distinction between monitoring and observability
becomes important at scale. Monitoring tells you that device `bridge-01` is offline. Observability tells you that it
went offline 3 minutes after receiving a specific command, which combined with its last telemetry event points to a
firmware crash in a particular state.

## 5.3 Applying real-world approaches to Smart Heaven

The Smart Heaven backend already implements several of these patterns:

- The `device-state` endpoint provides a **device shadow** — a single record per device holding its last known state.
  Any client can query `GET /device-state/:deviceId` to get the current status without requiring the device to be
  actively connected.

- The `telemetry` endpoint stores **time-series event data** — every state transition, fault, and sensor reading is
  stored with a timestamp, device code, event type, severity level, and a sensor snapshot.

- The `log` module provides **structured logging** at the backend level.

What is currently missing to complete the monitoring picture:

- **Last-seen tracking** — the backend does not yet calculate or expose when a device was last heard from. Adding a
  `lastSeenAt` field to the device record, updated on every telemetry POST, would enable offline detection.

- **Heartbeat support** — devices do not yet send a periodic signal when no event has occurred. A dedicated heartbeat
  telemetry event (e.g. `HEARTBEAT` event type, `INFO` level) would allow the backend to detect silent failures.

- **Alerting** — there is no current mechanism to notify engineers when a device goes offline or enters a fault state.
  This could be implemented as a scheduled backend job or through an external monitoring service.

## 5.4 Partial conclusion

Real-world IoT monitoring in Smart City systems combines device shadows, time-series event storage, fleet dashboards,
and active alerting. Smart Heaven already implements a device shadow and time-series telemetry storage.

The gaps are last-seen tracking, heartbeat events from firmware, and automated alerting. Closing these gaps would make
the monitoring system significantly more reliable, enabling the backend to detect offline or malfunctioning devices
automatically rather than relying on manual checks.

---

# 6. Conclusion

This research aimed to answer how Smart City (IoT) devices can be monitored.

From the first subquestion, it can be concluded that monitoring in Smart City systems is the continuous process of
collecting and analysing operational data from IoT devices to determine their current status and detect failures.
It is distinct from observability, which focuses on understanding why a failure occurred.

The second subquestion showed that monitoring is important for Smart City devices because embedded devices can fail
silently, failures are difficult to detect remotely without data, and the consequences of undetected failures can
directly affect the reliability of physical infrastructure.

The third subquestion demonstrated that the data to monitor falls into three categories: device connectivity (last
seen, online/offline status, heartbeat), telemetry and event data (state transitions, event types, severity levels,
sensor snapshots), and system health metrics (uptime, restart count, WiFi signal strength, error rate).

The fourth subquestion showed that push-based monitoring is the most suitable method for embedded IoT devices because
they communicate outbound and cannot easily accept inbound connections. This should be combined with centralised log
aggregation and alerting rules for offline detection and error thresholds.

The fifth subquestion demonstrated that real-world IoT systems use device shadows, time-series event storage, and
fleet dashboards. Smart Heaven already implements a device shadow and time-series telemetry storage, but lacks
last-seen tracking, heartbeat events, and automated alerting.

**Based on these findings, the main research question can be answered as follows:**
Smart City (IoT) devices can be monitored by having each device push telemetry events and heartbeat signals to a
centralised backend, storing these as time-series records, maintaining a device shadow with last-seen timestamps,
and running alerting rules that detect when a device goes offline or reports elevated error rates.

# 7. Recommendations

Based on the research findings, the following recommendations are made for implementing reliable device monitoring in
Smart Heaven:

- Add a `lastSeenAt` field to the device record in the backend database and update it on every incoming telemetry POST,
  because this enables the backend to determine whether a device is still actively communicating without requiring a
  separate tracking mechanism.

- Implement heartbeat events in the firmware by sending a periodic telemetry event (e.g. `HEARTBEAT`, `INFO` level)
  every 30–60 seconds when no other event has occurred, because push-based monitoring cannot detect a silent device
  without a regular signal.

- Add an offline detection job to the backend that periodically checks whether any device's `lastSeenAt` exceeds a
  configurable threshold and marks the device as offline in the device-state table, because this transforms passive
  data collection into active failure detection.

- Include WiFi signal strength (RSSI) and device uptime in telemetry payloads, because these metrics allow gradual
  connectivity degradation to be detected before a device goes completely offline.

- Build a fleet status overview in the dashboard that displays all devices with their online/offline status and last
  event, because this gives engineers a single view to identify which devices require attention without querying each
  device individually.

# 8. References

- Spotflow. (n.d.). A practical guide to monitoring & observability of IoT devices. Spotflow. Retrieved May 21, 2026,
  from https://spotflow.io/blog/spotflow-io-blog-a-practical-guide-to-monitoring-observability-of-iot-devices/

- Splunk. (n.d.). IoT monitoring. Splunk. Retrieved May 21, 2026,
  from https://www.splunk.com/en_us/blog/learn/iot-monitoring.html

- UptimeRobot. (n.d.). IoT monitoring. UptimeRobot Knowledge Hub. Retrieved May 21, 2026,
  from https://uptimerobot.com/knowledge-hub/devops/iot-monitoring/
