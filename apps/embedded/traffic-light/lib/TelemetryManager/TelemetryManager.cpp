#include "TelemetryManager.h"
#include "traffic_config.h"
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFi.h>

namespace traffic {

TelemetryManager::TelemetryManager(const char* endpoint,
                                   const char* deviceCode,
                                   const char* apiKey)
    : _endpoint(endpoint), _deviceCode(deviceCode), _apiKey(apiKey), _queue(nullptr) {}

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
    Serial.printf("[Telemetry] %s — sensor=%d state=%s\n",
                  payload.eventType, payload.sensor, payload.state);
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
        Serial.printf("[Telemetry] WiFi offline — dropping %s\n", p.eventType);
        return;
    }

    JsonDocument doc;
    doc["deviceCode"] = _deviceCode;
    doc["eventType"]  = p.eventType;
    doc["state"]      = p.state;
    doc["level"]      = p.level;
    doc["message"]    = p.message;

    if (p.sensor > 0 || p.distanceCm > 0) {
        JsonObject data = doc["data"].to<JsonObject>();
        if (p.sensor > 0)      data["sensor"]      = p.sensor;
        if (p.distanceCm > 0)  data["distance_cm"] = p.distanceCm;
    }

    char body[512];
    serializeJson(doc, body, sizeof(body));

    HTTPClient http;
    http.begin(_endpoint);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Api-Key", _apiKey);
    http.setTimeout(TRAFFIC_HTTP_TIMEOUT_MS);

    int httpCode = http.POST(body);
    if (httpCode > 0) {
        Serial.printf("[Telemetry] POST %s → HTTP %d\n", p.eventType, httpCode);
    } else {
        Serial.printf("[Telemetry] POST failed (%s): %s\n",
                      p.eventType, http.errorToString(httpCode).c_str());
    }
    http.end();
}

} // namespace traffic
