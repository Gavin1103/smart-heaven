#include "BridgeSensors.h"

namespace bridge {

// ---------------------------------------------------------------------------
// Public
// ---------------------------------------------------------------------------

bool BridgeSensors::begin() {
    // HC-SR04 pin setup — assign runtime pin values to each state machine.
    _sonarEast.pinTrig = PIN_SONAR_E_TRIG;
    _sonarEast.pinEcho = PIN_SONAR_E_ECHO;
    _sonarWest.pinTrig = PIN_SONAR_W_TRIG;
    _sonarWest.pinEcho = PIN_SONAR_W_ECHO;

    pinMode(PIN_SONAR_E_TRIG, OUTPUT);
    pinMode(PIN_SONAR_E_ECHO, INPUT);
    pinMode(PIN_SONAR_W_TRIG, OUTPUT);
    pinMode(PIN_SONAR_W_ECHO, INPUT);
    digitalWrite(PIN_SONAR_E_TRIG, LOW);
    digitalWrite(PIN_SONAR_W_TRIG, LOW);

    // KY-032 IR obstacle — active-low (obstacle present = LOW).
    // Internal pull-up keeps the line HIGH when the beam is clear.
    pinMode(PIN_IR, INPUT_PULLUP);

    // KY-025 Reed switch — active-low (magnet present = LOW).
    pinMode(PIN_REED, INPUT_PULLUP);

    // HX711 — SCLK must be LOW on startup to keep the chip in normal mode.
    // Mirrors sclk.set_low() in Hx711::new() in sensors.rs.
    pinMode(PIN_HX711_DATA, INPUT);
    pinMode(PIN_HX711_CLK, OUTPUT);
    digitalWrite(PIN_HX711_CLK, LOW);

    // KY-040 Encoder — CLK, DT, and button all use internal pull-ups.
    // Mirrors AnyIOPin::Input with the pull-up implied by the module's on-board resistors.
    pinMode(PIN_ENC_A, INPUT_PULLUP);
    pinMode(PIN_ENC_B, INPUT_PULLUP);
    pinMode(PIN_ENC_BTN, INPUT_PULLUP);

    // Seed encoder's last-CLK state to avoid a phantom tick on first update.
    // Mirrors "let last_clk = clk.is_high()" in Encoder::new() in encoder.rs.
    _encoder.lastClk = (digitalRead(PIN_ENC_A) == HIGH);

    // Start taring immediately — tareLoadCell() resets and restarts the sequence.
    tareLoadCell();

    return true;
}

void BridgeSensors::update() {
    _updateSonar(_sonarEast);
    _updateSonar(_sonarWest);
    _updateIrReed();
    _updateHx711();
    _updateEncoder();
}

void BridgeSensors::tareLoadCell() {
    // Reset the HX711 state machine back to Taring so that a fresh
    // 30-sample baseline is collected. Mirrors the tare loop in load_cell.rs.
    _hx711.phase       = Hx711Phase::Taring;
    _hx711.tareSamples = 0;
    _hx711.tareAccum   = 0.0f;
    _hx711.baseline    = 0.0f;
    _hx711.carCounter  = 0;
    _hx711.lastPollMs  = millis();
}

// ---------------------------------------------------------------------------
// Private — HC-SR04 non-blocking FSM
// ---------------------------------------------------------------------------

/// Advances one sonar through its measurement state machine.
///
/// Phase flow (mirrors the 0..3 attempt loop in measure_distance_mm() in sensors.rs):
///
///   Idle ──(interval elapsed)──► [fire trigger] ──► WaitEchoStart
///   WaitEchoStart ──(echo HIGH)──► WaitEchoEnd
///                 ──(timeout)───► Cooldown (retry) or Idle (all attempts used)
///   WaitEchoEnd ──(echo LOW, valid pulse)──► Idle (update distance + debounce)
///               ──(echo LOW, bad pulse)────► Cooldown (retry) or Idle
///               ──(timeout)────────────────► Cooldown (retry) or Idle
///   Cooldown ──(SONAR_RETRY_MS elapsed)──► [re-fire trigger] ──► WaitEchoStart
void BridgeSensors::_updateSonar(SonarSM& sm) {
    unsigned long now = millis();

    switch (sm.phase) {
        // -----------------------------------------------------------------------
        case SonarPhase::Idle:
            if (now - sm.lastCycleMs >= SONAR_INTERVAL_MS) {
                sm.attempt = 0;
                _fireSonarTrigger(sm);
            }
            break;

        // -----------------------------------------------------------------------
        case SonarPhase::WaitEchoStart:
            if (digitalRead(sm.pinEcho) == HIGH) {
                // Record the rising edge in microseconds for accurate pulse measurement.
                sm.echoStartUs  = micros();
                sm.phaseStartMs = now; // reset timeout for the echo-end phase
                sm.phase        = SonarPhase::WaitEchoEnd;
            } else if (now - sm.phaseStartMs >= SONAR_ECHO_TIMEOUT_MS) {
                // Echo never went HIGH — sensor may be out of range or disconnected.
                sm.attempt++;
                if (sm.attempt < SONAR_MAX_ATTEMPTS) {
                    sm.phaseStartMs = now;
                    sm.phase        = SonarPhase::Cooldown;
                } else {
                    // All attempts exhausted; no distance update this cycle.
                    sm.lastCycleMs = now;
                    sm.phase       = SonarPhase::Idle;
                }
            }
            break;

        // -----------------------------------------------------------------------
        case SonarPhase::WaitEchoEnd:
            if (digitalRead(sm.pinEcho) == LOW) {
                uint32_t pulseUs = static_cast<uint32_t>(micros() - sm.echoStartUs);

                // Sanity check: 100 µs..35 000 µs ≈ 17 mm..6 m.
                // Mirrors the pulse_us > 100 && pulse_us < 35000 guard in sensors.rs.
                if (pulseUs >= SONAR_MIN_PULSE_US && pulseUs <= SONAR_MAX_PULSE_US) {
                    // Distance = (Time × Speed of sound) / 2  (round trip).
                    // Speed of sound ≈ 343 m/s = 0.343 mm/µs → (µs × 343) / 2000 = mm.
                    uint32_t distMm = (pulseUs * 343UL) / 2000UL;
                    sm.lastDistMm   = distMm;

                    // Debounce: only confirm boat detection after DEBOUNCE_SAMPLES
                    // consecutive below-threshold readings.
                    if (distMm < BOAT_DETECT_MM) {
                        if (sm.confirmCount < DEBOUNCE_SAMPLES) {
                            sm.confirmCount++;
                        }
                    } else {
                        sm.confirmCount = 0;
                    }

                    sm.lastCycleMs = now;
                    sm.phase       = SonarPhase::Idle;
                } else {
                    // Pulse width outside valid range — retry.
                    sm.attempt++;
                    if (sm.attempt < SONAR_MAX_ATTEMPTS) {
                        sm.phaseStartMs = now;
                        sm.phase        = SonarPhase::Cooldown;
                    } else {
                        sm.lastCycleMs = now;
                        sm.phase       = SonarPhase::Idle;
                    }
                }
            } else if (now - sm.phaseStartMs >= SONAR_ECHO_TIMEOUT_MS) {
                // Echo pin stuck HIGH — sensor likely has no reflecting surface.
                sm.attempt++;
                if (sm.attempt < SONAR_MAX_ATTEMPTS) {
                    sm.phaseStartMs = now;
                    sm.phase        = SonarPhase::Cooldown;
                } else {
                    sm.lastCycleMs = now;
                    sm.phase       = SonarPhase::Idle;
                }
            }
            break;

        // -----------------------------------------------------------------------
        case SonarPhase::Cooldown:
            // Brief settle before re-firing the trigger.
            // Mirrors Timer::after_millis(10).await in sensors.rs.
            if (now - sm.phaseStartMs >= SONAR_RETRY_MS) {
                _fireSonarTrigger(sm);
            }
            break;
    }
}

/// Fires the HC-SR04 trigger pulse and transitions to WaitEchoStart.
///
/// The 10 µs settle and 12 µs trigger pulse use delayMicroseconds() — identical
/// to the Timer::after_micros(10) and Timer::after_micros(12) calls in sensors.rs.
/// These are blocking, but only for 22 µs total, which is negligible.
void BridgeSensors::_fireSonarTrigger(SonarSM& sm) {
    // Ensure trig is LOW before the pulse.
    digitalWrite(sm.pinTrig, LOW);
    delayMicroseconds(10);

    // 12 µs trigger pulse (datasheet minimum is 10 µs).
    digitalWrite(sm.pinTrig, HIGH);
    delayMicroseconds(12);
    digitalWrite(sm.pinTrig, LOW);

    sm.phaseStartMs = millis();
    sm.phase        = SonarPhase::WaitEchoStart;
}

// ---------------------------------------------------------------------------
// Private — KY-032 IR and KY-025 Reed debounce
// ---------------------------------------------------------------------------

/// Reads and debounces both the IR obstacle sensor and the Reed switch.
///
/// Both sensors are active-low. A confirmed state requires DEBOUNCE_SAMPLES (2)
/// consecutive readings in the same direction. A single disagreeing reading resets
/// the counter.
///
/// Mirrors the 2+ consecutive sample debounce described in bridge_code_review.md §4.
void BridgeSensors::_updateIrReed() {
    // IR obstacle — active-low (obstacle = LOW).
    // Mirrors ObstacleSensorTrait::is_blocked() → pin.is_low() in sensors.rs.
    bool irBlocked = (digitalRead(PIN_IR) == LOW);
    if (irBlocked) {
        if (_irConfirmCount < DEBOUNCE_SAMPLES) _irConfirmCount++;
    } else {
        _irConfirmCount = 0;
    }

    // Reed switch — active-low (magnet present = LOW = bridge closed).
    // Mirrors ReedSensorTrait::is_closed() → pin.is_low() in sensors.rs.
    bool reedLow = (digitalRead(PIN_REED) == LOW);
    if (reedLow) {
        if (_reedConfirmCount < DEBOUNCE_SAMPLES) _reedConfirmCount++;
    } else {
        _reedConfirmCount = 0;
    }
}

// ---------------------------------------------------------------------------
// Private — HX711 non-blocking state machine
// ---------------------------------------------------------------------------

/// Advances the HX711 weight sensor through its two-phase state machine.
///
/// Phase::Taring — collects HX711_TARE_SAMPLES raw readings (ignoring glitches)
///   every HX711_TARE_POLL_MS milliseconds and computes the zero-weight baseline.
///   Transitions to Phase::Reading once the baseline is established.
///
/// Phase::Reading — polls every HX711_POLL_MS milliseconds.
///   Raw weight is converted to grams using the scale factor from load_cell.rs.
///   If grams > CAR_THRESHOLD_G → increment carCounter (capped at HX711_CONFIRM_SAMPLES).
///   If grams ≤ CAR_THRESHOLD_G → reset carCounter and apply EMA drift correction:
///     baseline = baseline × (1 − DRIFT_ALPHA) + current × DRIFT_ALPHA
///   This "drift killer" mirrors the exact logic in the test_load_cell loop in load_cell.rs.
void BridgeSensors::_updateHx711() {
    unsigned long now     = millis();
    unsigned long pollMs  = (_hx711.phase == Hx711Phase::Taring)
                                ? HX711_TARE_POLL_MS
                                : HX711_POLL_MS;

    if (now - _hx711.lastPollMs < pollMs) {
        return;
    }

    // Check if HX711 has data ready (DOUT LOW = ready).
    // Mirrors the while self.data.is_high() busy-wait in sensors.rs, but
    // here we simply skip this poll cycle if data is not ready yet.
    if (digitalRead(PIN_HX711_DATA) != LOW) {
        // Not ready; skip this poll interval but note whether we've been
        // waiting too long. Mirrors the 100 ms timeout in sensors.rs.
        if (now - _hx711.lastPollMs >= HX711_READY_TIMEOUT_MS) {
            _hx711.lastPollMs = now; // reset to avoid spinning forever
        }
        return;
    }

    int32_t raw = _hx711ReadRaw();
    _hx711.lastPollMs = now;

    if (_isHx711Glitch(raw)) {
        // Silently discard corrupt readings.
        // Mirrors the val != 0 && val != -1 && val != 8388607 guard in load_cell.rs.
        return;
    }

    switch (_hx711.phase) {
        // -----------------------------------------------------------------------
        case Hx711Phase::Taring:
            _hx711.tareAccum += static_cast<float>(raw);
            _hx711.tareSamples++;

            if (_hx711.tareSamples >= HX711_TARE_SAMPLES) {
                _hx711.baseline = _hx711.tareAccum / static_cast<float>(HX711_TARE_SAMPLES);
                _hx711.phase    = Hx711Phase::Reading;
            }
            break;

        // -----------------------------------------------------------------------
        case Hx711Phase::Reading: {
            float current = static_cast<float>(raw);
            float diff    = current - _hx711.baseline;
            if (diff < 0.0f) diff = -diff; // fabsf without math.h dependency
            float grams   = diff / HX711_SCALE;

            if (grams > CAR_THRESHOLD_G) {
                // Increment carCounter, capped at HX711_CONFIRM_SAMPLES so that
                // isWeightDetected() stays stable without counter overflow.
                if (_hx711.carCounter < HX711_CONFIRM_SAMPLES) {
                    _hx711.carCounter++;
                }
            } else {
                _hx711.carCounter = 0;

                // Drift compensation — EMA blends the baseline toward the current
                // reading when the bridge is empty.
                // Mirrors: baseline = (baseline * 0.8) + (current_raw * 0.2) in load_cell.rs.
                _hx711.baseline = (_hx711.baseline * (1.0f - DRIFT_ALPHA))
                                + (current * DRIFT_ALPHA);
            }
            break;
        }
    }
}

/// Bit-bangs 24 bits from the HX711 and returns a sign-extended int32.
///
/// Translated directly from Hx711::read() in sensors.rs.
/// delayMicroseconds(1) mirrors delay_us_blocking(1) — the HX711 datasheet
/// requires SCLK to remain HIGH for < 60 µs to avoid triggering power-down mode,
/// so these delays are blocking (no cooperative yield).
int32_t BridgeSensors::_hx711ReadRaw() {
    int32_t value = 0;

    for (uint8_t i = 0; i < 24; i++) {
        digitalWrite(PIN_HX711_CLK, HIGH);
        delayMicroseconds(1);
        value <<= 1;
        if (digitalRead(PIN_HX711_DATA) == HIGH) {
            value |= 1;
        }
        digitalWrite(PIN_HX711_CLK, LOW);
        delayMicroseconds(1);
    }

    // 25th pulse sets the gain to 128 for the next reading.
    // Mirrors the extra sclk pulse at the end of Hx711::read() in sensors.rs.
    digitalWrite(PIN_HX711_CLK, HIGH);
    delayMicroseconds(1);
    digitalWrite(PIN_HX711_CLK, LOW);

    // Sign-extend 24-bit two's complement to 32-bit.
    // Mirrors: if (value & 0x800000) != 0 { value |= !0xffffff } in sensors.rs.
    if (value & 0x800000) {
        value |= static_cast<int32_t>(0xFF000000);
    }

    return value;
}

// ---------------------------------------------------------------------------
// Private — KY-040 Encoder polling
// ---------------------------------------------------------------------------

/// Polls the KY-040 encoder for rotation and button state.
///
/// Translated from EncoderTrait::update() and is_pressed() in encoder.rs.
///
/// Rotation detection: on every falling edge of CLK (HIGH → LOW transition),
/// compare DT to CLK. If they differ, rotation is CW (+1); if they match, CCW (−1).
/// This is the standard quadrature decode method for half-step encoders.
///
/// Button: active-low (pressed = LOW), read directly each cycle.
void BridgeSensors::_updateEncoder() {
    bool currentClk = (digitalRead(PIN_ENC_A) == HIGH);

    if (currentClk != _encoder.lastClk) {
        // CLK edge detected — determine direction from DT (Pin B).
        // Mirrors: if self.dt.is_high() != current_clk in encoder.rs.
        bool dt = (digitalRead(PIN_ENC_B) == HIGH);
        if (dt != currentClk) {
            _encoder.position++;
        } else {
            _encoder.position--;
        }
    }

    _encoder.lastClk = currentClk;

    // Button — active-low, no debounce needed for momentary press detection.
    // Mirrors EncoderTrait::is_pressed() → sw.is_low() in encoder.rs.
    _encoder.buttonPressed = (digitalRead(PIN_ENC_BTN) == LOW);
}

} // namespace bridge
