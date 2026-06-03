#pragma once

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

namespace traffic {

// ── Event types ───────────────────────────────────────────────────────────────
// String literals so they can be safely copied into the FreeRTOS queue by value.
namespace Event {
    constexpr const char* VehicleDetected   = "VEHICLE_DETECTED";
    constexpr const char* PhaseGreen        = "PHASE_GREEN";
    constexpr const char* PhaseYellow       = "PHASE_YELLOW";
    constexpr const char* PhaseRed          = "PHASE_RED";
    constexpr const char* PedestrianCrossing = "PEDESTRIAN_CROSSING";
}

namespace State {
    constexpr const char* Green    = "Green";
    constexpr const char* Yellow   = "Yellow";
    constexpr const char* Red      = "Red";
    constexpr const char* Crossing = "Crossing";
    constexpr const char* Idle     = "Idle";
}

namespace Level {
    constexpr const char* Info    = "INFO";
    constexpr const char* Warning = "WARNING";
    constexpr const char* Error   = "ERROR";
}

// ── Payload ───────────────────────────────────────────────────────────────────
// All const char* members must point to string literals in .rodata — safe to
// copy across FreeRTOS tasks by value.
struct TelemetryPayload {
    const char* eventType;
    const char* state;
    const char* level;
    const char* message;
    int         sensor;      // 1, 2, or 3; 0 if not applicable
    int         distanceCm;  // measured distance; 0 if not applicable
};

// ── TelemetryManager ─────────────────────────────────────────────────────────
// Owns a FreeRTOS queue and background task that serialises payloads to JSON
// and HTTP-POSTs them to the backend.  enqueue() is non-blocking and safe to
// call from the Arduino loop task.
class TelemetryManager {
public:
    TelemetryManager(const char* endpoint, const char* deviceCode, const char* apiKey);

    // Starts the background FreeRTOS task and queue.  Call once from setup().
    bool begin();

    // Pushes a payload onto the queue.  Drops silently if the queue is full.
    void enqueue(const TelemetryPayload& payload);

private:
    static void telemetryTask(void* param);
    void        sendPayload(const TelemetryPayload& payload);

    const char*   _endpoint;
    const char*   _deviceCode;
    const char*   _apiKey;
    QueueHandle_t _queue;

    static constexpr size_t QUEUE_DEPTH     = 8;
    static constexpr size_t TASK_STACK_SIZE = 8192;
    static constexpr int    TASK_PRIORITY   = 1;
};

} // namespace traffic
