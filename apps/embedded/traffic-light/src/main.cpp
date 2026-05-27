#include <esp32-hal.h>
#include <Arduino.h>
#include <WiFi.h>
#include "traffic_config.h"
#include "TelemetryManager.h"

// ── Pin definitions ───────────────────────────────────────────────────────────
const int triggerPin = 10;
const int echoPinT1  = 13;
const int echoPinT2  = 11;
const int echoPinT3  = 12;

// SN74HC595N shift register
const int dataPin  = 5;   // DS  (pin 14)
const int latchPin = 6;   // ST_CP (pin 12)
const int clockPin = 7;   // SH_CP (pin 11)

// Buzzer
const int tonePin = 15;

// Traffic light 3 — direct GPIO
const int redTraffic    = 18;
const int orangeTraffic = 17;
const int greenTraffic  = 16;

// ── Timing ────────────────────────────────────────────────────────────────────
const int delayGreenToYellow = 3000;
const int delayYellowToRed   = 1000;
const int redCleantime       = 700;
unsigned long padDuration    = 6000;

// ── Globals ───────────────────────────────────────────────────────────────────
byte led = 0;
int  lastDistance = 0;  // set by measure(), read by traffic functions for telemetry

static traffic::TelemetryManager gTelemetry(
    TRAFFIC_TELEMETRY_ENDPOINT,
    TRAFFIC_DEVICE_CODE,
    TRAFFIC_API_KEY
);

// ── Forward declarations ──────────────────────────────────────────────────────
bool measure(int trafficNumber);
void traffic1();
void traffic2();
void traffic3();
void playMelody();
void padTone();
void pad();
void wachtMillis(unsigned long tijd);

// ── WiFi ──────────────────────────────────────────────────────────────────────
static void connectWiFi() {
    Serial.printf("[WiFi] Connecting to \"%s\"\n", TRAFFIC_WIFI_SSID);
    WiFi.setAutoReconnect(true);
    WiFi.begin(TRAFFIC_WIFI_SSID, TRAFFIC_WIFI_PASSWORD);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED &&
           millis() - start < TRAFFIC_WIFI_TIMEOUT_MS) {
        vTaskDelay(pdMS_TO_TICKS(500));
        Serial.print(".");
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("[WiFi] Connected — IP: %s\n",
                      WiFi.localIP().toString().c_str());
    } else {
        Serial.println("[WiFi] WARN: connection failed — telemetry will be offline");
    }
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void setup() {
    pinMode(dataPin, OUTPUT);
    pinMode(latchPin, OUTPUT);
    pinMode(clockPin, OUTPUT);
    pinMode(tonePin, OUTPUT);
    pinMode(greenTraffic, OUTPUT);
    pinMode(orangeTraffic, OUTPUT);
    pinMode(redTraffic, OUTPUT);
    pinMode(triggerPin, OUTPUT);
    pinMode(echoPinT1, INPUT);
    pinMode(echoPinT2, INPUT);
    pinMode(echoPinT3, INPUT);
    digitalWrite(redTraffic, HIGH);
    Serial.begin(115200);

    connectWiFi();
    gTelemetry.begin();
}

// ── Loop ──────────────────────────────────────────────────────────────────────
void loop() {
    traffic1();
    traffic2();
    pad();
    traffic3();
}

// ── Traffic functions ─────────────────────────────────────────────────────────
void traffic1() {
    if (measure(1)) {
        Serial.println("Vehicle detected at traffic 1");
        gTelemetry.enqueue({
            traffic::Event::VehicleDetected, traffic::State::Red,
            traffic::Level::Info,
            "Vehicle detected at sensor 1",
            1, lastDistance
        });

        for (int i = 1; i <= 3; i++) {
            led = (1 << i) | (1 << 6) | (1 << 7);
            digitalWrite(redTraffic, HIGH);
            digitalWrite(latchPin, LOW);
            shiftOut(dataPin, clockPin, MSBFIRST, led);
            digitalWrite(latchPin, HIGH);

            if (i == 1) {
                gTelemetry.enqueue({
                    traffic::Event::PhaseGreen, traffic::State::Green,
                    traffic::Level::Info, "Traffic 1 — green phase", 1, 0
                });
                wachtMillis(delayGreenToYellow);
            } else if (i == 2) {
                gTelemetry.enqueue({
                    traffic::Event::PhaseYellow, traffic::State::Yellow,
                    traffic::Level::Info, "Traffic 1 — yellow phase", 1, 0
                });
                wachtMillis(delayYellowToRed);
            } else if (i == 3) {
                gTelemetry.enqueue({
                    traffic::Event::PhaseRed, traffic::State::Red,
                    traffic::Level::Info, "Traffic 1 — red phase", 1, 0
                });
                wachtMillis(redCleantime);
            }
        }
    } else {
        Serial.println("No vehicle detected at traffic 1");
    }
}

