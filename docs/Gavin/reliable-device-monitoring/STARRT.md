# Learning Question

How can Smart City (IoT) devices be monitored?

---

# S — Situation

Within the Smart Heaven project, multiple Smart City devices such as railway barriers, traffic lights, and parking
sensors continuously send telemetry data to the backend system.

Currently, the system can receive and store device data, but there is no effective way to monitor whether devices
are online, offline, or functioning correctly.

Because monitoring is an important part of Smart City systems, I want to learn how Smart City (IoT) devices can be
monitored using backend technologies such as NestJS, PostgreSQL, Docker, and embedded devices like ESP32
microcontrollers.

---

# T — Task

**Analyse:** I will research how Smart City (IoT) devices are being monitored in the real world.

**Advice:** I will recommend the best monitoring approach for the Smart Heaven embedded engineers.

**Design:** I will design a monitoring system for Smart City devices.

**Realise:** I will implement and test the monitoring system using NestJS and embedded devices.

---

# A — Action

## Research (Analyse)

I researched how IoT monitoring works in real-world Smart City systems. Key findings:

- **Push vs pull monitoring:** pull-based monitoring requires the backend to reach the device, which is not possible
  for ESP32 devices behind NAT. Push-based monitoring — where the device sends data outbound — is the only
  practical option for embedded WiFi devices (Alibaba Cloud, 2022).
- **Silent failures:** devices can stop sending data without generating an error. Without monitoring, this goes
  undetected (Spotflow, n.d.). This was the core problem in Smart Heaven: a device could fail and the backend would
  have no way of knowing.
- **Device shadow:** real-world IoT platforms maintain a server-side record of the last known state per device so
  the current state can always be queried, even when the device is offline (Splunk, n.d.).
- **Heartbeats:** a periodic signal the device sends to prove it is still alive, even when no event has occurred
  (iLert, 2020).
- **Offline detection threshold:** the one-third rule — set the heartbeat interval to one third of the target
  detection window. For a 90-second detection window, the heartbeat should fire every 30 seconds (Wallace, 2018).

## Advice (Embedded engineers)

Based on the analysis, I advised the embedded engineers to:

- Send a heartbeat every **30 seconds** using `eventType: HEARTBEAT` and `level: INFO`.
- Include `uptimeMs`, `rssi`, `freeHeap`, and `restartCount` in every heartbeat payload, because these fields are
  low-cost to read on the ESP32 and together cover the most common causes of device degradation.
- Use a `millis()`-based timer in the main loop to run the heartbeat alongside the event loop independently.
- Retry failed telemetry events once after 5 seconds, but not heartbeats (the next one arrives within 30 seconds
  regardless).

## Design (Backend)

I designed three backend components to close the monitoring gaps:

1. **`lastSeenAt` in the `DEVICE` entity** — updated on every telemetry POST. I chose to place it in `DEVICE` (not
   `DEVICE_STATE` or `LOG`) because it is operational metadata, not functional state or historical event data.
2. **Offline detection job** — a `@Cron()` job running every 60 seconds that marks devices `OFFLINE` when
   `lastSeenAt` exceeds 90 seconds, and marks them `ONLINE` again on recovery. Both transitions create a `LOG`
   entry.
3. **Webhook alerting** — an HTTP POST to `ALERT_WEBHOOK_URL` fired only on the `OFFLINE` transition to prevent
   alert fatigue.

## Implementation (Realise)

### Telemetry transaction

I updated `TelemetryRepository.createTelemetry()` to update `lastSeenAt` and set `status = ONLINE` inside the
same Prisma transaction as the device state upsert and log write. This guarantees all three writes happen together
or not at all:

```typescript
await this.prisma.$transaction(async (tx) => {
    await tx.deviceState.upsert({ ... });
    await tx.log.create({ ... });
    await tx.device.update({
        where: { id: device.id },
        data: { lastSeenAt: new Date(), status: 'ONLINE' },
    });
});
```

### Offline detection job

I created a new `DeviceMonitoringModule` with a `DeviceMonitoringService` that uses `@nestjs/schedule`:

```typescript
@Cron(CronExpression.EVERY_MINUTE)
async checkOfflineDevices(): Promise<void> {
    const threshold = new Date(Date.now() - 90_000);
    const devices = await this.prisma.device.findMany({ where: { lastSeenAt: { not: null } } });

    for (const device of devices) {
        const isOverdue = (device.lastSeenAt as Date) < threshold;
        if (isOverdue && device.status !== 'OFFLINE') {
            // mark OFFLINE, create WARNING log, fire webhook
        } else if (!isOverdue && device.status === 'OFFLINE') {
            // mark ONLINE, create INFO log
        }
    }
}
```

### Dead end — schema default

After implementing the cron job, I noticed that newly registered devices had `status = ONLINE` even though they
had never sent any telemetry. This gave a false green signal in the dashboard. I changed the Prisma schema default
from `@default(ONLINE)` to `@default(OFFLINE)` and added a backfill migration to correct existing records:

```sql
ALTER TABLE "devices" ALTER COLUMN "status" SET DEFAULT 'OFFLINE';
UPDATE "devices" SET "status" = 'OFFLINE' WHERE "lastSeenAt" IS NULL;
```

### Dead end — ResponseInterceptor bug

The device state endpoint was returning `null` for all devices even after telemetry was sent. The root cause was
a duck-typing check in the response interceptor: the interceptor detected any object with a `data` key as an
already-wrapped response and returned it unwrapped. The `DeviceState` Prisma entity has a `data Json?` column,
which triggered this incorrectly.

