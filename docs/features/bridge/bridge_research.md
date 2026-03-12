# Research: Dutch Bridge Infrastructure and Safety

Public transport and infrastructure in the Netherlands are managed by regional authorities and Rijkswaterstaat.

# Management of Bridges
Bridges (*Beweegbare bruggen*) are critical nodes in the Dutch "Smart City" grid.
- **Priority:** Municipalities decide bridge placement and maintenance. While waterways are vital, bridge software must balance boat flow with road congestion by implementing "cooldown" periods between openings.
- **Safety:** Bridges include barriers, sound signals (buzzers), and light signals to ensure no pedestrians or vehicles are on the deck during movement.

# Nautical Light Signals
In the Netherlands, bridge lights follow specific inland maritime standards:
- **Single Red:** Stop; passage prohibited.
- **Red + Green:** Prepare to sail; the bridge is currently being prepared for opening (motors engaged).
- **Green:** Passage permitted; bridge is fully secured in the open position.

# Application in This Project
This project simulates a simplified version of these systems.
- **Asynchronous Logic:** Using the Rust **Embassy** framework, the ESP32-S3 can monitor safety sensors (IR Beam Break) even while driving a stepper motor. This mimics the "Interlock" safety systems used in real Dutch infrastructure to prevent the bridge from closing on a vessel.
- **Smart Detection:** The use of dual ultrasonic sensors and an under-bridge clearance sensor ensures 360-degree coverage, preventing the common "stuck in the middle" hazard for unpowered or slow-moving boats.

# Sources
1. Ministerie van Infrastructuur en Waterstaat. (2025). Organisation of public transport. Government.nl.
2. Bochen, N. (2024). Public transportation in the Netherlands – What you need to know. Adams Multilingual Recruitment.