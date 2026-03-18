# Railway Barrier - Analyze

## Goal

For this learning goal, I want to create a safe and reliable railway barrier.  
To achieve this, I researched what makes a railway barrier reliable and safe.  
Based on this research, I translated the findings into functional, technical, and safety requirements for a Smart City
railway barrier system.

## Functional requirements

- Detect when a train is approaching and when it has passed
- Automatically close and open the barrier
- Provide visual warning signals (LED)
- Provide audible warning signals (buzzer)
- Support manual override (buttons)
- Show system status (serial / backend)
- Log events (e.g. train detected, barrier closed)

(Crump, 2024)

## Reliability & safety

- Fail-safe: barrier closes on errors
- Stable behavior (no rapid switching)
- Balanced warning time (too much warning time → impatient users → distrust in the barrier)
- Manual control must always be possible

(Crump, 2024)

## Components that can be used

To explore possible solutions for a safe and reliable railway barrier, I analyzed which components from the kit could
potentially be used in the system. The final selection will be justified in the advice section.

- Microcontroller (ESP32 S3/C3): makes decisions (open/close) and sends data to the API
- LED lights: provide visual warning
- Active and passive buzzer: provide audible warning
- Stepper motor: controls opening and closing of the barrier
- SG90 mini servo: controls opening and closing of the barrier
- Ultrasonic sensor: detects the train
- Laser/LDR: detects the train

## Technical requirements

The following technical requirements are derived from the functional and safety requirements described above (Crump,
2024).

- The system must continuously read and process sensor data to detect an approaching train with minimal delay
- The system must reliably detect a train under different conditions (e.g. distance, angle, or environmental noise)
- The system must debounce and validate sensor input to prevent false positives or noise
- The ESP32 must process all sensor data locally without relying on external systems
- The barrier must transition between states using a defined state machine (e.g. idle → closing → closed → opening)
- The servo/stepper motor must move gradually to prevent sudden or unstable movements
- The system must ensure a minimum warning time before closing the barrier
- The system must prevent rapid state switching (e.g. open/close loops)
- The system must default to a safe state (barrier closed) when an error occurs
- The system must remain operational without a backend connection
- The system must support manual override input at all times

## Key insight

- Real-time decision-making must happen locally on the ESP32 to ensure reliability and low latency
- The backend should not be part of the control loop, but only used for monitoring and logging

# References

Crump, W. (2024, January 16). *How railroad crossings work — Practical engineering*. Practical Engineering.  
https://practical.engineering/blog/2023/12/29/how-railroad-crossings-work

What Are Level Crossings and How to Drive Through Them Safely? (n.d.). Evans Halshaw.  
https://www.evanshalshaw.com/blog/how-do-level-crossings-work/?srsltid=AfmBOorh89qrFSM8WoNcMv_nnzlNL347oP1KEj5jxKlJY31G-b1yZ8Ek