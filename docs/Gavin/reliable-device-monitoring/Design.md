# Reliable Device Monitoring - Design

- **Written by:** Gavin Tjin, software engineer
- **Date:** 28-05-2026
- **Classifications:** Public
- **Version:** 1.0
- **Target audience:** Backend engineers
- **Keywords:** IoT, monitoring, NestJS, PostgreSQL, database design, cron job, alerting, Smart City
- **Client:** Gerald Stap (mayor)
- **Company:** Smart Heaven

# Table of contents

1. Introduction
2. Database extension design
    - 2.1 Introduction
    - 2.2 Adding `lastSeenAt` to the DEVICE entity
    - 2.3 Updated ERD
    - 2.4 Partial conclusion
3. Offline detection job design
    - 3.1 Introduction
    - 3.2 NestJS scheduled jobs
    - 3.3 Offline detection flow
    - 3.4 Partial conclusion
4. Alerting flow design
    - 4.1 Introduction
    - 4.2 Alerting in IoT backends
    - 4.3 Recommended alerting flow for Smart Heaven
    - 4.4 Partial conclusion
5. Conclusion
6. Recommendations
7. References

---

# 1. Introduction

In the Smart City project **Smart Heaven**, the analysis established that the current backend lacks three monitoring
capabilities: last-seen tracking, heartbeat support, and automated alerting. The advice document addressed the
embedded side by defining the heartbeat interval and payload structure for the ESP32 devices.

This design document addresses the backend side. It is aimed at **backend engineers** responsible for extending the
NestJS API and PostgreSQL database to support reliable device monitoring.

The following main question is central to this design document:

**Why is the chosen backend design the most suitable approach for implementing reliable device monitoring in Smart
Heaven?**

To answer this question, the following subquestions are defined:

1. Why should `lastSeenAt` be added to the existing `DEVICE` entity rather than stored elsewhere?
2. Why is a NestJS scheduled job the most suitable design for offline detection?
3. Why is the chosen alerting flow the most suitable design for Smart Heaven?

This document first covers the database extension, then the offline detection job, and finally the alerting flow.

---

# 2. Database extension design

## 2.1 Introduction

This chapter examines which changes to the database structure are needed to support monitoring, and why those changes
belong in the `DEVICE` entity specifically.

## 2.2 Adding `lastSeenAt` to the DEVICE entity

The most fundamental requirement for offline detection is knowing when a device last communicated with the backend.
This is tracked through a `lastSeenAt` timestamp that is updated on every incoming telemetry POST.

According to GeeksforGeeks (2025), IoT device database designs commonly include a `status` field and a
last-communication timestamp directly on the device record, because these values reflect the current operational
state of the physical device rather than a historical event.

The `lastSeenAt` field belongs in the `DEVICE` entity for the same reason the `status` field already exists there:
both describe the physical availability of the device, not its functional behaviour. The design document for the
existing ERD established that the `DEVICE` entity stores operational information about the device itself, while
`DEVICE_STATE` stores functional runtime data and `LOG` stores historical events. A `lastSeenAt` timestamp is
operational metadata — it answers "is this device still communicating?" — and therefore belongs in `DEVICE`.

Storing `lastSeenAt` in `DEVICE_STATE` would be incorrect because `DEVICE_STATE` represents functional state (e.g.
`GREEN`, `OPEN`) and is not guaranteed to exist for every device. Storing it in `LOG` would require querying the
most recent log entry for each device on every offline check, which is inefficient and increases database load.

Placing `lastSeenAt` directly in `DEVICE` means the backend can update it with a single efficient write on every
telemetry POST, and read it with a simple query during the offline detection job.

### Updated DEVICE fields

| Field          | Type     | Description                                                  |
|----------------|----------|--------------------------------------------------------------|
| `last_seen_at` | datetime | Timestamp of the most recent telemetry POST from this device |

This field is updated by the `TelemetryService` at the end of every successful telemetry processing cycle,
regardless of whether the event was a heartbeat or a state-change event.

## 2.3 Updated ERD

The following ERD extends the existing Smart Heaven database design with the `last_seen_at` field added to the
`DEVICE` entity. All other entities and relationships remain unchanged.

