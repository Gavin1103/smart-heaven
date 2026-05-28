# Reliable Device Monitoring - Realise

- **Written by:** Gavin Tjin, software engineer
- **Date:** 28-05-2026
- **Classifications:** Public
- **Version:** 1.0
- **Target audience:** Backend engineers
- **Keywords:** IoT, monitoring, NestJS, PostgreSQL, cron job, telemetry, device shadow, offline detection, Smart City
- **Client:** Gerald Stap (mayor)
- **Company:** Smart Heaven

# Table of contents

1. Introduction
2. Push-based telemetry reception
    - 2.1 Introduction
    - 2.2 Requirement
    - 2.3 Implementation
    - 2.4 Verification
    - 2.5 Partial conclusion
3. Device shadow
    - 3.1 Introduction
    - 3.2 Requirement
    - 3.3 Implementation
    - 3.4 Verification
    - 3.5 Partial conclusion
4. Structured log storage
    - 4.1 Introduction
    - 4.2 Requirement
    - 4.3 Implementation
    - 4.4 Verification
    - 4.5 Partial conclusion
5. Offline detection
    - 5.1 Introduction
    - 5.2 Requirement
    - 5.3 Implementation
    - 5.4 Verification
    - 5.5 Partial conclusion
6. Monitoring dashboard
    - 6.1 Introduction
    - 6.2 Requirement
    - 6.3 Implementation
    - 6.4 Verification
    - 6.5 Partial conclusion
7. Conclusion
8. Recommendations
9. References

---

# 1. Introduction

This document describes the realisation of reliable device monitoring in the Smart Heaven project and demonstrates that
the implementation satisfies the requirements established in the analysis and design documents.

The analysis concluded that Smart City (IoT) devices can be monitored by having each device push telemetry events and
heartbeat signals to a centralised backend, storing these as time-series records, maintaining a device shadow with
last-seen timestamps, and running alerting rules that detect when a device goes offline or reports elevated error rates.

The design document defined the following concrete requirements for the backend:

1. Push-based telemetry endpoint that receives events from embedded devices
2. `lastSeenAt` updated atomically on every telemetry POST
3. A device shadow (`DEVICE_STATE` table) that always holds the current state of each device
4. Structured log storage with `level`, `eventType`, and `payload`
5. An offline detection job that runs every 60 seconds and checks whether devices have exceeded the 90-second threshold
6. A webhook notification sent on the OFFLINE transition to alert engineers

This realisation document is targeted at **backend engineers** who need to verify that the implementation covers these
requirements.

The following main question is central to this document:

**How was reliable device monitoring realised in the Smart Heaven backend, and does the implementation satisfy the
requirements established in the analysis?**

To answer this question, the following subquestions are defined:

1. How was push-based telemetry reception implemented, and does it satisfy the requirement to track device activity and
   update `lastSeenAt` atomically?
2. How was the device shadow implemented, and does it allow querying the current state of any device at any time?
3. How was structured log storage implemented, and does it support per-device event history with level-based
   filtering?
4. How was offline detection implemented, and does the backend automatically detect and mark devices as offline
   within the 90-second threshold?
5. How was monitoring made visible to engineers in the dashboard?

---

# 2. Push-based telemetry reception

## 2.1 Introduction

This chapter examines how the telemetry endpoint was implemented and demonstrates that it satisfies the push-based
monitoring requirement and the `lastSeenAt` update requirement from the design.

## 2.2 Requirement

The analysis concluded (section 4.2) that push-based monitoring is the most suitable method for Smart City devices
because embedded devices communicate outbound and cannot accept inbound connections. The design document specified
that `lastSeenAt` must be updated inside the same database transaction as the state and log writes, so that all three
updates are always written together or not at all.

## 2.3 Implementation

The telemetry endpoint is a single `POST /telemetry` route that accepts a structured payload from any embedded
device. The payload is validated using a DTO that enforces all required fields:

