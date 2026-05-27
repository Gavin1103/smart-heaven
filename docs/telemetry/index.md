# Telemetry

How embedded Smart City devices report events to the backend, and how to add
telemetry to a new module.

- [Bridge telemetry](./bridge-telemetry.md) — events, states and sensors for the bridge node
- [Railway telemetry](./railway-telemetry.md) — events, states and sensors for the railway crossing

This page is the **single source of truth for the payload envelope and HTTP
contract**; per-device pages only list that device's event codes, states and
sensor fields. The backend-side rationale (how the payload maps to the
`DEVICE_STATE` and `LOG` entities) is described by the backend team in
[Raspberry Pi Deployment — Advice](../Gavin/raspberry-PI-deployment/Advise.md).

---

## How it works

Embedded devices generate state changes during normal operation and **push** a
single request to the backend whenever something happens. The backend turns that
one request into a current-state update and a historical log entry:

```txt
Embedded device
    ↓  POST /api/v1/telemetry
TelemetryController → TelemetryService
    ↓
Upsert DEVICE_STATE   +   Create LOG     (one transaction)
```

The device only ever sends one request per event. It does **not** retry on
failure (best-effort delivery) — a missing record is a connectivity gap, not a
dropped duplicate.

---

## HTTP contract

| Property | Value |
|----------|-------|
| Method | `POST` |
| Path | `/api/v1/telemetry` |
| Content-Type | `application/json` |
| Auth | None on the local network; `x-api-key: <device-key>` once exposed externally |
| Success | any `2xx` — body ignored by the device |
| Failure | device logs the HTTP error locally and discards the payload (**no retry**) |
| Timeout | `TELEMETRY_HTTP_TIMEOUT_MS` (5 000 ms) |

Endpoint and identity are configured at build time in
[`include/telemetry_config.h`](../../apps/embedded/smart_city_v2/include/telemetry_config.h):

```cpp
#define TELEMETRY_ENDPOINT       "https://smart-heaven-production.up.railway.app/api/v1/telemetry"
#define TELEMETRY_DEVICE_ID      "bridge-01"    // default deviceCode
#define TELEMETRY_RAIL_DEVICE_ID "railway-01"
```

---

## Payload envelope

Every POST body uses the same generic envelope. Top-level fields are identical
for every device type; device-specific detail goes inside `data`.

```jsonc
{
  "deviceCode": "bridge-01",          // string — identifies the device to the backend
  "eventType":  "BOAT_DETECTED",      // string — event name (see per-device pages)
  "state":      "BoatDetected",       // string — current functional state (= data.toState)
  "level":      "INFO",               // INFO | WARNING | ERROR
  "message":    "BOAT_DETECTED: IdleClosed -> BoatDetected",  // human-readable
  "data": {
    "uptimeMs":    45231,             // uint32 — millis() at the transition (wraps ~49 days)
    "eventCode":   2,                 // uint8  — numeric event code (stable for filtering)
    "fromState":   "IdleClosed",      // string — state before the transition
    "toState":     "BoatDetected",    // string — state after the transition
    "faultReason": null,              // string | null — set only on FAULT_ENTERED
    "sensors": { /* device-specific snapshot */ }
  }
}
```

| Field | Maps to (backend) | Notes |
|-------|-------------------|-------|
| `deviceCode` | `DEVICE` lookup | Backend resolves the device; unknown code → `404` |
| `state` | `DEVICE_STATE.state` | Current functional state |
| `message` | `DEVICE_STATE.statusMessage`, `LOG.message` | Human-readable |
| `data` | `DEVICE_STATE.data`, `LOG.payload` | Flexible JSON; not parsed field-by-field |
| `eventType` | `LOG.eventType` | Use this (or `data.eventCode`) for filtering |
| `level` | `LOG.level` | `ERROR` for faults, `WARNING` for recovery, else `INFO` |

### `level` derivation

Set automatically by `TelemetryManager::eventLevel()`:

