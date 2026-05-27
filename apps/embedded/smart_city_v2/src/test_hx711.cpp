// =============================================================================
// test_hx711.cpp — Standalone HX711 load-cell amplifier bench test
// =============================================================================
// Tests the HX711 + load cell on their own, wired DIRECTLY to the ESP32-S3
// (bypasses the Bridge Node PCB / MCP23017). Use this to verify your soldering.
//
// Upload : pio run -e hxtest -t upload
// Monitor: pio device monitor -e hxtest
//
// ── Wiring (ESP32-S3 DevKitM-1) ──────────────────────────────────────────────
//   HX711 VCC  -> 3V3      (use 3V3 so DOUT logic level is safe for the ESP32)
//   HX711 GND  -> GND
//   HX711 DT   -> GPIO 5   (DOUT, data, input to ESP32)
//   HX711 SCK  -> GPIO 6   (PD_SCK, clock, output from ESP32)
//
//   Load cell -> HX711:  E+ -> red,  E- -> black,  A+ -> white,  A- -> green
//   (wire colors vary by load cell; swap A+/A- if the sign reads inverted)
//
// No external library needed — this bit-bangs the HX711 protocol directly,
// the same way BridgeSensors does, so a good read here means good soldering.
// =============================================================================

#include <Arduino.h>

static constexpr uint8_t HX_DT_PIN  = 5;   // DOUT  (input)
static constexpr uint8_t HX_SCK_PIN = 6;   // PD_SCK (output)

// HX711 is "ready" when DOUT goes LOW. Returns false if it never goes ready.
static bool hxWaitReady(uint32_t timeoutMs = 1000) {
    uint32_t start = millis();
    while (digitalRead(HX_DT_PIN) == HIGH) {
        if (millis() - start > timeoutMs) return false;
        delay(1);
    }
    return true;
}

// Reads one 24-bit two's-complement sample, then pulses a 25th time to leave
// the next conversion at gain = 128 (channel A).
static int32_t hxReadRaw() {
    int32_t value = 0;
    for (uint8_t i = 0; i < 24; i++) {
        digitalWrite(HX_SCK_PIN, HIGH);
        delayMicroseconds(1);
        value = (value << 1) | (digitalRead(HX_DT_PIN) & 0x01);
        digitalWrite(HX_SCK_PIN, LOW);
        delayMicroseconds(1);
    }
    // 25th pulse: 1 pulse total after 24 -> gain 128, channel A
    digitalWrite(HX_SCK_PIN, HIGH);
    delayMicroseconds(1);
    digitalWrite(HX_SCK_PIN, LOW);
    delayMicroseconds(1);

    if (value & 0x800000) value |= (int32_t)0xFF000000;  // sign-extend 24->32 bit
    return value;
}

// Average N ready samples for a stable reading.
static int32_t hxReadAverage(uint8_t times) {
    int64_t sum = 0;
    for (uint8_t i = 0; i < times; i++) {
        if (!hxWaitReady()) return 0;
        sum += hxReadRaw();
    }
    return (int32_t)(sum / times);
}

static int32_t _baseline = 0;

void setup() {
    Serial.begin(115200);
    delay(300);
    pinMode(HX_SCK_PIN, OUTPUT);
    pinMode(HX_DT_PIN, INPUT);
    digitalWrite(HX_SCK_PIN, LOW);   // SCK low = HX711 powered on

    Serial.println(F("\n=== HX711 bench test ==="));
    Serial.println(F("DT=GPIO5, SCK=GPIO6."));

    if (!hxWaitReady(1500)) {
        Serial.println(F("[HX711] ERROR: chip never became ready (DOUT stuck HIGH)."));
        Serial.println(F("  -> check VCC/GND, DT/SCK wiring and solder joints."));
    } else {
        Serial.println(F("[HX711] chip responding. Taring (keep deck empty)..."));
        _baseline = hxReadAverage(20);
        Serial.printf("[HX711] tare baseline = %ld\n", (long)_baseline);
        Serial.println(F("Now place / remove weight and watch the delta.\n"));
    }
}

void loop() {
    if (!hxWaitReady(1000)) {
        Serial.println(F("[HX711] not ready (DOUT HIGH) — check wiring."));
        delay(500);
        return;
    }
    int32_t raw   = hxReadAverage(10);
    int32_t delta = raw - _baseline;
    Serial.printf("[HX711] raw=%ld   delta=%ld\n", (long)raw, (long)delta);
    delay(400);
}