```typescript
// apps/api/src/modules/telemetry/dto/create-telemetry.dto.ts
export class CreateTelemetryDto {
    deviceCode: string;   // identifies the device (e.g. "bridge-01")
    eventType: string;    // e.g. "BRIDGE_OPENED" or "HEARTBEAT"
    state: string;        // current functional state (e.g. "Open", "IdleClosed")
    level: LogLevel;      // INFO | WARNING | ERROR
    message: string;      // human-readable description
    data?: object;        // optional sensor snapshot / health metrics
}
```

The controller routes the request through the service to the repository, where everything is handled inside a single
Prisma transaction. According to Prisma (n.d.), grouping multiple database operations inside `$transaction` ensures
that either all operations succeed or none are executed, which prevents the device shadow from becoming inconsistent
with the log history:

```typescript
// apps/api/src/modules/telemetry/telemetry.repository.ts
async createTelemetry(dto: CreateTelemetryDto, device: Device) {
    await this.prisma.$transaction(async (tx) => {
        // 1. Upsert the device shadow with the latest state
        await tx.deviceState.upsert({
            where: { deviceId: device.id },
            update: { state: dto.state, statusMessage: dto.message, data: dto.data },
            create: { deviceId: device.id, state: dto.state,
                      statusMessage: dto.message, data: dto.data },
        });

        // 2. Append a log entry for event history
        await tx.log.create({
            data: {
                deviceId: device.id,
                level: dto.level,
                eventType: dto.eventType,
                message: dto.message,
                payload: dto.data,
            },
        });

        // 3. Update lastSeenAt and mark device ONLINE
        await tx.device.update({
            where: { id: device.id },
            data: { lastSeenAt: new Date(), status: 'ONLINE' },
        });
    });
}
```

All three writes — `DEVICE_STATE`, `LOG`, and `DEVICE.lastSeenAt` — are wrapped in one transaction. If any write
fails, all three are rolled back, which prevents the device shadow from becoming inconsistent with the log history.

## 2.4 Verification

A heartbeat sent by an ESP32 device as described in the advice document:

```http
POST /telemetry
Content-Type: application/json
X-Api-Key: bridge-01.<secret>

{
  "deviceCode": "bridge-01",
  "eventType": "HEARTBEAT",
  "state": "IdleClosed",
  "level": "INFO",
  "message": "Heartbeat",
  "data": { "uptimeMs": 125400, "rssi": -58, "freeHeap": 182340, "restartCount": 2 }
}
```

After this POST, the database state satisfies all three requirements simultaneously:

| Table          | Field        | Value                                        |
|----------------|--------------|----------------------------------------------|
| `device_states`| `state`      | `IdleClosed`                                 |
| `device_states`| `data`       | `{ uptimeMs, rssi, freeHeap, restartCount }` |
| `logs`         | `eventType`  | `HEARTBEAT`                                  |
| `logs`         | `level`      | `INFO`                                       |
| `devices`      | `lastSeenAt` | timestamp of this request                    |
| `devices`      | `status`     | `ONLINE`                                     |

The endpoint returns HTTP 204 No Content on success, consistent with the API convention for write-only operations.

## 2.5 Partial conclusion

Subquestion 1 — *How was push-based telemetry reception implemented, and does it satisfy the requirement to track
device activity and update `lastSeenAt` atomically?*

The `POST /telemetry` endpoint receives push-based events from embedded devices and processes them in a single
database transaction that simultaneously updates the device shadow, appends a log entry, and sets `lastSeenAt` on
the device record. This satisfies the push-based monitoring requirement from the analysis and the atomic `lastSeenAt`
update requirement from the design document. Because all three writes are in one transaction, the system cannot reach
a partial state where, for example, the log entry exists but `lastSeenAt` was not updated.

---

# 3. Device shadow

## 3.1 Introduction

This chapter examines how the device shadow was implemented and demonstrates that it allows the current state of any
device to be queried at any time, including when the device is not actively connected.

## 3.2 Requirement

The analysis (section 5.2) identified the device shadow as the primary real-world monitoring pattern used in Smart
City IoT systems. A device shadow maintains a server-side record of the last known state so that the backend can
always answer "what state is this device in?" without requiring the device to be online at that moment. The design
document required a single `DEVICE_STATE` record per device that is upserted on every telemetry POST.

## 3.3 Implementation

