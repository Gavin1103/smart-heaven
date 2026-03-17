# Railway Barrier - Advise

## Recommended architecture

- ESP32 = main controller (real-time control)
- Backend = monitoring & logging only
- Local-first design for reliability

## Hardware choices

- Servo motor (SG90) → simple and reliable for barrier
- Two detection points → clear arrival + departure logic
- LED + buzzer → warning signals
- Buttons → manual override
- OLED / Serial → status display

## Detection strategy

- Sensor A → train approaching → close barrier
- Sensor B → train passed → open barrier

Why:

- More reliable than 1 sensor
- Clear system logic
- Less chance of errors

## Software approach

Use a state machine:

- Idle
- Approaching
- Closing
- Closed
- Opening
- Error

Why:

- Predictable behavior
- Easier debugging
- Prevents unstable switching

## Communication

- ESP32 → backend via Wi-Fi (HTTP or MQTT)
- Start with HTTP (simpler)
- Backend stores events

## Safety strategy

- Fail-safe → barrier stays closed on errors
- Add delays / validation to avoid noise
- Manual override always available

## Final advice (short)

Best solution:

- ESP32 + servo + 2 sensors
- State-based logic
- Backend for logging only
- Local control = reliable system