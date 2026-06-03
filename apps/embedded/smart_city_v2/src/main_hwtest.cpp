// =============================================================================
// main_hwtest.cpp — Hardware Validation Sketch
// =============================================================================
// Interactive serial menu to verify every pin of the Bridge Node PCB before
// running production firmware. Uses the same BridgeMotion, BridgeSensors, and
// BridgeSignaling production drivers so results reflect real wiring.
//
// Upload : pio run -e hwtest -t upload
// Monitor: pio device monitor -e hwtest
//
// Commands (send via Serial Monitor):
//   s  — Stepper Test   : 500 steps fwd then 500 back; prints encoder live
//   b  — Barrier Test   : open barriers, wait 1 s, close; servos detach after
//   l  — Lights/Buzzer  : cycle Q0-Q7 one at a time, then beep buzzer
//   i  — Input Monitor  : print reed / IR / weight states for 5 seconds
//   v  — VarServo       : sweep LEFT then RIGHT 0->180 degrees
// =============================================================================

#include <Arduino.h>
#include "I2CManager.h"
#include "MCP23017.h"
#include "PCA9685.h"
#include "BridgeMotion.h"
#include "BridgeSensors.h"
#include "BridgeSignaling.h"
#include "city_config.h"

using namespace bridge;

// ---- PCB peripherals -------------------------------------------------------- //
static I2CManager    _i2c(I2C_SDA_PIN, I2C_SCL_PIN, 100000);
static MCP23017      _mcp(_i2c, ADDR_BRIDGE_MCP_BASE);
static PCA9685       _pca(_i2c, ADDR_BRIDGE_PCA_BASE);

// ---- Subsystem instances ---------------------------------------------------- //
static BridgeMotion    _motion(_mcp, _pca);
static BridgeSensors   _sensors(_mcp, _pca);
static BridgeSignaling _signaling(_mcp, _pca);

// ---- Top-level test selector ------------------------------------------------ //
enum class ActiveTest : uint8_t { None, Stepper, Barrier, Lights, InputMonitor, VarServo, Calibration };
static ActiveTest _active = ActiveTest::None;

// ===========================================================================
// 's' — Stepper Test
// ===========================================================================
enum class StepperPhase : uint8_t { Forward, Back, Done };
static StepperPhase  _stepperPhase   = StepperPhase::Done;
static unsigned long _stepperPrintMs = 0;

static void startStepperTest() {
    _active       = ActiveTest::Stepper;
    _stepperPhase = StepperPhase::Forward;
    _sensors.resetEncoderPosition();
    Serial.println(F("\n[STEPPER] START — moving 500 steps FORWARD"));
    _motion.moveBy(500);
}

static void updateStepperTest() {
    if (_motion.isStepperMoving() && (millis() - _stepperPrintMs >= 200UL)) {
        _stepperPrintMs = millis();
        Serial.print(F("  enc="));
        Serial.println(_sensors.getEncoderPosition());
    }

    if (_stepperPhase == StepperPhase::Forward && !_motion.isStepperMoving()) {
        int32_t pos = _sensors.getEncoderPosition();
        Serial.print(F("[STEPPER] FORWARD done. Encoder="));
        Serial.println(pos);
        if (pos == 0) {
            Serial.println(F("  WARN: encoder still 0 — check MCP23017 GPB1/GPB2."));
        }
        _stepperPhase = StepperPhase::Back;
        Serial.println(F("[STEPPER] Moving 500 steps BACK..."));
        _motion.moveBy(-500);

    } else if (_stepperPhase == StepperPhase::Back && !_motion.isStepperMoving()) {
        int32_t pos = _sensors.getEncoderPosition();
        Serial.print(F("[STEPPER] BACK done. Final encoder="));
        Serial.println(pos);
        if (pos >= -5 && pos <= 5) {
            Serial.println(F("[STEPPER] PASS (net offset within +/-5 counts)."));
        } else {
            Serial.print(F("[STEPPER] NOTE: offset "));
            Serial.print(pos);
            Serial.println(F(" — stepper may have skipped steps."));
        }
        _stepperPhase = StepperPhase::Done;
        _active       = ActiveTest::None;
    }
}