void traffic2() {
    if (measure(2)) {
        Serial.println("Vehicle detected at traffic 2");
        gTelemetry.enqueue({
            traffic::Event::VehicleDetected, traffic::State::Red,
            traffic::Level::Info,
            "Vehicle detected at sensor 2",
            2, lastDistance
        });

        for (int i = 4; i <= 6; i++) {
            led = (1 << i) | (1 << 3) | (1 << 7);
            digitalWrite(redTraffic, HIGH);
            digitalWrite(latchPin, LOW);
            shiftOut(dataPin, clockPin, MSBFIRST, led);
            digitalWrite(latchPin, HIGH);

            if (i == 4) {
                gTelemetry.enqueue({
                    traffic::Event::PhaseGreen, traffic::State::Green,
                    traffic::Level::Info, "Traffic 2 — green phase", 2, 0
                });
                wachtMillis(delayGreenToYellow);
            } else if (i == 5) {
                gTelemetry.enqueue({
                    traffic::Event::PhaseYellow, traffic::State::Yellow,
                    traffic::Level::Info, "Traffic 2 — yellow phase", 2, 0
                });
                wachtMillis(delayYellowToRed);
            } else if (i == 6) {
                gTelemetry.enqueue({
                    traffic::Event::PhaseRed, traffic::State::Red,
                    traffic::Level::Info, "Traffic 2 — red phase", 2, 0
                });
                wachtMillis(redCleantime);
            }
        }
    } else {
        Serial.println("No vehicle detected at traffic 2");
    }
}

void traffic3() {
    if (measure(3)) {
        Serial.println("Vehicle detected at traffic 3");
        gTelemetry.enqueue({
            traffic::Event::VehicleDetected, traffic::State::Red,
            traffic::Level::Info,
            "Vehicle detected at sensor 3",
            3, lastDistance
        });

        led = (1 << 3) | (1 << 6) | (1 << 7);
        digitalWrite(redTraffic, HIGH);
        digitalWrite(latchPin, LOW);
        shiftOut(dataPin, clockPin, MSBFIRST, led);
        digitalWrite(latchPin, HIGH);

        for (int i = 1; i <= 3; i++) {
            if (i == 1) {
                digitalWrite(redTraffic, LOW);
                digitalWrite(greenTraffic, HIGH);
                gTelemetry.enqueue({
                    traffic::Event::PhaseGreen, traffic::State::Green,
                    traffic::Level::Info, "Traffic 3 — green phase", 3, 0
                });
                wachtMillis(delayGreenToYellow);
            } else if (i == 2) {
                digitalWrite(greenTraffic, LOW);
                digitalWrite(orangeTraffic, HIGH);
                gTelemetry.enqueue({
                    traffic::Event::PhaseYellow, traffic::State::Yellow,
                    traffic::Level::Info, "Traffic 3 — yellow phase", 3, 0
                });
                wachtMillis(delayYellowToRed);
            } else if (i == 3) {
                digitalWrite(orangeTraffic, LOW);
                digitalWrite(redTraffic, HIGH);
                gTelemetry.enqueue({
                    traffic::Event::PhaseRed, traffic::State::Red,
                    traffic::Level::Info, "Traffic 3 — red phase", 3, 0
                });
                wachtMillis(redCleantime);
            }
            Serial.println("red");
        }
    } else {
        Serial.println("No vehicle detected at traffic 3");
    }
}

void pad() {
    gTelemetry.enqueue({
        traffic::Event::PedestrianCrossing, traffic::State::Crossing,
        traffic::Level::Info, "Pedestrian crossing active", 0, 0
    });

    led = (1 << 0) | (1 << 3) | (1 << 6);
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, led);
    digitalWrite(latchPin, HIGH);

    padTone();

    led = (1 << 3) | (1 << 6) | (1 << 7);
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, led);
    digitalWrite(latchPin, HIGH);
}

// ── Helpers ───────────────────────────────────────────────────────────────────
void padTone() {
    unsigned long start = millis();
    while (millis() - start < padDuration) {
        if (millis() - start < (padDuration * 0.74)) {
            tone(tonePin, 440);
            wachtMillis(70);
            noTone(tonePin);
        } else {
            tone(tonePin, 440);
            wachtMillis(710);
            noTone(tonePin);
        }
        wachtMillis(10);
    }
}

void wachtMillis(unsigned long tijd) {
    vTaskDelay(pdMS_TO_TICKS(tijd));
}

bool measure(int trafficNumber) {
    int echoPin;
    switch (trafficNumber) {
        case 1: echoPin = echoPinT1; break;
        case 2: echoPin = echoPinT2; break;
        case 3: echoPin = echoPinT3; break;
        default: return false;
    }

    digitalWrite(triggerPin, LOW);
    delayMicroseconds(2);
    digitalWrite(triggerPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(triggerPin, LOW);

    int duration = pulseIn(echoPin, HIGH);
    int distance = duration * 0.034 / 2;
    lastDistance = distance;

    wachtMillis(500);
    Serial.printf("Distance T%d: %d cm\n", trafficNumber, distance);

    return distance > 0 && distance < 5;
}