The `device_states` table stores exactly one record per device. The Prisma model enforces this with a `@unique`
constraint on `deviceId`:

```prisma
// apps/api/prisma/models/deviceState.prisma
model DeviceState {
    id            Int      @id @default(autoincrement())
    deviceId      Int      @unique        // one record per device
    state         String                  // last known functional state
    statusMessage String?
    data          Json?                   // last known sensor snapshot
    updatedAt     DateTime @updatedAt     // when the state last changed
    createdAt     DateTime @default(now())
}
```

Two read endpoints expose the device shadow:

```typescript
// apps/api/src/modules/device-state/device-state.controller.ts

// Single device — used by the dashboard detail view
@Get('/:deviceId')
getByDeviceId(@Param('deviceId', ParseIntPipe) deviceId: number) {
    return this.deviceStateService.getByDeviceId(deviceId);
}

// Batch endpoint — used by the dashboard to load all states in one request
@Get()
getByDeviceIds(@Query('deviceIds') deviceIds: string) {
    const ids = (deviceIds ?? '').split(',').map(Number).filter(n => !isNaN(n) && n > 0);
    return this.deviceStateService.getByDeviceIds(ids);
}
```

The batch endpoint (`GET /device-state?deviceIds=1,2,3`) was added specifically to replace N parallel requests that
the dashboard previously sent on each page load, which was exhausting the 10-requests-per-minute throttler limit.

## 3.4 Verification

A query after a device has sent telemetry:

```http
GET /device-state/1
Authorization: Bearer <jwt>
```

Response:

```json
{
  "success": true,
  "data": {
    "id": 4,
    "deviceId": 1,
    "state": "IdleClosed",
    "statusMessage": "Heartbeat",
    "data": { "uptimeMs": 125400, "rssi": -58, "freeHeap": 182340, "restartCount": 2 },
    "updatedAt": "2026-05-28T10:14:22.000Z"
  }
}
```

The same state is returned even if the device is currently offline, because the shadow persists the last known value.
This satisfies the requirement that state should be queryable without the device being actively connected.

## 3.5 Partial conclusion

Subquestion 2 — *How was the device shadow implemented, and does it allow querying the current state of any device
at any time?*

The `DEVICE_STATE` table stores exactly one record per device, enforced by a unique constraint on `deviceId`. The
`deviceState.upsert` in the telemetry transaction keeps this record current on every incoming event. Two read
endpoints allow querying by single ID and in batch. The device shadow is available even when the device is offline,
satisfying the real-world monitoring requirement from the analysis.

---

# 4. Structured log storage

## 4.1 Introduction

This chapter examines how structured log storage was implemented and demonstrates that it supports per-device event
history with log levels and event types that can be filtered.

## 4.2 Requirement

The analysis (section 4.4) concluded that centralised log aggregation is a core part of observability. The design
specified that each telemetry event should create a `LOG` record with a `level` (`INFO`, `WARNING`, `ERROR`), an
`eventType` (e.g. `BRIDGE_OPENED`, `HEARTBEAT`, `DEVICE_OFFLINE`), and an optional `payload` that holds the sensor
snapshot at the time of the event.

## 4.3 Implementation

The `LOG` model stores structured events per device:

```prisma
// apps/api/prisma/models/log.prisma
model Log {
    id        Int      @id @default(autoincrement())
    deviceId  Int
    level     LogLevel @default(INFO)   // INFO | WARNING | ERROR
    eventType String                    // BRIDGE_OPENED | HEARTBEAT | DEVICE_OFFLINE | ...
    message   String
    payload   Json?                     // sensor snapshot at event time

    createdAt DateTime @default(now())

    @@index([deviceId])
    @@index([eventType])
    @@index([level])
    @@index([createdAt])
}
```

Database indexes are placed on `deviceId`, `level`, `eventType`, and `createdAt` to support the filter queries
the dashboard and monitoring job both use.

The log retrieval endpoint supports paginated queries filtered by `deviceId`:

```typescript
// apps/api/src/modules/log/log.controller.ts
@Get()
findMany(
    @Query('page') page?: string,
    @Query('limit') limit?: string,
    @Query('deviceId') deviceId?: string,
) {
    return this.logService.findMany(
        page ? parseInt(page) : 1,
        limit ? parseInt(limit) : 25,
        deviceId ? parseInt(deviceId) : undefined,
    );
}
```

Log entries are automatically created in three situations:

1. **Every telemetry POST** — the `TelemetryRepository` transaction appends a log entry with the event type, level,
   and sensor data from the payload.
2. **Offline transition** — the `DeviceMonitoringService` creates a `WARNING` level `DEVICE_OFFLINE` entry when a
   device exceeds the threshold.
3. **Recovery transition** — the same service creates an `INFO` level `DEVICE_RECOVERED` entry when a device resumes
   reporting.

## 4.4 Verification

A log query for a single device returns paginated results with level and event type per entry:

```http
GET /logs?deviceId=1&page=1&limit=5
Authorization: Bearer <jwt>
```

Response:

```json
{
  "success": true,
  "data": [
    {
      "id": 12,
      "deviceId": 1,
      "level": "WARNING",
      "eventType": "DEVICE_OFFLINE",
      "message": "Device went offline. Last seen at 2026-05-28T10:00:00.000Z.",
      "payload": null,
      "createdAt": "2026-05-28T10:02:00.000Z"
    },
    {
      "id": 11,
      "deviceId": 1,
      "level": "INFO",
      "eventType": "HEARTBEAT",
      "message": "Heartbeat",
      "payload": { "uptimeMs": 125400, "rssi": -58, "freeHeap": 182340, "restartCount": 2 },
      "createdAt": "2026-05-28T09:59:52.000Z"
    }
  ],
  "pagination": { "total": 12, "page": 1, "limit": 5, "totalPages": 3 }
}
```

The `DEVICE_OFFLINE` entry with level `WARNING` shows that the monitoring job created a log record when the device
went offline, making the event traceable in the device history alongside regular telemetry events.

## 4.5 Partial conclusion

Subquestion 3 — *How was structured log storage implemented, and does it support per-device event history with
level-based filtering?*

The `LOG` table stores every event with a level, event type, message, and optional payload. Database indexes on all
filter fields ensure efficient queries. Log entries are created automatically by three components: the telemetry
transaction, the offline detection job, and the recovery detection in the same job. The `GET /logs` endpoint supports
per-device pagination, satisfying the log aggregation requirement from the analysis.

---

# 5. Offline detection

## 5.1 Introduction

This chapter examines how the offline detection job was implemented and demonstrates that it automatically detects
offline and recovered devices within the threshold defined in the design.

## 5.2 Requirement

The design document (section 3.3) specified an offline detection job that runs every 60 seconds, marks devices
`OFFLINE` if their `lastSeenAt` exceeds 90 seconds, creates a `LOG` entry for both offline and recovery transitions,
and fires a webhook on the offline transition. Devices without a `lastSeenAt` (never reported) must be skipped.

## 5.3 Implementation

The `DeviceMonitoringService` implements the offline detection job using the `@Cron()` decorator from
`@nestjs/schedule`:

```typescript
// apps/api/src/modules/device-monitoring/device-monitoring.service.ts
const OFFLINE_THRESHOLD_MS = 90_000;

@Cron(CronExpression.EVERY_MINUTE)
async checkOfflineDevices(): Promise<void> {
    const now = new Date();
    const threshold = new Date(now.getTime() - OFFLINE_THRESHOLD_MS);

    // Only check devices that have reported at least once (lastSeenAt is not null).
    const devices = await this.prisma.device.findMany({
        where: { lastSeenAt: { not: null } },
    });

    for (const device of devices) {
        const lastSeen = device.lastSeenAt as Date;
        const isOverdue = lastSeen < threshold;

        if (isOverdue && device.status !== 'OFFLINE') {
            // ONLINE/MAINTENANCE/ERROR → OFFLINE
            await this.prisma.$transaction([
                this.prisma.device.update({
                    where: { id: device.id },
                    data: { status: 'OFFLINE' },
                }),
                this.prisma.log.create({
                    data: {
                        deviceId: device.id,
                        level: 'WARNING',
                        eventType: 'DEVICE_OFFLINE',
                        message: `Device went offline. Last seen at ${lastSeen.toISOString()}.`,
                    },
                }),
            ]);
            await this.sendWebhookAlert(device.code, device.name, lastSeen);

        } else if (!isOverdue && device.status === 'OFFLINE') {
            // OFFLINE → ONLINE (recovery)
            await this.prisma.$transaction([
                this.prisma.device.update({
                    where: { id: device.id },
                    data: { status: 'ONLINE' },
                }),
                this.prisma.log.create({
                    data: {
                        deviceId: device.id,
                        level: 'INFO',
                        eventType: 'DEVICE_RECOVERED',
                        message: `Device recovered. Last seen at ${lastSeen.toISOString()}.`,
                    },
                }),
            ]);
        }
    }
}
```

