# Railway Telemetry

Event catalogue and example payloads for the **railway level crossing**
(`RailwayController`, see [`lib/RailwaySystem`](../../apps/embedded/smart_city_v2/lib/RailwaySystem/README.md)).
The shared payload envelope, HTTP contract and instructions for adding telemetry
to a new module live in [Telemetry overview](./index.md) — read that first.

`deviceCode`: **`railway-01`**

---

## Event Codes

Every state transition fires exactly one event, chosen by `toEventCode(from, to)`
in `RailwayController.cpp`. The railway uses its own code block (`0x20–0x2F`)
plus the shared codes for startup and faults.

| Code | `eventType` | Trigger condition |
|------|-------------|-------------------|
| `0x01` | `STATE_TRANSITION` | Any transition not covered by a more specific code below |
| `0x0A` | `STARTUP_VALIDATED` | `Startup` → `Idle` — subsystems initialised, crossing open |
| `0x20` | `TRAIN_DETECTED` | `Idle` → `TrainApproaching` — a sonar confirmed an approaching train |
| `0x21` | `TRAIN_CLEARED` | `TrainApproaching` → `Idle` — train gone before the 1 s confirm window (false alarm) |
| `0x22` | `RAILWAY_CLOSED` | `Closing` → `Closed` — both barrier arms fully lowered |
| `0x23` | `RAILWAY_OPENED` | `Opening` → `Idle` — both barrier arms fully raised |
| `0x04` | `FAULT_ENTERED` | Any → `Fault` — barrier sweep watchdog tripped; see `data.faultReason` (`level` = `ERROR`) |
| `0x05` | `FAULT_RECOVERED` | `Fault` → `Opening` — track cleared + cooldown, auto re-open (`level` = `WARNING`) |

### Fault Reasons

`data.faultReason` is populated when `eventCode == 0x04` (`FAULT_ENTERED`):

| Value | Trigger |
|-------|---------|
| `ServoCloseTimeout` | Barriers did not reach the closed position within `SERVO_TIMEOUT_MS` (5 s) |
| `ServoOpenTimeout` | Barriers did not reach the open position within `SERVO_TIMEOUT_MS` (5 s) |

> **Fail-safe:** on any fault the barriers are driven **down** and the red lights
> flash until the track clears and the recovery cooldown elapses.

---

## Railway `data.sensors`

The railway reuses the shared (bridge-shaped) sensor snapshot. Only one field is
meaningful; the rest are always `false` / `0`:

| Field | Type | Meaning for the railway |
|-------|------|-------------------------|
| `boatDetected` | bool | **Train present** — sonar A **or** B reads a target within `RAIL_TRAIN_DETECT_MM` (150 mm), 2 confirmations. (Named `boatDetected` because the snapshot is shared with the bridge.) |
| `obstacleDetected` | bool | unused — always `false` |
| `carDetected` | bool | unused — always `false` |
| `reedClosed` | bool | unused — always `false` |
| `stepperPos` | int | unused — always `0` |

> A per-device sensor schema is noted as future work in the
> [overview](./index.md#future-work); for now the shared snapshot keeps the
> backend's flexible-JSON `data` field unchanged across device types.

---

## State Name Reference

All possible `state` / `data.fromState` / `data.toState` values:

| State name | Meaning |
|------------|---------|
| `Startup` | One-shot subsystem init |
| `Idle` | Crossing open, green lights on, barriers up |
| `TrainApproaching` | Train seen; 1 s debounce window |
| `Warning` | Flashing red lights (greens off) before barriers drop |
| `Closing` | Both servos sweeping down |
| `Closed` | Barriers down, reds solid; train passing |
| `Opening` | Both servos sweeping up |
| `Fault` | Fail-safe: barriers held down, reds flashing |

---

## Example Payloads

### Train detected

```json
{
  "deviceCode": "railway-01",
  "eventType": "TRAIN_DETECTED",
  "state": "TrainApproaching",
  "level": "INFO",
  "message": "TRAIN_DETECTED: Idle -> TrainApproaching",
  "data": {
    "uptimeMs": 51200,
    "eventCode": 32,
    "fromState": "Idle",
    "toState": "TrainApproaching",
    "faultReason": null,
    "sensors": {
      "boatDetected": true,
      "obstacleDetected": false,
      "carDetected": false,
      "reedClosed": false,
      "stepperPos": 0
    }
  }
}
```

### Barriers closed

```json
{
  "deviceCode": "railway-01",
  "eventType": "RAILWAY_CLOSED",
  "state": "Closed",
  "level": "INFO",
  "message": "RAILWAY_CLOSED: Closing -> Closed",
  "data": {
    "uptimeMs": 55300,
    "eventCode": 34,
    "fromState": "Closing",
    "toState": "Closed",
    "faultReason": null,
    "sensors": {
      "boatDetected": true,
      "obstacleDetected": false,
      "carDetected": false,
      "reedClosed": false,
      "stepperPos": 0
    }
  }
}
```

### Fault — servo close timeout

```json
{
  "deviceCode": "railway-01",
  "eventType": "FAULT_ENTERED",
  "state": "Fault",
  "level": "ERROR",
  "message": "Fault: ServoCloseTimeout (Closing -> Fault)",
  "data": {
    "uptimeMs": 60311,
    "eventCode": 4,
    "fromState": "Closing",
    "toState": "Fault",
    "faultReason": "ServoCloseTimeout",
    "sensors": {
      "boatDetected": true,
      "obstacleDetected": false,
      "carDetected": false,
      "reedClosed": false,
      "stepperPos": 0
    }
  }
}
```

> `eventCode` is shown in decimal (JSON number): `0x20` = 32, `0x22` = 34, `0x04` = 4.
