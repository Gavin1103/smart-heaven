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

struct SensorSnapshot {
    bool boatDetected;
    bool obstacleDetected;
    bool carDetected;
    bool reedClosed;
    int  stepperPos;
};

struct TelemetryPayload {
    EventCode      eventCode;
    const char*    fromState;
    const char*    toState;
    const char*    faultReason;
    SensorSnapshot sensors;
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
