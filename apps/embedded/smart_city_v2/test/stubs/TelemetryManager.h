#pragma once
#include <stdint.h>
#include <vector>

namespace telemetry {

enum class EventCode : uint8_t {
    StateTransition  = 0x01,
    BoatDetected     = 0x02,
    BoatCleared      = 0x03,
    FaultEntered     = 0x04,
    FaultRecovered   = 0x05,
    HomingComplete   = 0x06,
    BridgeOpened     = 0x07,
    BridgeClosed     = 0x08,
    ClosingAborted   = 0x09,
    StartupValidated = 0x0A,
    // Railway crossing
    TrainDetected    = 0x20,
    TrainCleared     = 0x21,
    RailwayClosed    = 0x22,
    RailwayOpened    = 0x23,
};

struct TelemetryField {
    enum class Type : uint8_t { Bool, Int };
    const char* key;
    Type        type;
    int32_t     value;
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

    // Test convenience: look up a field by key.
    const TelemetryField* find(const char* k) const {
        for (uint8_t i = 0; i < count; ++i) {
            const char* a = fields[i].key; const char* b = k;
            while (*a && *a == *b) { ++a; ++b; }
            if (*a == *b) return &fields[i];
        }
        return nullptr;
    }
};

struct TelemetryPayload {
    EventCode      eventCode;
    const char*    fromState;
    const char*    toState;
    const char*    faultReason;
    TelemetryData  data;
    uint32_t       uptimeMs;
    const char*    deviceCode = nullptr;
};

class TelemetryManager {
public:
    std::vector<TelemetryPayload> log;
    TelemetryManager(const char*, const char*) {}
    bool begin() { return true; }
    void enqueue(const TelemetryPayload& p) { log.push_back(p); }
};

} // namespace telemetry