The webhook is sent on the `OFFLINE` transition only — not on every subsequent job run while the device remains
offline — which prevents alert fatigue as specified in the design:

```typescript
private async sendWebhookAlert(code: string, name: string, offlineSince: Date): Promise<void> {
    const url = this.config.get<string>('ALERT_WEBHOOK_URL');
    if (!url) return;

    try {
        await fetch(url, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ deviceCode: code, deviceName: name, offlineSince }),
        });
    } catch (err) {
        // Webhook failure must never block the offline detection job.
        this.logger.warn(`Webhook delivery failed for device ${code}: ${(err as Error).message}`);
    }
}
```

The `ScheduleModule.forRoot()` is registered in `AppModule` to activate the cron scheduler:

```typescript
// apps/api/src/app.module.ts
imports: [
    ScheduleModule.forRoot(),
    // ...other modules
    DeviceMonitoringModule,
],
```

## 5.4 Verification

The following sequence demonstrates that the requirements are met:

| Time   | Event                                              | `devices.status` | Log entries created                     |
|--------|----------------------------------------------------|------------------|-----------------------------------------|
| T+0s   | Device sends last telemetry → `lastSeenAt` updated | `ONLINE`         | `HEARTBEAT` (INFO)                      |
| T+90s  | Threshold exceeded, cron fires at T+60s and T+120s | —                | —                                       |
| T+120s | Job detects `lastSeenAt` > 90s → transition        | `OFFLINE`        | `DEVICE_OFFLINE` (WARNING) + webhook    |
| T+150s | Device sends telemetry again → `lastSeenAt` updated| `ONLINE`*        | `HEARTBEAT` (INFO)                      |
| T+180s | Job detects device was OFFLINE, now reporting      | `ONLINE`         | `DEVICE_RECOVERED` (INFO)               |

*The telemetry transaction sets `status = ONLINE` immediately on receipt; the cron job confirms it on the next run.

The design requirement states that a device should be detected as offline within approximately 90 seconds (three
missed heartbeats at 30-second interval). At worst, the cron job fires at the end of its 60-second cycle, meaning
the maximum detection delay is 90s threshold + 60s job interval = 150 seconds. This is within the acceptable range
for a Smart City model environment as described in the advice document.

## 5.5 Partial conclusion

Subquestion 4 — *How was offline detection implemented, and does the backend automatically detect and mark devices
as offline within the 90-second threshold?*

The `DeviceMonitoringService` runs a `@Cron(EVERY_MINUTE)` job that checks all devices with a non-null `lastSeenAt`
against a 90-second threshold. On the offline transition it updates `DEVICE.status` to `OFFLINE`, creates a
`DEVICE_OFFLINE` log entry at WARNING level, and fires a webhook to the configured `ALERT_WEBHOOK_URL`. On recovery
it updates `DEVICE.status` to `ONLINE` and creates a `DEVICE_RECOVERED` log entry. The webhook fires only on the
transition, not on every job run, which prevents alert fatigue. All state changes and log writes are in one
transaction, which prevents partial updates. This satisfies all requirements from the design document.

---

# 6. Monitoring dashboard

## 6.1 Introduction

This chapter examines how monitoring was made visible to engineers in the web dashboard and demonstrates that the
dashboard meets the fleet-overview requirement from the analysis.

## 6.2 Requirement