// ===========================================================================
// 'b' — Barrier Test
// ===========================================================================
// Tests each servo in full isolation — open -> close -> detach — before
// touching the second servo (5V 500 mA rail limit: two stalled servos = ~1200 mA).
//
// Servos are driven through PCA9685 via BridgeMotion helper methods:
//   setLeftServoAngle() / detachLeftServo()
//   setRightServoAngle() / detachRightServo()
//
// Sequence:
//   LEFT  -> L_SERVO_OPEN -> BARRIER_MOVE_MS -> L_SERVO_CLOSED -> BARRIER_MOVE_MS -> detach
//   [BARRIER_STAGGER_MS settle]
//   RIGHT -> R_SERVO_OPEN -> BARRIER_MOVE_MS -> R_SERVO_CLOSED -> BARRIER_MOVE_MS -> detach
// ===========================================================================

enum class BarrierTestPhase : uint8_t {
    LeftOpening,
    LeftClosing,
    LeftDetach,
    RightOpening,
    RightClosing,
    Done,
};

static BarrierTestPhase _barrierPhase = BarrierTestPhase::Done;
static unsigned long    _barrierTimer = 0;

static void startBarrierTest() {
    _active       = ActiveTest::Barrier;
    _barrierPhase = BarrierTestPhase::LeftOpening;
    _barrierTimer = millis();

    _motion.setLeftServoAngle(BridgeMotion::L_SERVO_OPEN);
    Serial.print(F("\n[BARRIER] LEFT servo — opening ("));
    Serial.print(BridgeMotion::L_SERVO_OPEN);
    Serial.println(F("deg)..."));
}

static void updateBarrierTest() {
    unsigned long elapsed = millis() - _barrierTimer;

    switch (_barrierPhase) {
        case BarrierTestPhase::LeftOpening:
            if (elapsed >= BridgeMotion::BARRIER_MOVE_MS) {
                Serial.print(F("[BARRIER] LEFT open done. Closing ("));
                Serial.print(BridgeMotion::L_SERVO_CLOSED);
                Serial.println(F("deg)..."));
                _motion.setLeftServoAngle(BridgeMotion::L_SERVO_CLOSED);
                _barrierPhase = BarrierTestPhase::LeftClosing;
                _barrierTimer = millis();
            }
            break;

        case BarrierTestPhase::LeftClosing:
            if (elapsed >= BridgeMotion::BARRIER_MOVE_MS) {
                _motion.detachLeftServo();
                Serial.println(F("[BARRIER] LEFT close done. Detached. Settling..."));
                _barrierPhase = BarrierTestPhase::LeftDetach;
                _barrierTimer = millis();
            }
            break;

        case BarrierTestPhase::LeftDetach:
            if (elapsed >= BridgeMotion::BARRIER_STAGGER_MS) {
                _motion.setRightServoAngle(BridgeMotion::R_SERVO_OPEN);
                Serial.print(F("[BARRIER] RIGHT servo — opening ("));
                Serial.print(BridgeMotion::R_SERVO_OPEN);
                Serial.println(F("deg)..."));
                _barrierPhase = BarrierTestPhase::RightOpening;
                _barrierTimer = millis();
            }
            break;

        case BarrierTestPhase::RightOpening:
            if (elapsed >= BridgeMotion::BARRIER_MOVE_MS) {
                Serial.print(F("[BARRIER] RIGHT open done. Closing ("));
                Serial.print(BridgeMotion::R_SERVO_CLOSED);
                Serial.println(F("deg)..."));
                _motion.setRightServoAngle(BridgeMotion::R_SERVO_CLOSED);
                _barrierPhase = BarrierTestPhase::RightClosing;
                _barrierTimer = millis();
            }
            break;

        case BarrierTestPhase::RightClosing:
            if (elapsed >= BridgeMotion::BARRIER_MOVE_MS) {
                _motion.detachRightServo();
                Serial.println(F("[BARRIER] RIGHT close done. Detached. PASS."));
                _barrierPhase = BarrierTestPhase::Done;
                _active       = ActiveTest::None;
            }
            break;

        case BarrierTestPhase::Done:
            break;
    }
}

