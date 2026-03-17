# Design: Modular and Timing-Safe FSM

## 1. The Central Finite State Machine (FSM)

The bridge is controlled as a strict FSM. Transitions only occur when specific "Guard Conditions" are met, preventing
unsafe behavior like opening while a car is on the deck.

![FSM diagram](../../assets/images/rocco/state-diagram.png)

---

## 2. Core State Transitions & Guards

The following table defines the logic that drives the bridge cycle:

| From State          | To State          | Guard / Condition                                     |
|:--------------------|:------------------|:------------------------------------------------------|
| **Homing**          | **IdleClosed**    | Reed sensor confirms "Zero" position.                 |
| **IdleClosed**      | **BoatDetected**  | HC-SR04 detects approach > threshold.                 |
| **WaitBridgeClear** | **WaterPrep**     | HX711 confirms 0kg on deck & IR beam is clear.        |
| **Opening**         | **Open**          | Stepper reaches `FULL_ROTATION` steps.                |
| **Closing**         | **RaiseBarriers** | Reed sensor confirms deck is fully seated.            |
| **ANY**             | **Fault**         | Timeout expired or Encoder/Stepper mismatch detected. |

---

## 3. Safety Rules

The FSM enforces these non-negotiable rules:

- **No Premature Opening:** Barriers must be confirmed "Down" before the stepper engages.
- **No Trap Closing:** The IR beam must be clear; otherwise, the bridge returns to the "Open" state immediately.
- **Positional Recovery:** On boot, the system must run the **Homing** sequence to find the physical "Zero" before
  entering autonomous mode.
- **Fairness Policy:** A maximum-open-time policy prevents boat traffic from blocking the road indefinitely.