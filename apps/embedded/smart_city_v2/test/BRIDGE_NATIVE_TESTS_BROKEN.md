# Known issue: bridge native test suites do not compile

**Status:** broken on `main` (pre-existing, not introduced by the docs/realise work).
**Scope:** the 6 *bridge* suites only. The 4 *railway* suites build and pass.

```
pio test -e native
  ✅ test_railway_fsm / _motion / _sensors / _signaling   (PASS)
  ❌ test_fsm_transitions / test_fsm_strings / test_sensor_logic
     test_signaling_output / test_motion_stepper / test_address_math  (ERRORED)
```

## Two independent root causes

### 1. `delay()` missing from the native Arduino stub  *(fixed on this branch)*
`lib/BridgeSystem/PCA9685.cpp:22` calls `delay(5)`, but `test/stubs/Arduino.h`
only declared `delayMicroseconds()`. Commit `cbcf46b` adds an inline no-op
`delay()` to the stub. This unblocks compilation past the first error.

### 2. The bridge tests can't see `mock_mcp` / `mock_pca`  *(NOT fixed — needs a focused session)*
The bridge tests reference `mock_mcp::…` / `mock_pca::…` and the channel
macros `PCA_CH_BUZZER` / `PCA_CH_SERVO_LEFT` / `PCA_CH_SERVO_RIGHT`, but those
symbols never reach the translation unit:

- The tests include `BridgeController.h` / `BridgeSensors.h` / `BridgeSignaling.h`
  / `BridgeMotion.h`, each of which does `#include "MCP23017.h"` / `"PCA9685.h"`
  with **quoted** includes. A quoted include resolves **relative to the
  including file first**, so it picks up the *real* drivers in
  `lib/BridgeSystem/` (which use `#pragma once` and define **no** mock
  namespaces) — the stub copies in `test/stubs/` (added via `-I test/stubs`)
  are never consulted.
- `PCA_CH_*` live in `include/city_config.h`; the signaling/motion tests were
  relying on getting them transitively and don't include it explicitly.

### Why a naive fix is tricky
The obvious fix — give the real and stub chip headers a **shared macro include
guard** (`MCP23017_H` / `PCA9685_H`) instead of `#pragma once`, and include the
stubs *before* the real bridge header in each test — gets the mock namespaces in,
but then surfaces the `PCA_CH_*` macro errors, which need `#include "city_config.h"`
in `test_signaling_output` and `test_motion_stepper`. Each attempt during the
docs session left a partial state, so it must be done **build-green-before-commit**
in one focused pass. Verify with `pio test -e native` showing 0 ERRORED / 0
FAILED before committing.

### Suggested clean approach (to verify, not yet applied)
1. Real `MCP23017.h` / `PCA9685.h`: replace `#pragma once` with
   `#ifndef MCP23017_H … #endif` (resp. `PCA9685_H`).
2. Stub `test/stubs/MCP23017.h` / `PCA9685.h`: open with the **same** guard macro
   so including the stub first makes the real body a no-op.
3. Each bridge test: include `stubs/I2CManager.h`, `stubs/MCP23017.h`,
   `stubs/PCA9685.h` **before** the bridge header; add `#include "city_config.h"`
   to `test_signaling_output` and `test_motion_stepper`.
4. `rm -rf .pio/build/native && pio test -e native` → expect all 10 suites PASS.