// ===========================================================================
// 'l' — Lights Test
// ===========================================================================
static constexpr unsigned long LIGHT_STEP_MS  = 1500UL;
static constexpr uint8_t       LIGHT_STEP_COUNT = 4;

static uint8_t       _lightStep      = 0;
static unsigned long _lightStepStart = 0;

// Steps reflect the assembled PCB: two road signals + two water signals, each a
// red+green pair. Each step lights BOTH physical LEDs of that logical signal.
static const char* const LIGHT_NAMES[LIGHT_STEP_COUNT] = {
    "Road RED (both car reds)",
    "Road GREEN (both car greens)",
    "Water RED (both boat reds)",
    "Water GREEN (both boat greens)"
};

static void _clearAllOutputs() {
    _signaling.setRoadTraffic(Color::Off);
    _signaling.setWaterTraffic(Color::Off);
    _signaling.setStatus(false, false);
    _signaling.setFault(false);
}

static void _applyLightStep(uint8_t step) {
    _clearAllOutputs();
    switch (step) {
        case 0: _signaling.setRoadTraffic(Color::Red);    break;
        case 1: _signaling.setRoadTraffic(Color::Green);  break;
        case 2: _signaling.setWaterTraffic(Color::Red);   break;
        case 3: _signaling.setWaterTraffic(Color::Green); break;
        default: break;
    }
}

static void startLightsTest() {
    _active         = ActiveTest::Lights;
    _lightStep      = 0;
    _lightStepStart = millis();
    _applyLightStep(0);
    Serial.print(F("\n[LIGHTS] "));
    Serial.println(LIGHT_NAMES[0]);
}

static void updateLightsTest() {
    unsigned long elapsed = millis() - _lightStepStart;

    if (elapsed >= LIGHT_STEP_MS) {
        _lightStep++;
        _lightStepStart = millis();

        if (_lightStep < LIGHT_STEP_COUNT) {
            _applyLightStep(_lightStep);
            Serial.print(F("[LIGHTS] "));
            Serial.println(LIGHT_NAMES[_lightStep]);
        } else {
            _clearAllOutputs();
            Serial.println(F("[LIGHTS] PASS."));
            _active = ActiveTest::None;
        }
    }
}

// ===========================================================================
// 'v' — Variable Servo Sweep
// ===========================================================================
// Sweeps LEFT then RIGHT one degree at a time via PCA9685, clamped to each
// servo's calibrated [open..closed] range so it can never drive the arms past
// their mechanical stop. Single-servo-at-a-time rule preserved (5V rail safety).
// ===========================================================================
static constexpr unsigned long VS_STEP_MS = 20UL;

// Sweep bounds = each servo's calibrated travel (lo = smaller of open/closed).
static constexpr uint8_t VS_L_LO = BridgeMotion::L_SERVO_OPEN < BridgeMotion::L_SERVO_CLOSED
                                       ? BridgeMotion::L_SERVO_OPEN : BridgeMotion::L_SERVO_CLOSED;
static constexpr uint8_t VS_L_HI = BridgeMotion::L_SERVO_OPEN > BridgeMotion::L_SERVO_CLOSED
                                       ? BridgeMotion::L_SERVO_OPEN : BridgeMotion::L_SERVO_CLOSED;
static constexpr uint8_t VS_R_LO = BridgeMotion::R_SERVO_OPEN < BridgeMotion::R_SERVO_CLOSED
                                       ? BridgeMotion::R_SERVO_OPEN : BridgeMotion::R_SERVO_CLOSED;