The analysis (section 5.2) identified fleet-level dashboards as a key component of real-world IoT monitoring: a
single view that shows the status of all devices at once, allows drill-down into individual device history, and
provides visible status indicators (online, offline, fault). The analysis recommendations included building a status
overview that displays all devices with their online/offline status and last event.

## 6.3 Implementation

The monitoring dashboard is embedded into the `DevicesView` component in the web application. Engineers navigate to
it via Home → Devices → select a hardware type.

**Fleet status view:** When a hardware type is selected, the dashboard loads all devices of that type along with
their current state via the batch endpoint. Each device row shows:

- `STATUS` badge: `ONLINE` (green), `OFFLINE` (grey), `MAINTENANCE` (amber), or `ERROR` (red)
- `STATE` column: the last known functional state from `DEVICE_STATE` (e.g. `IdleClosed`, `GREEN`)
- `API KEY` badge: indicates whether the device has an API key configured
- Action buttons: `LOGS`, `EDIT`, `KEY`, `DELETE`

The `STATUS` badge is driven by `DEVICE.status`, which the offline detection job keeps current. This means the
dashboard reflects the monitoring result without requiring engineers to calculate it themselves.

**Per-device log view:** Clicking `LOGS` on any device opens a log panel (step 3 in the breadcrumb navigation)
that shows the full event history for that device. The panel includes:

- **Level filter buttons:** ALL / INFO / WARNING / ERROR — filters the displayed entries by `LOG.level`
- **Auto-refresh toggle:** polls `GET /logs?deviceId=X` every 5 seconds when enabled. According to Datastar (n.d.),
  a 5-second polling interval is a practical starting point for dashboards that need near-real-time data updates
  without the complexity of a persistent connection. This allows engineers to watch live events without refreshing
  manually.
- **Pagination:** loads 50 entries per page with a "LOAD MORE" button for historical queries
- **Log table columns:** timestamp, level badge, event type, and message

The `DEVICE_OFFLINE` and `DEVICE_RECOVERED` entries created by the monitoring job appear in this log alongside
regular telemetry events, making connectivity history directly visible without requiring a separate view.

**State refresh:** A `REFRESH` button and auto-refresh checkbox on the device list reload device states via the
batch endpoint. The refresh is separated from the initial page load so that state data is only fetched when
a hardware type is selected — this prevents the 429 throttler errors that occurred in an earlier version where
state requests fired before a type was chosen.

## 6.4 Verification

An engineer investigating `bridge-01` opens the logs panel and sees:

```
[10:02:00]  ⚠ WARNING   DEVICE_OFFLINE     Device went offline. Last seen at 2026-05-28T10:00:00Z.
[10:03:00]  ℹ INFO      HEARTBEAT          Heartbeat
[09:59:52]  ℹ INFO      HEARTBEAT          Heartbeat
[09:29:40]  ℹ INFO      BRIDGE_OPENED      Bridge opened successfully
```

The `DEVICE_OFFLINE` entry is created by the offline detection job and shows the exact time the device was last
seen. Filtering by `WARNING` reduces the view to connectivity events only, allowing engineers to see all offline
transitions across a device's history in one filtered list.

The status badge in the fleet view shows `OFFLINE` (grey) for `bridge-01` after the monitoring job has run, giving
engineers the fleet-level overview the analysis required.

## 6.5 Partial conclusion

Subquestion 5 — *How was monitoring made visible to engineers in the dashboard?*

The `DevicesView` component provides a fleet-level status view with colour-coded `STATUS` badges driven by
`DEVICE.status`, which the offline detection job keeps current. The per-device log panel shows all telemetry events
and monitoring transitions (offline, recovered) in a single filterable, paginated view with 5-second auto-refresh.
Together these components satisfy the fleet dashboard and log aggregation requirements from the analysis.

---

# 7. Conclusion

This realisation aimed to answer how reliable device monitoring was realised in the Smart Heaven backend and whether
the implementation satisfies the requirements from the analysis.

From subquestion 1, it can be concluded that the `POST /telemetry` endpoint satisfies the push-based monitoring
requirement. The Prisma transaction atomically updates the device shadow, creates a log entry, and sets `lastSeenAt`
on the device record, which is the foundation for all offline detection.

