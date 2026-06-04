#include "TelemetryManager.h"
#include "telemetry_config.h"
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFi.h>

namespace telemetry {

// static
const char* TelemetryManager::eventCodeToString(EventCode code) {
    switch (code) {
        case EventCode::StateTransition:  return "STATE_TRANSITION";
        case EventCode::BoatDetected:     return "BOAT_DETECTED";
        case EventCode::BoatCleared:      return "BOAT_CLEARED";
        case EventCode::FaultEntered:     return "FAULT_ENTERED";
        case EventCode::FaultRecovered:   return "FAULT_RECOVERED";
        case EventCode::HomingComplete:   return "HOMING_COMPLETE";
        case EventCode::BridgeOpened:     return "BRIDGE_OPENED";
        case EventCode::BridgeClosed:     return "BRIDGE_CLOSED";
        case EventCode::ClosingAborted:   return "CLOSING_ABORTED";
        case EventCode::StartupValidated: return "STARTUP_VALIDATED";
        case EventCode::TrainDetected:    return "TRAIN_DETECTED";
        case EventCode::TrainCleared:     return "TRAIN_CLEARED";
        case EventCode::RailwayClosed:    return "RAILWAY_CLOSED";
        case EventCode::RailwayOpened:    return "RAILWAY_OPENED";
        default:                          return "UNKNOWN";
    }
}

// static — maps an event to the LOG severity level expected by the backend
// (see docs/telemetry — Advise.md §3.2 "level": INFO | WARNING | ERROR).
const char* TelemetryManager::eventLevel(EventCode code) {
    switch (code) {
        case EventCode::FaultEntered:   return "ERROR";
        case EventCode::FaultRecovered: return "WARNING";
        default:                        return "INFO";
    }
}

TelemetryManager::TelemetryManager(const char* endpoint, const char* deviceId)
    : _endpoint(endpoint), _deviceId(deviceId), _queue(nullptr) {}

bool TelemetryManager::begin() {
    _queue = xQueueCreate(QUEUE_DEPTH, sizeof(TelemetryPayload));
    if (!_queue) {
        Serial.println("[Telemetry] ERROR: queue creation failed");
        return false;
    }
    xTaskCreate(telemetryTask, "TelemetryTask", TASK_STACK_SIZE, this, TASK_PRIORITY, nullptr);
    Serial.println("[Telemetry] Task started");
    return true;
}

void TelemetryManager::enqueue(const TelemetryPayload& payload) {
    if (!_queue) return;
    Serial.printf("[Telemetry] %s  %s → %s\n",
                  eventCodeToString(payload.eventCode),
                  payload.fromState,
                  payload.toState);
    if (xQueueSend(_queue, &payload, 0) != pdTRUE) {
        Serial.println("[Telemetry] WARN: queue full — event dropped");
    }
}

// static — runs as a dedicated FreeRTOS task
void TelemetryManager::telemetryTask(void* param) {
    auto* self = static_cast<TelemetryManager*>(param);
    TelemetryPayload payload;
    for (;;) {
        if (xQueueReceive(self->_queue, &payload, portMAX_DELAY) == pdTRUE) {
            self->sendPayload(payload);
        }
    }
}

void TelemetryManager::sendPayload(const TelemetryPayload& p) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.printf("[Telemetry] WiFi offline — dropping %s\n",
                      eventCodeToString(p.eventCode));
        return;
    }

    // Build the generic telemetry envelope (see docs/telemetry — Advise.md §3.2):
    // top-level identity/event fields, device-specific details nested in "data".
    JsonDocument doc;
    doc["deviceCode"] = p.deviceCode ? p.deviceCode : _deviceId;
    doc["eventType"]  = eventCodeToString(p.eventCode);
    doc["state"]      = p.toState;                 // current functional state
    doc["level"]      = eventLevel(p.eventCode);

    // Human-readable message for dashboards/debugging (char[] → copied by ArduinoJson).
    char message[96];
    if (p.faultReason) {
        snprintf(message, sizeof(message), "Fault: %s (%s -> %s)",
                 p.faultReason, p.fromState, p.toState);
    } else {
        snprintf(message, sizeof(message), "%s: %s -> %s",
                 eventCodeToString(p.eventCode), p.fromState, p.toState);
    }
    doc["message"] = message;

    JsonObject data    = doc["data"].to<JsonObject>();
    data["uptimeMs"]   = p.uptimeMs;
    data["eventCode"]  = static_cast<uint8_t>(p.eventCode);
    data["fromState"]  = p.fromState;
    data["toState"]    = p.toState;
    if (p.faultReason) data["faultReason"] = p.faultReason;
    else               data["faultReason"] = static_cast<const char*>(nullptr);  // → null

    // Device-specific readings — each controller fills its own fields.
    JsonObject sensors = data["sensors"].to<JsonObject>();
    for (uint8_t i = 0; i < p.data.count; ++i) {
        const TelemetryField& f = p.data.fields[i];
        if (f.type == TelemetryField::Type::Bool) sensors[f.key] = (f.value != 0);
        else                                      sensors[f.key] = f.value;
    }

    char body[640];
    serializeJson(doc, body, sizeof(body));

    HTTPClient http;
    http.begin(_endpoint);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Api-Key", TELEMETRY_API_KEY);
    http.setTimeout(TELEMETRY_HTTP_TIMEOUT_MS);

    int httpCode = http.POST(body);
    if (httpCode > 0) {
        Serial.printf("[Telemetry] POST %s → HTTP %d\n",
                      eventCodeToString(p.eventCode), httpCode);
    } else {
        Serial.printf("[Telemetry] POST failed (%s): %s\n",
                      eventCodeToString(p.eventCode),
                      http.errorToString(httpCode).c_str());
    }
    http.end();
}

} // namespace telemetry