| Event | Level |
|-------|-------|
| `FAULT_ENTERED` | `ERROR` |
| `FAULT_RECOVERED` | `WARNING` |
| everything else | `INFO` |

---

## Firmware architecture

```
TelemetryManager (lib/TelemetryManager)
├── EventCode            enum — shared registry of numeric event codes
├── TelemetryPayload     struct queued by value (deviceCode optional; falls back
│                        to the manager's construction-time id)
├── enqueue()            non-blocking; safe from any FreeRTOS task; drops if full
└── telemetryTask        background task: dequeue → serialize JSON → HTTP POST
```

A controller owns no networking. It just builds a `TelemetryPayload` in its
`transitionTo()` and calls `enqueue()`. One shared `TelemetryManager` can serve
several logical devices on the same MCU; each payload carries its own
`deviceCode`.

### Event code registry

`EventCode` (in `TelemetryManager.h`) is shared across all device types. Keep
blocks separate so codes never collide:

| Range | Owner |
|-------|-------|
| `0x01`, `0x04`, `0x05`, `0x0A` | Shared (StateTransition, FaultEntered, FaultRecovered, StartupValidated) |
| `0x02`–`0x09` | Bridge |
| `0x20`–`0x2F` | Railway |
| `0x30`–`0x3F` | *(free — suggested: traffic lights)* |
| `0x40`–`0x4F` | *(free — suggested: parking)* |

---

## Adding telemetry to a new module

1. **Take an optional manager.** Give your controller a
   `telemetry::TelemetryManager* telemetry = nullptr` constructor parameter and
   a `const char* deviceCode` (e.g. `"traffic-01"`).
2. **Reserve event codes.** Add your module's codes to the `EventCode` enum
   using a free block from the registry above, in **both**
   `lib/TelemetryManager/TelemetryManager.h` and
   `test/stubs/TelemetryManager.h`. Add their `eventType` strings to
   `eventCodeToString()` in `TelemetryManager.cpp`.
3. **Map transitions.** Write a `toEventCode(from, to)` that returns the right
   code for each transition (fall back to `StateTransition`).
4. **Emit in `transitionTo()`.** Build the payload and enqueue it *before*
   updating the current state, so `fromState` is still correct:

   ```cpp
   if (_telemetry) {
       telemetry::TelemetryPayload p{};
       p.deviceCode  = _deviceCode;
       p.eventCode   = toEventCode(_currentState, newState);
       p.fromState   = stateToString(_currentState);
       p.toState     = stateToString(newState);
       p.faultReason = (newState == State::Fault) ? faultReasonToString(_fault) : nullptr;
       p.sensors     = { /* your snapshot */ };
       p.uptimeMs    = millis();
       _telemetry->enqueue(p);
   }
   ```

5. **Wire it in `main.cpp`.** Pass the shared `gTelemetry` and your `deviceCode`
   to the controller, and run its `update()` loop in a task.
6. **Document it.** Add a `docs/telemetry/<module>-telemetry.md` page listing
   your event codes, states and `data.sensors` fields, and link it at the top of
   this page.

The `level`, `message`, `state` and the JSON envelope are produced by
`TelemetryManager` automatically — you don't build JSON in the controller.

---

## Reliability & security

- **No retry.** Failed POSTs are logged locally and dropped. Backends must not
  deduplicate on `uptimeMs`.
- **Queue depth 16.** During a WiFi outage longer than the queue depth, the
  oldest events are silently discarded.
- **Ordering** is preserved within a single connection, not across reconnects.
- **Auth.** Add a per-device `x-api-key` header before exposing the API outside
  the local network (backend stores only the hashed key).

---

## Future work

- **Per-device sensor schema.** `TelemetryPayload::sensors` is currently the
  bridge-shaped `SensorSnapshot`, so the railway maps "train present" onto
  `boatDetected` and leaves the rest unused. A tagged/union snapshot (or a
  controller-supplied raw `data` object) would let each device send only its own
  relevant sensor fields.
- **Per-device API keys** once the endpoint is reachable off the local network.