static constexpr uint8_t VS_R_HI = BridgeMotion::R_SERVO_OPEN > BridgeMotion::R_SERVO_CLOSED
                                       ? BridgeMotion::R_SERVO_OPEN : BridgeMotion::R_SERVO_CLOSED;

enum class VarServoPhase : uint8_t { LeftSweep, LeftSettle, RightSweep, Done };

static VarServoPhase _vsPhase     = VarServoPhase::Done;
static uint8_t       _vsAngle     = 0;
static unsigned long _vsStepTimer = 0;

static void startVarServoTest() {
    _active      = ActiveTest::VarServo;
    _vsPhase     = VarServoPhase::LeftSweep;
    _vsAngle     = VS_L_LO;
    _vsStepTimer = millis();

    _motion.setLeftServoAngle(VS_L_LO);
    Serial.printf("\n[VARSERVO] LEFT servo sweep %u->%udeg\n", VS_L_LO, VS_L_HI);
    Serial.printf("  L angle=%u\n", VS_L_LO);
}

static void updateVarServoTest() {
    unsigned long elapsed = millis() - _vsStepTimer;

    switch (_vsPhase) {

        case VarServoPhase::LeftSweep:
            if (elapsed >= VS_STEP_MS) {
                _vsStepTimer = millis();
                if (_vsAngle < VS_L_HI) {
                    _vsAngle++;
                    _motion.setLeftServoAngle(_vsAngle);
                    Serial.printf("  L angle=%u\n", _vsAngle);
                } else {
                    _motion.detachLeftServo();
                    Serial.println(F("[VARSERVO] LEFT done. Detached. Settling..."));
                    _vsPhase     = VarServoPhase::LeftSettle;
                    _vsStepTimer = millis();
                }
            }
            break;

        case VarServoPhase::LeftSettle:
            if (elapsed >= BridgeMotion::BARRIER_STAGGER_MS) {
                _vsAngle = VS_R_LO;
                _motion.setRightServoAngle(VS_R_LO);
                Serial.printf("[VARSERVO] RIGHT servo sweep %u->%udeg\n", VS_R_LO, VS_R_HI);
                Serial.printf("  R angle=%u\n", VS_R_LO);
                _vsPhase     = VarServoPhase::RightSweep;
                _vsStepTimer = millis();
            }
            break;

        case VarServoPhase::RightSweep:
            if (elapsed >= VS_STEP_MS) {
                _vsStepTimer = millis();
                if (_vsAngle < VS_R_HI) {
                    _vsAngle++;
                    _motion.setRightServoAngle(_vsAngle);
                    Serial.printf("  R angle=%u\n", _vsAngle);
                } else {
                    _motion.detachRightServo();
                    Serial.println(F("[VARSERVO] RIGHT done. Detached. PASS."));
                    _vsPhase = VarServoPhase::Done;
                    _active  = ActiveTest::None;
                }
            }
            break;

        case VarServoPhase::Done:
            break;
    }
}

// ===========================================================================
// 'i' — Input Monitor
// ===========================================================================
static constexpr unsigned long INPUT_DURATION_MS   = 5000UL;
static constexpr unsigned long INPUT_PRINT_RATE_MS =  500UL;

static unsigned long _inputEnd       = 0;
static unsigned long _inputLastPrint = 0;

static void startInputMonitor() {
    _active         = ActiveTest::InputMonitor;
    _inputEnd       = millis() + INPUT_DURATION_MS;
    _inputLastPrint = 0;
    Serial.println(F("\n[INPUT] Monitoring for 5 s — trigger sensors now."));
    Serial.println(F("  [reed | ir | weight | sonar E mm | sonar W mm]"));
}