Subquestion 2 showed that the device shadow is implemented as a single `DEVICE_STATE` record per device, enforced
by a unique constraint. Two read endpoints — single-device and batch — allow the dashboard and other consumers to
query the current state of any device regardless of whether it is online.

Subquestion 3 demonstrated that the `LOG` table stores structured events with `level`, `eventType`, and `payload`,
with database indexes on all filter fields. Log entries are created by the telemetry transaction, the offline
detection job, and the recovery detection, providing a complete per-device event history.

Subquestion 4 showed that the `DeviceMonitoringService` runs every minute, marks devices offline after 90 seconds
without a telemetry POST, creates log entries for both offline and recovery transitions, and sends a webhook
notification on the offline transition. The webhook fires only once per transition to prevent alert fatigue.

Subquestion 5 demonstrated that the monitoring dashboard shows fleet-level status badges driven by the offline
detection result and a per-device log panel with level filtering and 5-second auto-refresh, giving engineers the
real-time visibility required by the analysis.

**Based on these findings, the main question can be answered as follows:**
Reliable device monitoring was realised in the Smart Heaven backend by implementing push-based telemetry reception
with atomic `lastSeenAt` updates, a device shadow via upserted `DEVICE_STATE` records, structured log storage with
level and event type, an automated cron-based offline detection job with webhook alerting, and a dashboard that
reflects the monitoring results in real time. Together these components satisfy all requirements established in the
analysis and design documents.

---

# 8. Recommendations

Based on the realisation, the following recommendations are made:

- Implement the heartbeat on the embedded ESP32 devices as described in the advice document (30-second interval,
  `eventType: HEARTBEAT`, including `uptimeMs`, `rssi`, `freeHeap`, `restartCount`), because without a heartbeat
  the offline detection only triggers after a real event has been missed — meaning silent devices are not detected
  unless they were actively sending events.

- Configure `ALERT_WEBHOOK_URL` in the Railway environment to a Discord webhook or similar, because the webhook
  code is implemented and will fire immediately without any code changes once the URL is set.

- Reduce the throttler limit on the telemetry endpoint from the global 10 requests per 60 seconds to a higher
  per-device limit, because the heartbeat will generate one request per device every 30 seconds — for a fleet of
  five devices this is 10 requests per minute, which already reaches the current global limit. The `@SkipThrottle()`
  decorator is already added as a comment in `TelemetryController` and can be uncommented.

- Add `RSSI` trend monitoring to the dashboard by querying the `payload` field of recent `HEARTBEAT` log entries
  per device, because a declining RSSI value is a leading indicator of connectivity problems before a device goes
  fully offline.

- Consider separating offline detection thresholds per hardware type, because a parking sensor that reports every
  few minutes has a different acceptable offline window than a railway barrier that reports on every state change.

---

# 9. References

- NestJS. (n.d.). Task scheduling. NestJS Documentation. Retrieved May 28, 2026,
  from https://docs.nestjs.com/techniques/task-scheduling

- Prisma. (n.d.). Transactions and batch queries. Prisma Documentation. Retrieved May 28, 2026,
  from https://www.prisma.io/docs/orm/prisma-client/queries/transactions

- Spotflow. (n.d.). A practical guide to monitoring & observability of IoT devices. Spotflow. Retrieved May 28, 2026,
  from https://spotflow.io/blog/spotflow-io-blog-a-practical-guide-to-monitoring-observability-of-iot-devices/

- UptimeRobot. (n.d.). IoT monitoring. UptimeRobot Knowledge Hub. Retrieved May 28, 2026,
  from https://uptimerobot.com/knowledge-hub/devops/iot-monitoring/

- Dhandala, N. (2026, February 2). How to implement task scheduling in NestJS. OneUptime. Retrieved May 28, 2026,
  from https://oneuptime.com/blog/post/2026-02-02-nestjs-task-scheduling/view

- Datastar. (n.d.). How to poll the backend at regular intervals. Datastar Documentation. Retrieved May 28, 2026,
  from https://data-star.dev/how_tos/poll_the_backend_at_regular_intervals