Fix: replaced the single-key check with a full key-set check — only treat an object as a wrapper if it contains
exclusively `data`, `message`, and/or `pagination` keys:

```typescript
const WRAPPER_KEYS = new Set(['data', 'message', 'pagination']);
const isWrapper = typeof response === 'object' &&
    Object.keys(response).every(k => WRAPPER_KEYS.has(k));
```

### Dead end — throttler errors (429)

The dashboard loaded device states by sending one `GET /device-state/:id` request per device on page load. For
five devices this was five parallel requests, which exhausted the global throttler limit of 10 requests per
60 seconds.

Fix: added a batch endpoint `GET /device-state?deviceIds=1,2,3` that returns all states in one request. Also
moved state loading to a lazy `watch(selectedType)` trigger so requests only fire after a hardware type is
selected, not on every page load.

### Webhook testing

I tested the webhook locally using webhook.site. To trigger a transition without waiting 90 seconds, I manually
set a device's `lastSeenAt` to two minutes in the past via Prisma Studio and waited for the next cron run. The
WARN log appeared in the terminal and the POST was visible on webhook.site.

---

# R — Result

The following monitoring capabilities were added to the Smart Heaven backend:

| Requirement                          | Status     | Evidence                                             |
|--------------------------------------|------------|------------------------------------------------------|
| `lastSeenAt` updated on telemetry    | ✅ Done    | Prisma transaction in `TelemetryRepository`          |
| Device shadow queryable at all times | ✅ Done    | `GET /device-state/:id` and batch endpoint           |
| Structured log storage with levels   | ✅ Done    | `LOG` table with `level`, `eventType`, `payload`     |
| Offline detection within 90 seconds  | ✅ Done    | `@Cron(EVERY_MINUTE)` job, 90s threshold             |
| Log entry on OFFLINE/RECOVERED       | ✅ Done    | WARNING and INFO entries created by monitoring job   |
| Webhook on OFFLINE transition        | ✅ Done    | `sendWebhookAlert()` fires once per transition       |
| New devices start as OFFLINE         | ✅ Done    | Schema default changed, backfill migration applied   |
| Dashboard shows live status          | ✅ Done    | Status badge driven by `DEVICE.status`               |
| REFRESH button updates status badge  | ✅ Done    | `refreshStates()` now also re-fetches device list    |

The offline detection sequence works end-to-end:

1. Device sends heartbeat → `lastSeenAt` updated, `status = ONLINE`
2. Device stops → after 90 seconds the cron job marks it `OFFLINE` + creates `DEVICE_OFFLINE` log + fires webhook
3. Device resumes → telemetry POST sets `status = ONLINE`; next cron run creates `DEVICE_RECOVERED` log

---

# R — Reflection

The learning question was: *How can Smart City (IoT) devices be monitored?*

The most important insight I gained is that monitoring is not just about collecting data — it is about **acting on
the absence of data**. A device that is working normally sends data. A device that has failed silently sends
nothing. This means the monitoring system must be designed around detecting the gap, not just recording events.

This was not obvious before starting the research. My initial assumption was that monitoring would be mainly about
reading sensor values and logging events. The analysis showed that the harder problem is knowing when a device
should have reported but did not.

The dead ends were also valuable learning moments:

- The **schema default bug** showed that a design decision as small as `@default(ONLINE)` can have a visible
  incorrect consequence in the UI (devices showing green when they have never connected).
- The **ResponseInterceptor bug** showed that duck-typing in shared infrastructure is fragile. A field named `data`
  on a Prisma entity collided with a field named `data` on an intentional wrapper object. The fix — checking the
  full key set instead of a single key — is a lesson I will apply to any future duck-typing checks.
- The **throttler errors** showed that N parallel requests per page load is an architectural problem, not just a
  performance one. The batch endpoint was the correct solution, not raising the throttler limit.

Connecting to theory: the analysis referenced Spotflow's distinction between monitoring (what is happening?) and
observability (why is it happening?). After implementing the system, this distinction became more concrete. The
`DEVICE.status` field and the `lastSeenAt` timestamp answer "what is happening now." The `LOG` table with event
types, levels, and payload snapshots answers "why did it reach this state." Together they provide both monitoring
and a basic level of observability.

---

# T — Transfer

**To other IoT projects:**
The cron-based offline detection pattern — update a timestamp on every event, run a job that checks the age of
the timestamp — is generic and can be applied to any system where connected devices must be monitored. The
90-second threshold and 60-second job interval can be tuned per project.

**To the embedded team:**
The firmware structure described in the advice document (event loop + millis()-based heartbeat timer) applies
to any ESP32 project that needs both reactive and periodic behaviour.

**To future backend design:**
The lesson about schema defaults (new records should start in a state that reflects reality, not optimism) applies
to any status field in any domain model. A user account that has not been verified should not default to `VERIFIED`.
A job that has not been run should not default to `COMPLETED`.

**Next steps:**
- Implement the heartbeat in the ESP32 firmware following the advice document so the backend receives regular
  liveness signals even when no events occur.
- Configure `ALERT_WEBHOOK_URL` in Railway pointing to a persistent notification channel (e.g. Discord) for
  production use beyond the demo.
- Add RSSI trend analysis to the dashboard by querying the `payload` of recent `HEARTBEAT` log entries, enabling
  early detection of degrading WiFi connectivity before a device goes fully offline.