static void updateInputMonitor() {
    if (millis() >= _inputEnd) {
        Serial.println(F("[INPUT] Done."));
        _active = ActiveTest::None;
        return;
    }

    if (millis() - _inputLastPrint >= INPUT_PRINT_RATE_MS) {
        _inputLastPrint = millis();
        Serial.print(F("  reed="));
        Serial.print(_sensors.isReedClosed()       ? F("CLOSED  ") : F("open    "));
        Serial.print(F(" ir="));
        Serial.print(_sensors.isObstacleBlocking() ? F("BLOCKED ") : F("clear   "));
        Serial.print(F(" weight="));
        Serial.print(_sensors.isWeightDetected() ? F("DETECTED") : F("none    "));
        Serial.print(F(" sonarE="));
        Serial.print(_sensors.getDistanceEastMm());
        Serial.print(F("mm"));
        Serial.print(_sensors.isBoatDetectedEast() ? F("(NEAR)") : F("      "));
        Serial.print(F(" sonarW="));
        Serial.print(_sensors.getDistanceWestMm());
        Serial.print(F("mm"));
        Serial.print(_sensors.isBoatDetectedWest() ? F("(NEAR)") : F("      "));
        // HX711 load-cell diagnostics: raw sample, grams above baseline, and
        // how many reads vs. not-ready polls — tells dead-vs-miscalibrated.
        Serial.printf("  | HX raw=%ld g=%.0f base=%.0f reads=%u notReady=%u\n",
                      (long)_sensors.debugHxRaw(), _sensors.debugHxGrams(),
                      _sensors.debugHxBaseline(), _sensors.debugHxReads(),
                      _sensors.debugHxNotReady());
    }
}

static void printMenu(); // defined below; used by the calibration 'q' handler

// ===========================================================================
// 'c' — Calibration mode (real-time single-keypress; no Enter needed)
// ===========================================================================
// Dial in the production constants live at the bench:
//   - FULL_ROTATION         : jog the deck open and read off the step count
//   - L/R_SERVO_OPEN/CLOSED  : nudge each servo angle by eye
// Right arrow = forward = bridge OPENS / deck rises (matches startOpeningMotor).
// Step position is the cumulative COMMANDED steps from zero; press 'z' with the
// deck physically CLOSED so the count maps straight onto FULL_ROTATION.
// ===========================================================================
static constexpr int CAL_JOG_MIN     = 5;
static constexpr int CAL_JOG_MAX      = 1000;
static constexpr int CAL_SERVO_NUDGE  = 5;

static long _calStepPos    = 0;
static int  _calJog        = 200;
static int  _calLeftAngle  = BridgeMotion::L_SERVO_CLOSED;
static int  _calRightAngle = BridgeMotion::R_SERVO_CLOSED;

// Escape-sequence state for decoding arrow keys (ESC [ A/B/C/D or ESC O A..D).
enum class CalEsc : uint8_t { None, Esc, Bracket };
static CalEsc _calEsc = CalEsc::None;

static void printCalHelp() {
    Serial.println(F("\n=== CALIBRATION (real-time keys — NO Enter) ==="));
    Serial.println(F("  <- / ->   jog stepper back / forward (forward = OPEN)"));
    Serial.println(F("  up / down double / halve the jog size"));
    Serial.println(F("  z         zero step counter (deck fully CLOSED)"));
    Serial.println(F("  o         mark current pos as OPEN -> FULL_ROTATION"));
    Serial.println(F("  [ / ]     LEFT  servo  -5 / +5 deg"));
    Serial.println(F("  ; / '     RIGHT servo  -5 / +5 deg"));
    Serial.println(F("  x         detach both servos"));
    Serial.println(F("  p status   ? help   q quit"));
    Serial.println(F("===============================================\n"));
}

static void printCalStatus() {
    Serial.printf("[CAL] stepPos=%ld (jog=%d)  Lservo=%d  Rservo=%d  enc=%ld\n",
                  _calStepPos, _calJog, _calLeftAngle, _calRightAngle,
                  (long)_sensors.getEncoderPosition());
}