```mermaid
erDiagram
    HARDWARE_TYPE {
        int id PK
        string key "RAILWAY_BARRIER | TRAFFIC_LIGHT | PARKING_SPOT"
        string name "Traffic Light"
        datetime created_at
        datetime updated_at
    }

    DEVICE {
        int id PK
        string name "Traffic light east"
        string code UK "TL-01-04"
        string description "Main intersection traffic light"
        int hardware_type_id FK
        string location_name "Main street intersection"
        string status "ONLINE | OFFLINE | MAINTENANCE | ERROR"
        boolean active "true"
        string api_key_hash "hashed_api_key_value"
        datetime last_seen_at "Updated on every telemetry POST"
        datetime installed_at
        datetime created_at
        datetime updated_at
    }

    DEVICE_STATE {
        int id PK
        int device_id FK
        string state "OPEN | GREEN | RED | OCCUPIED (device specific)"
        string status_message "Traffic flowing normally"
        json data "{ duration: 30 }"
        datetime created_at
        datetime updated_at
    }

    LOG {
        int id PK
        int device_id FK
        string level "INFO | WARNING | ERROR"
        string event_type "STATE_CHANGED | SENSOR_ERROR | DEVICE_STARTED | HEARTBEAT"
        string message "Traffic light switched from RED to GREEN"
        json payload "{ previousState: 'RED', newState: 'GREEN' }"
        datetime created_at
    }

    HARDWARE_TYPE ||--o{ DEVICE: contains
    DEVICE ||--o{ LOG: writes
    DEVICE ||--o| DEVICE_STATE: current_state
```

## 2.4 Partial conclusion

Subquestion 1 — *Why should `lastSeenAt` be added to the existing `DEVICE` entity rather than stored elsewhere?*
Adding `last_seen_at` to the `DEVICE` entity is the most suitable design because it stores operational metadata
alongside other operational fields such as `status` and `last_seen_at`. Placing it in `DEVICE_STATE` would be
semantically incorrect, and placing it in `LOG` would require inefficient queries during offline detection. Updating
`last_seen_at` on every telemetry POST is a single efficient write, keeping the design simple and consistent with
the existing entity responsibilities.

---

# 3. Offline detection job design

## 3.1 Introduction

This chapter examines how the backend should detect offline devices and what design is most suitable for Smart
Heaven. Simply storing `lastSeenAt` is not enough — the backend must also act on it by periodically checking
whether any device has exceeded the offline threshold.

## 3.2 NestJS scheduled jobs

According to the NestJS documentation (n.d.), NestJS provides a built-in task scheduling module (`@nestjs/schedule`)
that allows developers to run background jobs at defined intervals using the `@Cron()` decorator. This integrates
directly into the NestJS dependency injection system, which means scheduled jobs have access to all services and
repositories already defined in the application.

Dhandala (2026) describes task scheduling in NestJS as essential for background operations that must run
independently of incoming HTTP requests. Examples include sending emails, cleaning old data, and — directly
applicable here — checking whether connected devices are still reporting.

Using a NestJS scheduled job for offline detection is the most suitable approach for Smart Heaven because:

- The backend is already a NestJS application, so no additional infrastructure or separate process is needed.
- The `@Cron()` decorator allows the interval to be configured declaratively and changed without restructuring the
  code.
- The job runs inside the same application process, giving it direct access to the database through existing
  TypeORM repositories without requiring an additional service layer.

## 3.3 Offline detection flow

The offline detection job runs every 60 seconds and checks all active devices against the offline threshold of 90
seconds. This interval is shorter than the threshold to ensure that a device is marked offline promptly without
requiring an exact timing match between the heartbeat and the job.

The recommended flow is:

```
Every 60 seconds:
  1. Query all DEVICE records where active = true
  2. For each device:
     a. If last_seen_at IS NULL → skip (device has never reported)
     b. If NOW() - last_seen_at > 90 seconds AND status != 'OFFLINE'
        → Update DEVICE.status to 'OFFLINE'
        → Create LOG entry (level: WARNING, event_type: DEVICE_OFFLINE)
     c. If NOW() - last_seen_at <= 90 seconds AND status = 'OFFLINE'
        → Update DEVICE.status to 'ONLINE'
        → Create LOG entry (level: INFO, event_type: DEVICE_RECOVERED)
```

