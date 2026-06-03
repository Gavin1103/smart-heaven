# Bridge Node — Hardware Test-Day Runbook

**Author:** Rocco Reus
**Date:** May 30, 2026
**Purpose:** Step-by-step bring-up checklist for a full-bridge testing session, using the `hwtest` PlatformIO build. Follow top-to-bottom; each subsystem builds on the previous one being known-good.

---

## 0. What you need

- ESP32-S3 DevKitM-1 + USB-C cable to a laptop with PlatformIO
- Assembled Bridge Node PCB
- DC supply for the PCB (7–24V into J12 screw terminal — the on-board buck makes 5V)
- The bridge with its peripherals: stepper, 2 servos, LEDs, buzzer, reed, IR, encoder, sonars, load cell
- Multimeter (confirm rails before powering peripherals)

---

## 1. Pre-flight wiring (do this with everything powered OFF)

### 1.1 ESP32 ↔ PCB — the 4 bus wires (J2)

| ESP32-S3 | → | J2 pin | Note |
|----------|---|--------|------|
| GPIO 8 | → | SDA_3V3 | I2C data |
| GPIO 9 | → | SCL_3V3 | I2C clock |
| GND | → | GND | **common ground — mandatory** |
| 3V3 | → | +3.3V | **level-shifter low-side reference — MANDATORY** |

> ⚠️ **The #1 gotcha.** The PCB does **not** generate its own 3.3V (the buck only makes 5V). The BSS138 level-shifter's 3.3V-side pull-ups (R1/R2) reference J2's `+3.3V` pin. If you skip the `3V3 → +3.3V` wire, both chips report **FAIL with `err=5` (bus timeout)** even though everything looks correctly wired. This cost a full debug session on 2026-05-30.

> 🚫 **Leave J2 `+5V` disconnected.** The PCB self-powers 5V from the buck (J12). Tying ESP32 USB-5V to J2 +5V back-feeds the buck output.

### 1.2 Power & ground

- DC supply into **J12** (observe polarity — there's a reverse-protection diode, but don't rely on it).
- Confirm the ESP32 is powered separately from USB (dual-source design).
- Common ground between ESP32 and PCB is already covered by the J2 GND wire above.

### 1.3 Meter the rails BEFORE connecting peripherals

With J12 powered and J2 connected:

| Test point | Expected | If wrong |
|-----------|----------|----------|
| Buck 5V output (C1 / J-header +5V pins) | ~5.0V | Check buck (U4), R5/R6 divider, input voltage |
| J2 +3.3V (fed from ESP32) | ~3.3V | ESP32 3V3 wire not seated |
| GND continuity ESP32 ↔ PCB | 0 Ω | Common-ground wire |

Only proceed once both rails read correct.

---

## 2. Flash & boot check

```bash
cd apps/embedded/smart_city_v2
pio run -e hwtest -t upload      # add --upload-port /dev/ttyACM0 if it auto-picks ttyS0
pio device monitor -e hwtest
```

> If upload can't connect: hold **BOOT**, tap **RESET**, release BOOT, retry.
> Native USB CDC re-enumerates on reset — if `/dev/ttyACM0` vanishes, re-plug USB.

**Expected boot banner — this is the gate for everything else:**

```
[I2CManager] Ready on SDA=8 SCL=9 @ 100000 Hz
[HW VALIDATION] I2C bus init:
  I2CManager      : OK
  MCP23017 (0x20) : OK
  PCA9685  (0x40) : OK
[HW VALIDATION] Subsystems:
  BridgeMotion    : OK
  BridgeSensors   : OK
  BridgeSignaling : OK
```

If either chip says **FAIL / err=5** → go back to §1.1 (almost always the 3.3V reference or common ground). `err=5` is a *bus timeout*, never an address problem (a wrong address would be `err=2` NACK; addresses are hardwired to GND → MCP `0x20`, PCA `0x40`).

---

## 3. Per-subsystem tests (safest first)

