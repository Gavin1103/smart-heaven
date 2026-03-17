# Railway Barrier - Analyse

## Goal

To determine the functional, technical, and safety requirements of a Smart City railway barrier system.

## Functional requirements

- Detect when a train is approaching and when it has passed
- Automatically close and open the barrier
- Provide warning signals (LED / buzzer)
- Show system status (OLED / serial / backend)
- Support manual override (buttons)
- Log events (e.g. train detected, barrier closed)

## Technical requirements

- Use sensors to detect train movement ESP32 processes sensor data and controls the system
- Servo motor controls the barrier
- ESP32 communicates with backend (Wi-Fi)
- System maintains clear state (e.g. idle, closing, closed)
- System works without backend connection

## Reliability & safety

- Fail-safe: prefer barrier closed on errors
- Avoid false detections (false positives/negatives)
- Stable behavior (no rapid switching)
- Fast enough response before train arrives
- System must recover after errors
- Manual control must always be possible

## Detection options (short comparison)

- Ultrasonic → easy but less reliable
- Laser/LDR → precise but needs alignment
- Physical trigger → simple and reliable
- Best option: 2 detection points (arrival + departure)

## Key insight

- ESP32 must control the barrier locally
- Backend is only for monitoring/logging