The job also handles recovery: when a device that was marked `OFFLINE` starts reporting again, the status is
updated to `ONLINE` and a recovery log entry is created. This ensures the dashboard always reflects the current
connectivity state without manual intervention.

Creating a `LOG` entry for both offline and recovery transitions is important because it makes connectivity changes
visible in the historical event log. Engineers can then query `LOG` to see when a device went offline and when it
recovered, which is useful for diagnosing intermittent connectivity issues.

According to GeeksforGeeks (2025), sending alerts and notifications based on predefined thresholds is a core
responsibility of IoT database and backend designs. Updating the device status and logging the transition satisfies
this responsibility within the existing data model.

## 3.4 Partial conclusion

Subquestion 2 — *Why is a NestJS scheduled job the most suitable design for offline detection?*
A NestJS scheduled job using `@Cron()` is the most suitable design because it integrates directly into the existing
application without requiring additional infrastructure, has access to all existing services and repositories, and
can be configured declaratively. The job runs every 60 seconds, checks all active devices against a 90-second
threshold, and updates `DEVICE.status` and creates a `LOG` entry for both offline and recovery transitions.

---

# 4. Alerting flow design

## 4.1 Introduction

This chapter examines how engineers should be notified when a device goes offline. Updating the database is
necessary but not sufficient — engineers must also receive a timely notification so they can respond without
manually checking the dashboard.

## 4.2 Alerting in IoT backends

According to UptimeRobot (n.d.), effective alerting in IoT systems requires defining conditions that indicate a
problem and then notifying the right person when those conditions are met. The notification mechanism should be
simple enough to implement and reliable enough to deliver alerts even during partial system failures.

ZenUML (2024) describes how alerting components in IoT systems fit into the overall architecture: a monitoring
component detects a threshold breach and passes the event to an alert dispatcher, which is responsible for sending
the notification to the appropriate channel. This separation keeps the detection logic independent from the
notification mechanism.

For Smart Heaven, the most practical notification channel during development is a **webhook** — an HTTP POST sent
to an external endpoint such as a Discord channel or a logging dashboard. According to Navixy (2025), webhooks in
IoT systems connect device events directly to external systems the moment an event occurs, without requiring custom
middleware. This makes them a practical choice for alerting because they are widely supported, require no additional
infrastructure on the backend side, and can be pointed at a different endpoint — such as email or SMS — without
changing the detection logic.

## 4.3 Recommended alerting flow for Smart Heaven

The recommended alerting flow extends the offline detection job defined in chapter 3. When the job marks a device
as `OFFLINE`, it fires a webhook notification in addition to updating the database.

```
Offline detection job detects device offline
  ↓
Update DEVICE.status = 'OFFLINE'
  ↓
Create LOG entry (WARNING, DEVICE_OFFLINE)
  ↓
Send webhook POST to configured alert URL
  └── Payload: { deviceCode, deviceName, offlineSince: lastSeenAt }
```

The webhook URL should be stored as an environment variable (`ALERT_WEBHOOK_URL`) so that it can be changed without
modifying the code. If the webhook call fails, the failure should be logged but must not cause the offline detection
job to fail — the database update is more important than the notification.

The alerting flow is designed with the following priorities:

- **Database update first** — the `DEVICE.status` and `LOG` entry are always written, regardless of whether the
  webhook succeeds.
- **Webhook as best effort** — a failed webhook is logged as a warning but does not block or retry.
- **One notification per transition** — the job only fires the webhook when the status changes from a non-`OFFLINE`
  state to `OFFLINE`, not on every subsequent job run while the device remains offline. This prevents alert fatigue.

According to ZenUML (2024), separating the alert dispatcher from the detection logic is important because it keeps
each component focused on a single responsibility. In Smart Heaven this is achieved by keeping the webhook call
inside the offline detection job but in a separate method that can be replaced or extended independently.

## 4.4 Partial conclusion

Subquestion 3 — *Why is the chosen alerting flow the most suitable design for Smart Heaven?*
A webhook-based alerting flow is the most suitable design because it requires no additional infrastructure, integrates
directly into the existing offline detection job, and can be pointed at any HTTP endpoint. The database update is
always written first; the webhook is sent as a best-effort notification. Firing the webhook only on the
offline transition — not on every job run — prevents alert fatigue while still ensuring engineers are notified
promptly.