Send the single-key command over the serial monitor. Only one test runs at a time.

| Order | Key | Test | Wire to | Pass = |
|:-----:|:---:|------|---------|--------|
| 1 | `l` | Lights + buzzer | LEDs on **J6** (Q0–Q7 + GND), buzzer on **J5** | Each LED Q0→Q7 lights in turn, then buzzer beeps. Validates MCP → 74HC595 (U3) → LEDs. |
| 2 | `i` | Inputs (5 s) | reed **J8**, IR **J9**, load cell **J1**, sonars **J10/J11** | reed flips CLOSED on magnet; IR BLOCKED on obstacle; weight DETECTED on load; sonar mm changes / NEAR under 500mm. |
| 3 | `s` | Stepper (500 fwd/back) | ULN2003 on **IN1**, 28BYJ-48, encoder **J7** | Shaft turns out then back. With encoder wired, `enc=` counts (see note). |
| 4 | `b` | Barriers | servos **J3** (left), **J4** (right) | Left opens→closes→detaches, then right. One servo at a time. |
| 5 | `v` | Servo sweep | servos J3/J4 | Each servo sweeps 0→180° smoothly. |

---

## 4. Known false-positives & watch-fors

- **Stepper `PASS` with no encoder:** if J7 isn't wired, `enc` stays 0 and the test prints `PASS` trivially (net offset 0≈0) plus a `WARN: encoder still 0`. **Real verification is visual** — did the shaft physically move? Wire J7 to make it a true closed-loop check.
- **Servo 5V-rail limit:** two stalled SG90s ≈ 1200mA, but the rail budget is tight. The `b`/`v` tests deliberately drive **one servo at a time** — keep it that way. Don't manually command both servos together.
- **Stepper vs servo mutual exclusion:** firmware (`BridgeMotion`) enforces this in production; during hwtest just don't run motion subsystems simultaneously.
- **Transient I2C glitch:** the bus runs at **100 kHz** and `I2CManager::readBytes` **retries 3×** on a transient timeout, so dropped samples self-heal silently. An occasional core `[E][Wire.cpp:499] ... Error 263` (ESP_ERR_TIMEOUT) line is just the first attempt being logged before a retry recovers it — harmless. A `[I2CManager] readBytes: failed after 3 tries` line is the real red flag = sustained bus noise, marginal pull-ups, or a flaky J2 connection.
- **Sonar jitter:** distance is sampled at the I2C poll rate, so readings wobble (tens of mm). Fine for boat-present (<500mm) detection; not precise ranging.

---

## 5. Troubleshooting quick table

| Symptom | Most likely cause | Check |
|---------|-------------------|-------|
| Both chips FAIL, `err=5` | Missing 3.3V reference or common ground | §1.1 — the `3V3 → +3.3V` and `GND → GND` wires |
| One chip FAIL | SDA/SCL marginal, or that chip's solder joint | Reflow/inspect chip; reseat J2 |
| Upload picks `/dev/ttyS0` | Auto-detect missed the board | `--upload-port /dev/ttyACM0`; re-plug USB |
| Stepper buzzes, won't turn | Coil order wrong on ULN2003 | Swap the middle two coil wires (classic 28BYJ-48 quirk) |
| Stepper dead, no ULN LEDs | Not powered / not seated | ULN2003 on IN1, stepper JST fully in, 5V rail |
| Servo jitters/won't hold | 5V sag under load | Meter 5V during move; one servo at a time |
| Sonar reads 0mm forever | No echo captured | Trig/Echo swapped at J10/J11, or aim at a wall 10–50cm away |
| LEDs dark on `l` | J6 wiring or 74HC595 | Meter Q-pins on J6; check SR_DATA/CLK/LATCH path |

---

## 6. End-of-day

- Note which subsystems passed/failed in `bridge_realise.md`.
- If you changed firmware, commit it so the validated build is recorded.
- Power down: peripherals/J12 first, then USB.
