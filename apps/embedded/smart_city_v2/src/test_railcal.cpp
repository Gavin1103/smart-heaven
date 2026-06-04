// -----------------------------------------------------------------------------
//  Smart Heaven — Smart City Simulation (smart_city_v2 firmware)
//  File: test_railcal.cpp — Interactive railway barrier servo calibration
//
//  Drives the barrier servos directly via LEDC so the open/closed angles
//  can be found by eye. Build/flash:  pio run -e railcal -t upload
//
//  POWER CONSTRAINT: only ONE servo may be energized at a time. Each command
//  attaches the target servo's pin to its LEDC channel and DETACHES the other,
//  so the two SG90s are never driven simultaneously.
//
//  Serial commands (115200 baud, newline-terminated):
//     l<deg>   move LEFT  servo (detaches right)   (e.g. "l90")
//     r<deg>   move RIGHT servo (detaches left)    (e.g. "r10")
//     x        detach BOTH servos (release / quiet)
//  Angle range 0-180. Each command prints the pulse width it applied.
// -----------------------------------------------------------------------------
#include <Arduino.h>
#include "city_config.h"

static constexpr int   CH_L     = 0;
static constexpr int   CH_R     = 1;
static constexpr int   FREQ_HZ  = 50;
static constexpr int   RES_BITS = 14;      // ESP32-S3 LEDC max
static constexpr float FRAME_US = 20000.0f;
static constexpr float PULSE_MIN_US = 500.0f;   // 0 deg
static constexpr float PULSE_MAX_US = 2500.0f;  // 180 deg

static bool leftAttached  = false;
static bool rightAttached = false;

static float angleToUs(int deg) {
  if (deg < 0)   deg = 0;
  if (deg > 180) deg = 180;
  return PULSE_MIN_US + (deg / 180.0f) * (PULSE_MAX_US - PULSE_MIN_US);
}

static uint32_t angleToDuty(int deg) {
  float maxDuty = static_cast<float>((1UL << RES_BITS) - 1);
  return static_cast<uint32_t>((angleToUs(deg) / FRAME_US) * maxDuty + 0.5f);
}

static void detachLeft() {
  if (leftAttached) { ledcDetachPin(RAIL_SERVO_LEFT_PIN);  leftAttached  = false; }
}
static void detachRight() {
  if (rightAttached) { ledcDetachPin(RAIL_SERVO_RIGHT_PIN); rightAttached = false; }
}

// Energize exactly one servo: attach its pin, write the angle, detach the other.
static void moveOne(char which, int deg) {
  uint32_t duty = angleToDuty(deg);
  if (which == 'l') {
    detachRight();                                   // never both at once
    if (!leftAttached) { ledcAttachPin(RAIL_SERVO_LEFT_PIN, CH_L); leftAttached = true; }
    ledcWrite(CH_L, duty);
    Serial.printf("[RailCal] LEFT  -> %3d deg (%.0f us)  [right detached]\n", deg, angleToUs(deg));
  } else if (which == 'r') {
    detachLeft();                                    // never both at once
    if (!rightAttached) { ledcAttachPin(RAIL_SERVO_RIGHT_PIN, CH_R); rightAttached = true; }
    ledcWrite(CH_R, duty);
    Serial.printf("[RailCal] RIGHT -> %3d deg (%.0f us)  [left detached]\n", deg, angleToUs(deg));
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("[RailCal] ready. ONE servo at a time (power limit).");
  Serial.println("[RailCal] commands: l<deg> | r<deg> | x (detach both)");
  ledcSetup(CH_L, FREQ_HZ, RES_BITS);
  ledcSetup(CH_R, FREQ_HZ, RES_BITS);
  // Boot quiet: nothing attached, no servo energized.
}

void loop() {
  static String buf;
  while (Serial.available()) {
    char c = static_cast<char>(Serial.read());
    if (c == '\n' || c == '\r') {
      buf.trim();
      if (buf.length() >= 1) {
        char w = static_cast<char>(tolower(buf[0]));
        if (w == 'x') {
          detachLeft();
          detachRight();
          Serial.println("[RailCal] both servos detached (released)");
        } else if (buf.length() >= 2 && (w == 'l' || w == 'r')) {
          int deg = buf.substring(1).toInt();
          moveOne(w, deg);
        } else {
          Serial.println("[RailCal] ? use l<deg> / r<deg> / x");
        }
      }
      buf = "";
    } else {
      buf += c;
    }
  }
}
