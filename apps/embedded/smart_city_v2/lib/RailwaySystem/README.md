# RailwaySystem

A smart-city **railway level crossing**: two barrier arms, two approach sonars
and four crossing lights that respond safely to an incoming train. It is a
reworking of the legacy `apps/embedded/legacy/ino-files/railway-barrier.ino`
sketch into the smart_city_v2 module pattern — see [BridgeSystem](../BridgeSystem/README.md),
the project's reference module, for the conventions this follows.

---

## Overview

`RailwayController` is a [`CityModule`](../BridgeSystem/CityModule.h) that owns
three subsystems and drives them through a non-blocking finite state machine in
its own FreeRTOS task. Unlike the Bridge Node (which routes I/O through an
MCP23017 / PCA9685 PCB), the railway crossing is wired **straight to the
ESP32-S3 GPIO header**.

Key differences from the legacy `.ino`:

| Legacy `.ino` | This module |
|:--------------|:------------|
| Single servo + buzzer + red/white LEDs | 2 servos, 4 LEDs (red+green per side), **no buzzer** |
| Blocking `delay()` in each phase | Fully non-blocking; 100 Hz `update()` loop |
| Blocking `pulseIn()` sonar read | Non-blocking echo-edge state machine |
| Monolithic `loop()` | Controller + Signaling / Motion / Sensors subsystems |

---

## File Structure

```
RailwaySystem/
├── RailwayController.h/.cpp   # Top-level orchestrator + 8-state FSM
├── RailwaySignaling.h/.cpp    # 4 crossing LEDs (red+green × 2 sides)
├── RailwayMotion.h/.cpp       # 2× SG90 barrier servos, non-blocking sweep
└── RailwaySensors.h/.cpp      # 2× HC-SR04 approach sonars, non-blocking
```

`RailwayController` only calls semantic methods on its subsystems — it never
touches GPIO directly.

---

## Pin Assignments

Defined in [`include/city_config.h`](../../include/city_config.h). Pins avoid the
I2C bus (8/9) and the ESP32-S3 strapping pins (0, 3, 45, 46).

| Subsystem | Signal | GPIO |
|:----------|:-------|:-----|
| Motion | Servo Left  | 4 |
| Motion | Servo Right | 5 |
| Sensors | Sonar A Trig / Echo | 6 / 7 |
| Sensors | Sonar B Trig / Echo | 15 / 16 |
| Signaling | Red Left   | 17 |
| Signaling | Green Left | 18 |
| Signaling | Red Right  | 10 |
| Signaling | Green Right | 11 |

Logical node address range: `0x40–0x4F` (`ADDR_RAIL_MIN`/`MAX`).

---

## State Machine

```
Startup → Idle                 (greens on, barriers up)
            │
      (train detected)
            ↓
     TrainApproaching           (1 s debounce; clears → Idle on false alarm)
            ↓
        Warning                 (3 s flashing red, greens off)
            ↓
        Closing                 (servos sweep 0°→90°, reds solid)
            ↓
        Closed                  (reds on; hold ≥ 2 s AND until track clears)
            ↓
        Opening                 (servos sweep 90°→0°)
            ↓
          Idle

Closing / Opening timeout → Fault   (barriers held DOWN, reds flash — fail-safe)
Fault → Opening                     (auto-recover once track clears + cooldown)
```

### Timing constants (`RailwayController`)

| Constant | Value | Meaning |
|:---------|:------|:--------|
| `TRAIN_CONFIRM_MS`    | 1 000 ms | Train must persist before closing |
| `WARNING_DURATION_MS` | 3 000 ms | Flashing-red warning before barriers drop |
| `SERVO_TIMEOUT_MS`    | 5 000 ms | Barrier sweep watchdog → Fault |
| `MIN_CLOSED_MS`       | 2 000 ms | Minimum barrier-down time |
| `FAULT_RECOVER_MS`    | 3 000 ms | Cooldown before auto re-open |
| `FLASH_INTERVAL_MS`   | 500 ms   | Warning-light cadence |

Train detection threshold: `RAIL_TRAIN_DETECT_MM` = 150 mm.

---

## Subsystem Details

### RailwaySignaling — 4 LEDs, mirrored sides

Both road sides always show the same aspect, so the API exposes one logical
state (`setIdle` = greens, `setStop` = reds, `setWarning(on)` = flashing reds)
and writes the matching pin pair. The controller owns the flash cadence and
calls `setWarning()` with the current phase each tick.

### RailwayMotion — non-blocking dual servo

Both arms sweep together one degree per `SERVO_STEP_MS` (≈0.9 s for a full
0–90° travel) instead of the legacy blocking per-degree `delay()`. Servos are
**detached** once seated so the arms don't draw holding current or jitter while
idle. `isMoving()` lets the controller wait for a sweep to finish.

### RailwaySensors — non-blocking dual sonar

Each HC-SR04 runs its own mini-FSM (`WaitTrigger → WaitEchoHigh → WaitEchoLow`),
emitting a 10 µs trigger then sampling the echo pin across ticks to measure the
pulse width. The two sonars fire half a period apart (`SONAR_PERIOD_MS / 2`) so
their echoes don't interfere. A train is confirmed after `DEBOUNCE_SAMPLES` (2)
consecutive near readings on an approach; any far/missing echo resets it. This
mirrors the BridgeSensors pattern — echo edges are sampled at the task tick rate.

---

## Telemetry

`RailwayController` accepts an optional `telemetry::TelemetryManager*` and reports
under `deviceCode` **`railway-01`** (`TELEMETRY_RAIL_DEVICE_ID`). On every state
transition it enqueues a payload that the shared `TelemetryManager` serialises
into the generic backend envelope and POSTs to `/api/v1/telemetry`.

The railway has its own event-code block (`0x20–0x2F`: `TRAIN_DETECTED`,
`TRAIN_CLEARED`, `RAILWAY_CLOSED`, `RAILWAY_OPENED`) plus the shared startup/fault
codes. Full event catalogue, payload examples and the sensor-field mapping are in
[docs/telemetry/railway-telemetry.md](../../../../../docs/telemetry/railway-telemetry.md);
the envelope contract and "how to add telemetry" guide are in
[docs/telemetry/index.md](../../../../../docs/telemetry/index.md).

---

## Tests

Native (host) Unity tests under [`test/`](../../test/), run with
`pio test -e native`:

| Suite | Covers |
|:------|:-------|
| `test_railway_signaling` | LED aspects for idle / warning / stop, mirrored sides |
| `test_railway_motion`    | Servo sweep, step cadence, detach-when-seated |
| `test_railway_sensors`   | Sonar debounce, distance math, per-approach independence |
| `test_railway_fsm`       | Full close/open cycle, false-alarm abort, servo-timeout fault + recovery |

Inputs are injected via `mock_gpio::in[]` (echo pins) and `custom_mock_millis` /
`custom_mock_micros`; outputs are inspected via `mock_gpio::out[]` and
`mock_servo::angle[]`. See [`test/stubs/`](../../test/stubs/).

---

## Known Issues / Future Work

- **No manual override / reset button** — the legacy `.ino` had a push button;
  the current hardware list (2 servos, 2 sonars, 4 LEDs) omits it, so Fault
  recovery is automatic (track-clear + cooldown) rather than operator-triggered.
- **Echo sampled at tick rate** — like BridgeSensors, sub-tick echo pulses are
  measured at the 100 Hz loop rate rather than via interrupts.
- **Barrier mounting orientation** — both servos use the same 0°/90° open/closed
  angles; if the arms are mirrored mechanically, flip one side's angles in
  `RailwayMotion`.
