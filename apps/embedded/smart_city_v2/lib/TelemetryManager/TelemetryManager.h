// -----------------------------------------------------------------------------
//  Smart Heaven — Smart City Simulation (smart_city_v2 firmware)
//  File: TelemetryManager.h — Decoupled HTTP telemetry sink (FreeRTOS queue)
//
//  Author:  Rocco Reus
//  License: MIT — see LICENSE at the repository root.
//  Copyright (c) 2026 Rocco Reus.
// -----------------------------------------------------------------------------
#pragma once

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

namespace telemetry {

// ── Event codes ───────────────────────────────────────────────────────────────
// Every bridge state transition enqueues a payload with one of these codes.
// Codes 0x02–0x0B are assigned to semantically significant transitions so the
// backend can filter without parsing state-name strings.
enum class EventCode : uint8_t {
    // ── Shared (any device) ────────────────────────────────────────────────
    StateTransition   = 0x01,  // generic: any transition not covered below
    FaultEntered      = 0x04,  // any → Fault
    FaultRecovered    = 0x05,  // Fault → recovery state
    StartupValidated  = 0x0A,  // Startup → first operational state

    // ── Bridge (0x02–0x09) ──────────────────────────────────────────────────
    BoatDetected      = 0x02,  // IdleClosed → BoatDetected
    BoatCleared       = 0x03,  // BoatDetected → IdleClosed (timeout/abort)
    HomingComplete    = 0x06,  // Homing → IdleClosed
    BridgeOpened      = 0x07,  // Opening → Open
    BridgeClosed      = 0x08,  // Closing → RaiseBarriers
    ClosingAborted    = 0x09,  // Closing → Opening (obstacle reversed close)

    // ── Railway crossing (0x20–0x2F) ──────────────────────────────────────────
    TrainDetected     = 0x20,  // Idle → TrainApproaching
    TrainCleared      = 0x21,  // TrainApproaching → Idle (false alarm)
    RailwayClosed     = 0x22,  // Closing → Closed (barriers down)
    RailwayOpened     = 0x23,  // Opening → Idle (barriers up)
};

// ── Device-specific data ───────────────────────────────────────────────────────
// Each device fills its own readings into `data.sensors` — there is no shared
// bridge-shaped struct, so the railway sends `trainDetected`, the bridge sends
// `boatDetected`/`reedClosed`/…, etc. Fields are plain values (key points to a
// string literal in .rodata) so the whole payload copies safely across the
// FreeRTOS queue by value.
struct TelemetryField {
    enum class Type : uint8_t { Bool, Int };
    // No default member initializers: keeps this an aggregate so the
    // {key, type, value} brace-init below compiles under gnu++11 (Arduino).
    // The whole payload is value-initialized (`TelemetryPayload p{}`), which
    // zero-initializes every field, so unused entries are still well-defined.
    const char* key;
    Type        type;
    int32_t     value;   // bool stored as 0/1
};

struct TelemetryData {
    static constexpr uint8_t MAX_FIELDS = 8;
    TelemetryField fields[MAX_FIELDS];
    uint8_t        count = 0;

    void addBool(const char* key, bool v) {
        if (count < MAX_FIELDS) fields[count++] = {key, TelemetryField::Type::Bool, v ? 1 : 0};
    }
    void addInt(const char* key, int32_t v) {
        if (count < MAX_FIELDS) fields[count++] = {key, TelemetryField::Type::Int, v};
    }
};

// ── Payload ───────────────────────────────────────────────────────────────────
// Copied into the FreeRTOS queue by value.  All const char* members point to
// string literals in .rodata — safe to transfer across tasks.
struct TelemetryPayload {
    EventCode      eventCode;
    const char*    fromState;   // stateToString() result; never nullptr
    const char*    toState;     // stateToString() result; never nullptr
    const char*    faultReason; // faultReasonToString() result; nullptr if not a fault
    TelemetryData  data;        // device-specific readings (→ JSON data.sensors)
    uint32_t       uptimeMs;
    // Per-event device identifier (Advise.md "deviceCode"). When nullptr the
    // TelemetryManager falls back to the device id it was constructed with, so
    // single-device nodes (e.g. the bridge) don't need to set it.
    const char*    deviceCode = nullptr;
};

// ── TelemetryManager ─────────────────────────────────────────────────────────
// Owns a FreeRTOS queue + background task that serialises payloads to JSON and
// HTTP-POSTs them to the backend.  enqueue() is non-blocking and safe to call
// from any FreeRTOS task (including the 100 Hz bridge task).
class TelemetryManager {
public:
    TelemetryManager(const char* endpoint, const char* deviceId);

    // Starts the background FreeRTOS task and queue.  Call once from setup().
    bool begin();

    // Pushes a payload onto the queue.  Drops silently if the queue is full.
    void enqueue(const TelemetryPayload& payload);

private:
    static void telemetryTask(void* param);
    void        sendPayload(const TelemetryPayload& payload);
    static const char* eventCodeToString(EventCode code);
    static const char* eventLevel(EventCode code);   // INFO / WARNING / ERROR

    const char*   _endpoint;
    const char*   _deviceId;
    QueueHandle_t _queue;

    static constexpr size_t QUEUE_DEPTH     = 16;
    static constexpr size_t TASK_STACK_SIZE = 8192;
    static constexpr int    TASK_PRIORITY   = 2;
};

} // namespace telemetry