static void startCalibration() {
    _active = ActiveTest::Calibration;
    _calEsc = CalEsc::None;
    printCalHelp();
    printCalStatus();
}

static void _calJogSteps(int n) {  // n signed: + forward/open, - back/close
    if (_motion.isStepperMoving()) {
        Serial.println(F("[CAL] busy — stepper still moving, try again"));
        return;
    }
    if (n == 0) return;
    _motion.moveBy(n);
    _calStepPos += n;
    Serial.printf("[CAL] %s %d -> stepPos=%ld\n", n > 0 ? "forward" : "back",
                  n > 0 ? n : -n, _calStepPos);
}

static void _calNudgeLeft(int d) {
    _calLeftAngle = constrain(_calLeftAngle + d, 0, 180);
    _motion.setLeftServoAngle((uint8_t)_calLeftAngle);
    Serial.printf("[CAL] LEFT servo = %d deg\n", _calLeftAngle);
}

static void _calNudgeRight(int d) {
    _calRightAngle = constrain(_calRightAngle + d, 0, 180);
    _motion.setRightServoAngle((uint8_t)_calRightAngle);
    Serial.printf("[CAL] RIGHT servo = %d deg\n", _calRightAngle);
}

static void _calSetJog(int v) {
    _calJog = constrain(v, CAL_JOG_MIN, CAL_JOG_MAX);
    Serial.printf("[CAL] jog size = %d\n", _calJog);
}

// Arrow final byte: 'A' up, 'B' down, 'C' right, 'D' left.
static void handleCalArrow(char a) {
    switch (a) {
        case 'C': _calJogSteps(_calJog);   break; // right -> forward / OPEN
        case 'D': _calJogSteps(-_calJog);  break; // left  -> back / CLOSE
        case 'A': _calSetJog(_calJog * 2); break; // up
        case 'B': _calSetJog(_calJog / 2); break; // down
        default: break;
    }
}

static void handleCalKey(char c) {
    switch (c) {
        case 'z':
            _calStepPos = 0;
            _sensors.resetEncoderPosition();
            Serial.println(F("[CAL] zeroed (= CLOSED/home)"));
            break;
        case 'o':
            Serial.printf("[CAL] OPEN at stepPos=%ld  -> set FULL_ROTATION = %ld\n",
                          _calStepPos, _calStepPos);
            break;
        case '[':  _calNudgeLeft(-CAL_SERVO_NUDGE);  break;
        case ']':  _calNudgeLeft(+CAL_SERVO_NUDGE);  break;
        case ';':  _calNudgeRight(-CAL_SERVO_NUDGE); break;
        case '\'': _calNudgeRight(+CAL_SERVO_NUDGE); break;
        case 'x':
            _motion.detachLeftServo();
            _motion.detachRightServo();
            Serial.println(F("[CAL] both servos detached"));
            break;
        case 'p': printCalStatus(); break;
        case '?': printCalHelp();   break;
        case 'q':
            _motion.detachLeftServo();
            _motion.detachRightServo();
            _active = ActiveTest::None;
            Serial.println(F("[CAL] exit — servos detached"));
            printMenu();
            break;
        case '\r': case '\n': case ' ': break; // ignore whitespace
        default: break;                          // ignore stray keys silently
    }
}

static void updateCalibration() {
    while (Serial.available()) {
        char c = static_cast<char>(Serial.read());
        switch (_calEsc) {
            case CalEsc::None:
                if (c == 0x1B) _calEsc = CalEsc::Esc; // ESC -> maybe an arrow
                else handleCalKey(c);
                break;
            case CalEsc::Esc:
                _calEsc = (c == '[' || c == 'O') ? CalEsc::Bracket : CalEsc::None;
                if (_calEsc == CalEsc::None) handleCalKey(c); // lone ESC + key
                break;
            case CalEsc::Bracket:
                handleCalArrow(c);
                _calEsc = CalEsc::None;
                break;
        }
    }
}

