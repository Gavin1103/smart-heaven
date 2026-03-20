# Railway Barrier - Advise

Based on the analysis, the following advice is formulated to create a safe and reliable railway barrier system.

## Recommended architecture

- ESP32 as the main controller for real-time decision-making
- Backend for monitoring and logging only
- Local-first design to ensure reliability and low latency

This architecture ensures that the system can operate independently of external systems, which is essential for
safety-critical behavior.

## Hardware choices

**Servo motor (SG90) over stepper motor**

For this prototype, the SG90 mini servo is the most suitable choice for controlling the barrier. The barrier only needs
to move between a limited number of fixed positions, making a servo more practical than a stepper motor.

A servo is easier to control, requires less setup, and introduces less complexity, which improves reliability. A stepper
motor offers more precise control, but this level of precision is not required for this use case.

**LED**

LED lights are recommended for visual warnings. Flashing white lights can be used to signal drivers to stop, followed by
red flashing lights when the barrier is closing.

This provides clear and recognizable visual feedback to users.

**Push button**

A push button is used to implement manual override in case of an emergency. Although a physical toggle switch could
provide a clearer user state, a push button combined with software logic can simulate toggle behavior effectively.

This approach reduces hardware complexity while maintaining full control functionality.

**Ultrasonic sensor over laser/LDR**

For this prototype, the ultrasonic sensor is the most suitable option for train detection. Compared to a laser/LDR
setup, the ultrasonic sensor is easier to integrate and less dependent on precise alignment.

This makes it more practical and reliable in a small-scale prototype. Although ultrasonic sensing can be influenced by
angle and reflection, it is less sensitive to environmental factors such as ambient light.

A laser/LDR setup can also be used as a beam-break sensor, but it is more sensitive to external light and requires
precise alignment, making it less reliable in this context.

**Active buzzer over passive buzzer**

An active buzzer is recommended for audible warnings. It is simple to control and reliable, as it only requires a
digital signal to produce sound.

A passive buzzer would allow more complex sound patterns, but this is not necessary for this prototype and would
introduce unnecessary complexity.

## Detection strategy

To improve reliability, two detection points are recommended: one to detect an approaching train and one to detect when
the train has passed.

This approach provides clearer system logic, reduces ambiguity, and minimizes the chance of incorrect state transitions.

- Sensor A → train approaching → close barrier
- Sensor B → train passed → open barrier

## Software approach

To ensure predictable behavior, easier debugging, and to prevent unstable switching, a state machine is recommended.

The system should include the following states:

- Idle
- Approaching
- Closing
- Closed
- Opening
- Error

This structure ensures controlled transitions and supports fail-safe behavior.

## Communication

To ensure reliable communication with the backend:

- ESP32 → backend via Wi-Fi
- For this prototype: direct backend communication (simpler than MQTT)
- Backend stores events for monitoring

The backend is not part of the control loop, ensuring that system operation is not affected by network issues.

## Safety strategy

- Fail-safe: the barrier remains closed in case of errors
- Add delays and validation to avoid noise and false triggers
- Manual override must always be available

These measures ensure stable and safe system behavior under different conditions.

## Final advice (short)

Best solution:

- ESP32 + servo + 2 sensors
- State-based logic
- Backend for logging only
- Local control = reliable system  