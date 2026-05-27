# Bridge Telemetry

Event catalogue and example payloads for the **bridge node** (`BridgeController`).
The shared payload envelope, HTTP contract and instructions for adding telemetry
to a new module live in [Telemetry overview](./index.md) — read that first.

`deviceCode`: **`bridge-01`**

---

## Event Codes

Every state transition fires exactly one event, chosen by `toEventCode(from, to)`
in `BridgeController.cpp`. The numeric `eventCode` is carried inside `data`.

| Code | `eventType` | Trigger condition |
|------|-------------|-------------------|
| `0x01` | `STATE_TRANSITION` | Any transition not covered by a more specific code below |
| `0x02` | `BOAT_DETECTED` | `IdleClosed` → `BoatDetected` — sonar confirmed boat approach |
| `0x03` | `BOAT_CLEARED` | `BoatDetected` → `IdleClosed` — boat gone before the 1 s confirm window |
| `0x04` | `FAULT_ENTERED` | Any → `Fault` — unrecoverable condition; see `data.faultReason` (`level` = `ERROR`) |
| `0x05` | `FAULT_RECOVERED` | `Fault` → `Homing` — operator pressed the encoder button (`level` = `WARNING`) |
| `0x06` | `HOMING_COMPLETE` | `Homing` → `IdleClosed` — bridge seated and tared |
| `0x07` | `BRIDGE_OPENED` | `Opening` → `Open` — full rotation complete, reed left closed |
| `0x08` | `BRIDGE_CLOSED` | `Closing` → `RaiseBarriers` — reed triggered, bridge reseated |
| `0x09` | `CLOSING_ABORTED` | `Closing` → `Opening` — IR obstacle mid-close, reversed to open |
| `0x0A` | `STARTUP_VALIDATED` | `Startup` → `Homing` — sensor state validated, homing begins |

### Fault Reasons

`data.faultReason` is populated when `eventCode == 0x04` (`FAULT_ENTERED`):

| Value | Trigger |
|-------|---------|
| `HomingTimeout` | Reed switch not triggered within 30 s during homing |
| `OpeningTimeout` | Full rotation not reached within 40 s during opening |
| `ClosingTimeout` | Reed switch not triggered within 40 s during closing |
| `InvalidStartupState` | Boat + obstacle both active simultaneously at startup |
| `SafetyCheckFailed` | Car on deck for more than 30 s during `WaitBridgeClear` |
| `MotorStall` | Full rotation completed but reed never left closed — motor stall |

---

## Bridge `data.sensors`

The bridge populates every field of the shared sensor snapshot:

| Field | Type | Meaning |
|-------|------|---------|
| `boatDetected` | bool | HC-SR04 east **or** west reads a target within 500 mm (2 confirmations) |
| `obstacleDetected` | bool | KY-032 IR detects an object under the bridge deck (2 confirmations) |
| `carDetected` | bool | HX711 load cell reads > 90 g above the tared baseline (3 confirmations) |
| `reedClosed` | bool | KY-025 reed switch triggered (magnet present = bridge fully seated) |
| `stepperPos` | int | Encoder step count since the last `resetEncoderPosition()` |

---

## State Name Reference

All possible `data.fromState` / `data.toState` (and top-level `state`) values:

| State name | Meaning |
|------------|---------|
| `Startup` | Initial validation of sensor state |
| `Homing` | Motor driving toward closed position until reed triggers |
| `IdleClosed` | Bridge seated and idle, waiting for a boat |
| `BoatDetected` | Debounce window (1 s) after sonar detects a boat |
| `WarningRoadTraffic` | Flashing yellow road lights for 3 s |
| `WaitBridgeClear` | Waiting for the load cell to confirm the deck is empty |
| `LowerBarriers` | Servo barriers lowering sequentially |
| `WaterPrepRedGreen` | Red + green water light signal for 2 s |
| `Opening` | Motor rotating bridge to full-open position |
| `Open` | Bridge fully open; waiting 30 s minimum |
| `ClosingCheckClearance` | Final 2 s safety window before closing |
| `Closing` | Motor rotating bridge back to closed position |
| `RaiseBarriers` | Servo barriers raising sequentially |
| `Fault` | Halted; operator must press encoder button to recover |

---

## Example Payloads

### Boat detected

```json
{
  "deviceCode": "bridge-01",
  "eventType": "BOAT_DETECTED",
  "state": "BoatDetected",
  "level": "INFO",
  "message": "BOAT_DETECTED: IdleClosed -> BoatDetected",
  "data": {
    "uptimeMs": 45231,
    "eventCode": 2,
    "fromState": "IdleClosed",
    "toState": "BoatDetected",
    "faultReason": null,
    "sensors": {
      "boatDetected": true,
      "obstacleDetected": false,
      "carDetected": false,
      "reedClosed": true,
      "stepperPos": 0
    }
  }
}
```

### Bridge fully opened

```json
{
  "deviceCode": "bridge-01",
  "eventType": "BRIDGE_OPENED",
  "state": "Open",
  "level": "INFO",
  "message": "BRIDGE_OPENED: Opening -> Open",
  "data": {
    "uptimeMs": 98450,
    "eventCode": 7,
    "fromState": "Opening",
    "toState": "Open",
    "faultReason": null,
    "sensors": {
      "boatDetected": true,
      "obstacleDetected": false,
      "carDetected": false,
      "reedClosed": false,
      "stepperPos": 6400
    }
  }
}
```

### Fault — homing timeout

```json
{
  "deviceCode": "bridge-01",
  "eventType": "FAULT_ENTERED",
  "state": "Fault",
  "level": "ERROR",
  "message": "Fault: HomingTimeout (Homing -> Fault)",
  "data": {
    "uptimeMs": 30421,
    "eventCode": 4,
    "fromState": "Homing",
    "toState": "Fault",
    "faultReason": "HomingTimeout",
    "sensors": {
      "boatDetected": false,
      "obstacleDetected": false,
      "carDetected": false,
      "reedClosed": false,
      "stepperPos": -4200
    }
  }
}
```
