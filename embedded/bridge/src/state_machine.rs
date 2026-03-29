use embassy_time::Instant;

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum BarrierState {
    Open,
    MovingDown(Instant),
    Closed,
    MovingUp(Instant),
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum FaultReason {
    HomingTimeout,
    OpeningTimeout,
    ClosingTimeout,
    StallDuringOpening,
    StallDuringClosing,
    InvalidStartupState,
    SafetyCheckFailed,
    EncoderMismatch,
    SensorReadTimeout,
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum BridgeState {
    Startup,
    Homing(Instant),
    IdleClosed,
    BoatDetected(Instant),
    WarningRoadTraffic(Instant),
    LowerBarriers(Instant),
    WaitBridgeClear(Instant),
    WaterPrepRedGreen(Instant),
    Opening(Instant),
    Open(Instant),
    ClosingCheckClearance(Instant),
    Closing(Instant),
    RaiseBarriers(Instant),
    Fault(FaultReason),
}