---

# 5. Conclusion

This design document aimed to answer why the chosen backend design is the most suitable approach for implementing
reliable device monitoring in Smart Heaven.

From subquestion 1, it can be concluded that adding `last_seen_at` to the `DEVICE` entity is the most suitable
design because it stores operational metadata alongside other operational fields. It enables efficient single-write
updates on every telemetry POST and simple queries during offline detection, without incorrectly mixing concerns
with `DEVICE_STATE` or `LOG`.

Subquestion 2 showed that a NestJS scheduled job using `@Cron()` is the most suitable design for offline detection
because it integrates into the existing application without additional infrastructure, has direct access to all
repositories, and handles both offline marking and recovery automatically.

Subquestion 3 demonstrated that a webhook-based alerting flow is the most suitable design for Smart Heaven because
it is simple to implement, requires no extra infrastructure, and keeps the database update decoupled from the
notification mechanism. Firing the webhook only on transitions prevents alert fatigue.

**Based on these findings, the main question can be answered as follows:**
The chosen backend design — adding `last_seen_at` to `DEVICE`, running a `@Cron()` offline detection job every 60
seconds, and sending a webhook on the offline transition — is the most suitable approach because each component
has a single clear responsibility, integrates into the existing NestJS and PostgreSQL stack without additional
infrastructure, and correctly extends the existing entity design without mixing concerns.

---

# 6. Recommendations

Based on the design decisions above, the following recommendations are made for backend engineers implementing
device monitoring in Smart Heaven:

- Add `last_seen_at` as a nullable datetime field to the `DEVICE` entity and update it on every successful
  telemetry POST, because this is the foundation for all offline detection logic.

- Update `last_seen_at` inside the existing `TelemetryService` transaction so that it is always written together
  with the `DEVICE_STATE` update and the `LOG` entry, keeping all telemetry processing atomic.

- Run the offline detection job every 60 seconds using `@Cron()`, because this interval provides prompt detection
  within the 90-second threshold without overloading the database.

- Only mark a device `OFFLINE` when its `last_seen_at` is not null and has exceeded 90 seconds, because a null
  value means the device has never reported and should not be considered offline.

- Create a `LOG` entry for both `DEVICE_OFFLINE` and `DEVICE_RECOVERED` transitions, because this makes
  connectivity history visible and queryable without requiring a separate monitoring table.

- Store the webhook URL as an environment variable (`ALERT_WEBHOOK_URL`) and treat the webhook call as best effort,
  because the database update must never be blocked by a failed notification.

- Fire the webhook only on the `OFFLINE` transition, not on every job run while the device remains offline, because
  this prevents alert fatigue while still ensuring timely notification.

---

# 7. References

- GeeksforGeeks. (2025, July 23). How to design databases for IoT applications. GeeksforGeeks. Retrieved May 24, 2026,
  from https://www.geeksforgeeks.org/dbms/how-to-design-databases-for-iot-applications/

- NestJS. (n.d.). Task scheduling. NestJS Documentation. Retrieved May 24, 2026,
  from https://docs.nestjs.com/techniques/task-scheduling

- Dhandala, N. (2026, February 2). How to implement task scheduling in NestJS. OneUptime. Retrieved May 24, 2026,
  from https://oneuptime.com/blog/post/2026-02-02-nestjs-task-scheduling/view

- UptimeRobot. (n.d.). IoT monitoring. UptimeRobot Knowledge Hub. Retrieved May 24, 2026,
  from https://uptimerobot.com/knowledge-hub/devops/iot-monitoring/

- ZenUML. (2024, February 11). Sequence diagrams for event-driven architectures. ZenUML Blog. Retrieved May 24, 2026,
  from https://zenuml.com/blog/2024/02/11/2024/sequence-diagram-in-event-driven-architecture/

- Navixy. (2025, December 17). Webhook node in IoT Logic for real-time telematics automation. Navixy Blog. Retrieved May
  24, 2026,
  from https://www.navixy.com/blog/webhook-node-in-iot-logic/