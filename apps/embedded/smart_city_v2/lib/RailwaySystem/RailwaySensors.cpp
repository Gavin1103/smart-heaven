#include "RailwaySensors.h"

namespace railway {

bool RailwaySensors::begin() {
    _a.trigPin = RAIL_SONAR_A_TRIG_PIN;
    _a.echoPin = RAIL_SONAR_A_ECHO_PIN;
    _b.trigPin = RAIL_SONAR_B_TRIG_PIN;
    _b.echoPin = RAIL_SONAR_B_ECHO_PIN;

    pinMode(_a.trigPin, OUTPUT);
    pinMode(_a.echoPin, INPUT);
    pinMode(_b.trigPin, OUTPUT);
    pinMode(_b.echoPin, INPUT);

    digitalWrite(_a.trigPin, LOW);
    digitalWrite(_b.trigPin, LOW);

    // Fire B half a period after A so their echoes never overlap.
    _a.nextFireMs = 0;
    _b.nextFireMs = SONAR_PERIOD_MS / 2;
    return true;
}

void RailwaySensors::update() {
    _updateSonar(_a);
    _updateSonar(_b);
}

void RailwaySensors::_updateSonar(SonarSM& sm) {
    switch (sm.phase) {
        case Phase::WaitTrigger:
            // Signed compare guards against millis() wrap and future schedules.
            if ((int32_t)(millis() - sm.nextFireMs) >= 0) {
                digitalWrite(sm.trigPin, HIGH);
                delayMicroseconds(10);
                digitalWrite(sm.trigPin, LOW);
                sm.triggerUs   = micros();
                sm.nextFireMs += SONAR_PERIOD_MS;
                sm.phase       = Phase::WaitEchoHigh;
            }
            break;

        case Phase::WaitEchoHigh:
            if (digitalRead(sm.echoPin) == HIGH) {
                sm.echoStartUs = micros();
                sm.phase       = Phase::WaitEchoLow;
            } else if (micros() - sm.triggerUs > ECHO_TIMEOUT_US) {
                // No echo at all — nothing in range on this approach.
                _registerSample(sm, false);
                sm.phase = Phase::WaitTrigger;
            }
            break;

        case Phase::WaitEchoLow:
            if (digitalRead(sm.echoPin) == LOW) {
                uint32_t pulseUs = micros() - sm.echoStartUs;
                if (pulseUs >= SONAR_MIN_PULSE_US) {
                    sm.lastDistMm = (pulseUs * 343u) / 2000u;
                    _registerSample(sm, sm.lastDistMm < TRAIN_DETECT_MM);
                } else {
                    _registerSample(sm, false);  // implausibly short → noise
                }
                sm.phase = Phase::WaitTrigger;
            } else if (micros() - sm.echoStartUs > ECHO_TIMEOUT_US) {
                // Echo stuck high / out of range — treat as clear.
                _registerSample(sm, false);
                sm.phase = Phase::WaitTrigger;
            }
            break;
    }
}

void RailwaySensors::_registerSample(SonarSM& sm, bool detected) {
    if (detected) {
        if (sm.confirmCount < DEBOUNCE_SAMPLES) sm.confirmCount++;
    } else {
        sm.confirmCount = 0;
    }
}

} // namespace railway
