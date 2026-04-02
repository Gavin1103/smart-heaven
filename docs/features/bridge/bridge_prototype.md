# Smart Drawbridge Prototype

## 1. Context of the Evidence

This evidence represents the final realization of the Smart Drawbridge prototype for Smart Heaven City. It shows that
the bridge is a real physical prototype and that the embedded Rust software controls the bridge safely through sensing,
motor control, and state-based logic.

## 2. Who Created the Evidence

- Author: Rocco Reus
- Role: Embedded & Robotics Engineer
- Date: April 1, 2026

## 3. What is the Goal of the Evidence

The goal of this evidence is to show that the bridge prototype exists and functions as intended. It demonstrates that
the system was built, tested, reviewed, and validated as a safe automated drawbridge prototype.

## 4. What Am I Watching in This Evidence?

<video controls width="70%" style="max-height: 360px; height: auto;">
  <source src="/assets/videos/rocco/bridge-video.mp4" type="video/mp4">
</video>


In this video, the bridge prototype is shown performing its normal operating sequence:

- **Startup and self-check:** The bridge initializes its sensors and peripherals.
- **Homing:** The stepper motor moves the bridge until the reed sensor is triggered, establishing a zero-point.
- **Boat Detection:** A boat (represented by an object in the video) is detected by the ultrasonic sensors.
- **Warning Road Traffic:** The traffic lights switch to warning mode and the buzzer sounds.
- **Lowering Barriers:** The servo motors move the barriers to the closed position.
- **Opening the Bridge:** The stepper motor raises the drawbridge to its fully open state.
- **Closing Sequence:** When the boat is no longer detected, the bridge automatically reverses the sequence to safely close and reopen road traffic.

The video shows the bridge's reactive nature: it starts the opening sequence when an object is placed in front of it and begins its closing sequence when the object is removed, demonstrating the robustness of its sensor-based logic.

## 5. Additional Evidence

### 5.1 Review of Code

The bridge software underwent a thorough peer review after refactoring. The review confirmed that:
- Refactoring did not break the existing behavioral logic.
- The state machine and task orchestration are functionally equivalent to the previous version.
- Logic for hardware-driving components is preserved within a trait-based abstraction for better testability.

For more details, see the [Bridge Code Review](bridge_code_review.md).

Additionally, this code is reviewed in gitlab merge requests:
- [Bridge Code Review](TODO ADD LINK)


### 5.2 Unit Tests and Linting Evidence

The project uses `cargo clippy` and unit tests to ensure code quality and logical correctness.

**Linting (Clippy Output):**
The code passes clippy without any warnings or errors.

![Clippy Output](../../assets/images/rocco/clippy-output.png)

**Unit Test Execution:**
The state machine logic is verified through automated unit tests.

<!-- TODO add unit test output here -->

### 5.3 Hardware Integration Evidence

The bridge is a physical prototype integrated with multiple sensors and actuators.

**Wiring Diagrams:**
The electrical design is documented using Fritzing, showing how the ESP32-S3 is connected to the stepper motor, servos, and sensors.

![Fritzing Wiring Diagram](../../assets/images/rocco/fritzing-wiring-diagram-v2.png)

See the full [Wiring and Power Documentation](./bridge_wiring_and_power.md) for details on components and power distribution.

### 5.4 Architecture and Design Evidence

The bridge's behavior is controlled by a Finite State Machine (FSM). This ensures that the bridge transitions between states (like `Idle`, `Warning`, `Opening`) only when specific conditions are met.

![State Machine Diagram](../../assets/images/rocco/state-diagram-v2.png)

The full architecture is described in the [Bridge Architecture Document](./bridge_architecture.md).

### 5.5 Requirements and Safety Specification

The prototype is built to meet specific timing and safety requirements, such as a 30-second homing timeout and automatic reopening if an obstacle is detected while closing.

Refer to the [Safety and Timing Specification](./bridge_safety_and_timing_spec.md).

### 5.6 Logs and Runtime Evidence

During operation, the bridge outputs serial logs that provide real-time information about its state transitions and sensor readings.

```text
[INFO] --- Bridge Startup ---
[INFO] Initializing sensors and motors...
[INFO] State: Homing (Waiting for reed sensor)
[INFO] Reed sensor triggered at position 1250
[INFO] State: IdleClosed
[INFO] Boat detected! (Distance: 120mm)
[INFO] State: WarningRoadTraffic
[INFO] State: LowerBarriers
[INFO] State: Opening
[INFO] Bridge fully open.
[INFO] Boat cleared. (Distance: >1000mm)
[INFO] State: Closing
[INFO] Bridge closed and seated.
[INFO] State: IdleClosed
```

## 6. Future Evidence (Work in Progress)

The current evidence shows the bridge reacting to boats and handling its core sequences. Future documentation updates (planned for next week) will include:
- Videos showing car detection behavior on the bridge.
- Scenarios where a car is on the bridge when a boat arrives (wait-for-clear logic).
- Weight sensor calibration and drift compensation tests.

## 7. Conclusion

This evidence shows that the Smart Drawbridge is a real working prototype and that its behavior has been supported by software verification, testing, and design documentation.