// ===========================================================================
// 'd' — Full bridge demo cycle (for recording)
// ===========================================================================
// Runs the complete open/close choreography on the production drivers using the
// calibrated values: stop road -> lower barriers -> raise deck -> water green ->
// hold -> water red -> lower deck -> raise barriers -> road green. Blocking, but
// pumps the motion/signaling FSMs internally. Press 'x' during it to abort.
// ===========================================================================
static constexpr int DEMO_DECK_STEPS = 7400; // == BridgeController::FULL_ROTATION

static void demoPump() {
    _motion.update();
    _sensors.update();
    _signaling.update();
}

static bool demoAbort() {
    if (Serial.available()) {
        char c = static_cast<char>(Serial.read());
        if (c == 'x' || c == 'X') {
            _motion.stopAll();
            _signaling.setRoadTraffic(Color::Off);
            _signaling.setWaterTraffic(Color::Off);
            Serial.println(F("[DEMO] ABORTED."));
            return true;
        }
    }
    return false;
}

// Returns false if aborted.
static bool demoHold(unsigned long ms) {
    unsigned long t0 = millis();
    while (millis() - t0 < ms) {
        demoPump();
        if (demoAbort()) return false;
    }
    return true;
}

static bool demoWaitStepper() {
    while (_motion.isStepperMoving()) {
        demoPump();
        if (demoAbort()) return false;
    }
    return true;
}

static bool demoWaitBarriers() {
    while (_motion.isBarrierMoving()) {
        demoPump();
        if (demoAbort()) return false;
    }
    return true;
}

static void runDemoCycle() {
    Serial.println(F("\n[DEMO] ===== Bridge open/close cycle ====="));

    Serial.println(F("[DEMO] Road RED — stopping road traffic"));
    _signaling.setRoadTraffic(Color::Red);
    _signaling.setWaterTraffic(Color::Red);
    if (!demoHold(1500)) return;

    Serial.println(F("[DEMO] Lowering barriers across the road"));
    _motion.setBarriers(false);
    if (!demoWaitBarriers()) return;
    if (!demoHold(800)) return;

    Serial.println(F("[DEMO] Raising bridge deck (opening)..."));
    _motion.moveBy(DEMO_DECK_STEPS);
    if (!demoWaitStepper()) return;

    Serial.println(F("[DEMO] Water GREEN — waterway open, boats may pass"));
    _signaling.setWaterTraffic(Color::Green);
    if (!demoHold(3000)) return;

    Serial.println(F("[DEMO] Water RED — waterway closing"));
    _signaling.setWaterTraffic(Color::Red);
    if (!demoHold(800)) return;

    Serial.println(F("[DEMO] Lowering bridge deck (closing)..."));
    _motion.moveBy(-DEMO_DECK_STEPS);
    if (!demoWaitStepper()) return;

    Serial.println(F("[DEMO] Raising barriers — road clear"));
    _motion.setBarriers(true);
    if (!demoWaitBarriers()) return;
    if (!demoHold(800)) return;

    Serial.println(F("[DEMO] Road GREEN — road traffic resumes. Cycle complete."));
    _signaling.setRoadTraffic(Color::Green);
    if (!demoHold(1500)) return;
    _signaling.setRoadTraffic(Color::Off);
    _signaling.setWaterTraffic(Color::Off);
}

// ===========================================================================
// Menu
// ===========================================================================
static void printMenu() {
    Serial.println(F("\n=== Bridge HW Validation ==="));
    Serial.println(F("  s  Stepper  — 500 fwd + 500 back, encoder live"));
    Serial.println(F("  b  Barriers — left: open->close->detach, then right: open->close->detach"));
    Serial.println(F("  l  Lights   — road R/G then water R/G (LED pairs)"));
    Serial.println(F("  i  Inputs   — reed / IR / weight monitor 5 s"));
    Serial.println(F("  v  VarServo — sweep L then R 0->180deg, prints each degree"));
    Serial.println(F("  c  Calibrate— interactive stepper jog + servo angle set"));
    Serial.println(F("  d  Demo     — full open/close cycle for recording ('x' aborts)"));
    Serial.println(F("  a  Addr scan— I2C bus scan (lists responding addresses)"));
    Serial.println(F("============================\n"));
}

