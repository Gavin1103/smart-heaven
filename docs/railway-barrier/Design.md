# Railway Barrier - Design

## System overview

System consists of 4 parts:

- Detection
- Control (ESP32)
- Barrier + feedback
- Backend

## Architecture

- ESP32 reads sensors and controls barrier
- Backend receives events (not controlling)
- Local-first → works without internet

## Detection design

- Two detection points
    - Before crossing → approaching
    - After crossing → passed
- Each triggers a clear event

## Barrier design

- Servo motor
    - Open = angle 1
    - Closed = angle 2
- Simple and reliable for prototype

## Feedback design

- LED:
    - Green → safe
    - Red → barrier closed
- Optional buzzer during closing
- Optional OLED / serial → system state

## Manual control

- Buttons:
    - Open barrier
    - Close barrier
- Used for testing and fallback

## Control logic (State machine)

States:

- Idle
- Approaching
- Closing
- Closed
- Opening
- Error

Transitions:

- Sensor A → Closing
- Barrier closed → Closed
- Sensor B → Opening

## Backend design

API example:

- POST /events → send events
- GET /status → current state
- GET /events → history

Event data:

- timestamp 
- eventType 
- state 
- deviceId

## Safety by design

- ESP32 controls everything locally
- Backend failure ≠ system failure
- Fail-safe → barrier stays closed 
- State machine prevents unstable behavior

## Modularity
Separate components:
- Sensor logic
- Control logic
- Motor control 
- Communication

→ easier to maintain and extend

## Design summary

- ESP32 controls system locally
- Servo = barrier
- 2 sensors = reliable detection 
- Backend = monitoring 
- State machine = stable behavior