// ===========================================================================
// Arduino entry points
// ===========================================================================
void setup() {
    Serial.begin(115200);
    delay(1500); // wait for USB CDC to enumerate on ESP32-S3

    bool i2cOk = _i2c.begin();
    bool mcpOk = _mcp.begin(MCP_A_IODIR, MCP_B_IODIR, MCP_A_PULLUP, MCP_B_PULLUP);
    bool pcaOk = _pca.begin(50.0f);

    Serial.println(F("\n[HW VALIDATION] I2C bus init:"));
    Serial.print(F("  I2CManager      : "));
    Serial.println(i2cOk ? F("OK") : F("FAIL"));
    Serial.print(F("  MCP23017 (0x20) : "));
    Serial.println(mcpOk ? F("OK") : F("FAIL — check I2C wiring / address jumpers"));
    Serial.print(F("  PCA9685  (0x40) : "));
    Serial.println(pcaOk ? F("OK") : F("FAIL — check I2C wiring / address jumpers"));

    bool motionOk    = _motion.begin();
    bool sensorsOk   = _sensors.begin();
    bool signalingOk = _signaling.begin();

    Serial.println(F("[HW VALIDATION] Subsystems:"));
    Serial.print(F("  BridgeMotion    : "));
    Serial.println(motionOk    ? F("OK") : F("FAIL"));
    Serial.print(F("  BridgeSensors   : "));
    Serial.println(sensorsOk   ? F("OK") : F("FAIL"));
    Serial.print(F("  BridgeSignaling : "));
    Serial.println(signalingOk ? F("OK") : F("FAIL"));

    printMenu();
}

void loop() {
    _motion.update();
    _sensors.update();
    _signaling.update();

    // Calibration is a persistent, line-based mode — it owns the serial input
    // until 'q'. Handle it before the single-key dispatch so its commands and
    // numeric arguments aren't eaten by the menu reader.
    if (_active == ActiveTest::Calibration) {
        updateCalibration();
        return;
    }

    if (Serial.available()) {
        char cmd = static_cast<char>(Serial.read());

        if (cmd == '\r' || cmd == '\n') return;

        if (_active != ActiveTest::None) {
            Serial.println(F("[!] Test in progress — wait for it to finish."));
            return;
        }

        switch (cmd) {
            case 's': startStepperTest();  break;
            case 'b': startBarrierTest();  break;
            case 'l': startLightsTest();   break;
            case 'i': startInputMonitor(); break;
            case 'v': startVarServoTest(); break;
            case 'c': startCalibration();  break;
            case 'd': runDemoCycle();      break;
            case 'a': {
                Serial.println(F("\n[SCAN] Scanning I2C bus 0x08-0x77..."));
                auto found = _i2c.scan();
                Serial.printf("[SCAN] %u device(s) found.\n", (unsigned)found.size());
                break;
            }
            default:
                Serial.print(F("[!] Unknown command: "));
                Serial.println(cmd);
                printMenu();
                break;
        }
    }

    switch (_active) {
        case ActiveTest::Stepper:      updateStepperTest();  break;
        case ActiveTest::Barrier:      updateBarrierTest();  break;
        case ActiveTest::Lights:       updateLightsTest();   break;
        case ActiveTest::InputMonitor: updateInputMonitor(); break;
        case ActiveTest::VarServo:     updateVarServoTest(); break;
        case ActiveTest::Calibration:  break; // handled above
        case ActiveTest::None:         break;
    }
}
