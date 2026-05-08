# Raspberry PI Deployment - Design

- **Written by:** Gavin Tjin, software engineer
- **Date:** 07-05-2026
- **Classifications:** Public
- **Version:** 2.1
- **Target audience:** Backend and embedded engineers
- **Keywords:** ERD, Database design, Smart City, IoT, NestJS
- **Client:** Gerald Stap (mayor)
- **Company:** Smart Heaven

# Table of contents

1. Introduction
2. Hardware type design
    - 2.1 Introduction
    - 2.2 Purpose of hardware categorisation
    - 2.3 Design considerations
    - 2.4 Limitations
    - 2.5 Partial conclusion
3. Device design
    - 3.1 Introduction
    - 3.2 Device identification and management
    - 3.3 Authentication design
    - 3.4 Design considerations
    - 3.5 Partial conclusion
4. Device state design
    - 4.1 Introduction
    - 4.2 Separation of metadata and runtime state
    - 4.3 Flexible state structure
    - 4.4 Limitations
    - 4.5 Partial conclusion
5. Log design
    - 5.1 Introduction
    - 5.2 Event logging structure
    - 5.3 Log levels and event types
    - 5.4 Limitations
    - 5.5 Partial conclusion
6. Relationship design
    - 6.1 Introduction
    - 6.2 Hardware type and device relationship
    - 6.3 Device and log relationship
    - 6.4 Device and device state relationship
    - 6.5 Partial conclusion
7. Security considerations
    - 7.1 Introduction
    - 7.2 Authentication design
    - 7.3 Payload validation
    - 7.4 Partial conclusion
8. Conclusion
9. Entity Relationship Diagram (ERD)
10. Recommendations
11. References

# 1. Introduction

This document describes the design decisions behind the Entity Relationship Diagram (ERD) used for the Smart Heaven
Smart City platform.

The platform is intended to process and store information from embedded devices such as railway barriers, traffic
lights, and parking sensors. Because the system is intended to run on a NestJS backend deployed on a Raspberry Pi edge
device, the database design must remain lightweight, scalable, and easy to maintain.

This document is aimed at backend and embedded engineers responsible for developing and integrating smart city devices
with the backend platform.

The following main question is central within this design research:

**Why is the chosen database structure the most suitable design for storing Smart City devices, device information,
device states, historical logs, and their relationships in a scalable and maintainable way?**

To answer this question, the following subquestions are defined:

- Why should different types of Smart City devices be categorised using a dedicated hardware type entity?
- Why should device identification and authentication be handled at the device level rather than within other entities?
- Why should runtime device state information be stored separately from static device metadata?
- Why should logs and historical events be stored in a dedicated entity rather than within the device or state entities?
- Why are the chosen relationships between hardware types, devices, device states, and logs the most suitable design for
  this platform?
- Why should security be enforced at the database design level rather than solely at the application level?

This document first explores the hardware categorisation structure, followed by the design of devices, states, logs,
entity relationships, and security considerations.

# 2. Hardware type design

## 2.1 Introduction

This chapter explains the design decisions behind the `HARDWARE_TYPE` entity and why hardware categorisation is
necessary within the Smart City platform.

## 2.2 Purpose of hardware categorisation

The Smart Heaven platform must support multiple types of embedded devices, such as railway barriers, traffic lights,
and parking sensors. Because new hardware types may be added in the future, a generic categorisation structure is
required.

Without a separate hardware type entity, hardware-specific information would need to be duplicated across every
individual device record. This would make the database harder to maintain and scale, because any change to a hardware
category would require updates across all related device records.

## 2.3 Design considerations

The `HARDWARE_TYPE` entity contains only generic information shared across similar devices.

### Fields

- `key` — Used internally by the backend as a unique system identifier. Keeping a separate internal key ensures that
  display names can change without affecting backend logic.

- `name` — Human-readable name intended for dashboards or management interfaces. Separating this from the internal key
  allows the display name to be updated without breaking communication between services.

This separation between internal identifiers and display names improves maintainability and flexibility.

## 2.4 Limitations

The `HARDWARE_TYPE` entity only stores generic classification information. Hardware-specific behaviour (e.g. OPEN, CLOSED, etc) is intentionally
not stored in this entity because different devices may require different runtime states and configurations. Storing
hardware-specific logic here would reduce flexibility and make the design less scalable.

## 2.5 Partial conclusion

A dedicated `HARDWARE_TYPE` entity is the most suitable design choice because it avoids duplication of hardware
category information across devices and allows new hardware categories to be introduced without changing the database
structure.

The entity intentionally stores only generic classification information rather than hardware-specific behaviour,
because different device types may require different runtime states and configurations. Separating these responsibilities
keeps the platform flexible, maintainable, and scalable as the Smart Heaven project expands.

# 3. Device design

## 3.1 Introduction

This chapter explains the design decisions behind the `DEVICE` entity and how physical IoT devices are represented
within the system.

## 3.2 Device identification and management

The `DEVICE` entity represents a physical embedded device connected to the platform. Each device requires a unique
identifier so that embedded systems can communicate with the backend consistently.

### Important fields

- `code` — A unique identifier used by embedded devices when communicating with the API (example: `TL-01-04`). A
  dedicated code field is chosen over using the internal database `id` because it allows human-readable and
  hardware-consistent identification without exposing internal identifiers.

- `status` — Represents the operational state of the device itself (`ONLINE`, `OFFLINE`, `MAINTENANCE`, `ERROR`). This
  is stored at the device level because it reflects the physical availability of the device, not its functional
  behaviour, which is tracked separately in `DEVICE_STATE`.

- `active` — Allows devices to be disabled without removing historical data. This avoids data loss when a device is
  decommissioned and supports historical analysis.

## 3.3 Authentication design

Because embedded devices communicate directly with the API, authentication must be handled at the device level. The
`api_key_hash` field stores a hashed API key rather than a plaintext credential.

This design was chosen because storing raw credentials in the database creates a serious security risk if the database
is ever compromised. Hashing ensures that even if the database is accessed without authorisation, credentials cannot
be directly reused.

Storing the authentication information within the `DEVICE` entity itself — rather than in a separate authentication
table — was chosen to keep the design simple and to avoid unnecessary joins for a system operating on a resource-limited
Raspberry Pi edge device.

## 3.4 Design considerations

The `DEVICE` entity stores only metadata and operational information related to the physical device itself. Frequently
changing runtime information, such as traffic light states or railway barrier positions, is intentionally stored
separately within the `DEVICE_STATE` entity. Storing runtime data within the `DEVICE` entity would cause frequent
updates to the same record, increasing database load and making device management data less stable.

## 3.5 Partial conclusion

Handling device identification and authentication at the device level is the most suitable design because it keeps
communication between embedded devices and the backend simple and secure, without requiring additional entities or
complex joins. Separating metadata from runtime information prevents unnecessary updates and keeps the device record
stable.

# 4. Device state design

## 4.1 Introduction

This chapter explains how runtime device information is stored and why the `DEVICE_STATE` entity is separated from the
`DEVICE` entity.

## 4.2 Separation of metadata and runtime state

Embedded devices continuously change behaviour during operation, for example a traffic light switching between RED and
GREEN, or a parking sensor changing between OCCUPIED and AVAILABLE. Because this information changes frequently,
storing it within the `DEVICE` entity would cause constant updates to static metadata records, increasing database load
and making the design harder to maintain.

By separating runtime state into its own entity, updates to device state do not affect device metadata, and the
`DEVICE` entity remains stable.

## 4.3 Flexible state structure

Different hardware types require different runtime states, such as `OPEN` for a railway barrier or `GREEN` for a
traffic light. Defining a fixed set of states at the database level would require schema changes every time a new
hardware type is introduced.

To avoid this, the `state` field is intentionally kept generic, allowing each device type to use its own relevant
values. Additionally, the `data` JSON field allows hardware-specific properties to be stored dynamically without
modifying the schema.

Example:

```json
{
  "duration": 30,
  "sensorValue": 82
}
```

## 4.4 Limitations

Using a generic JSON structure for the `data` field reduces strict database-level validation, because the structure of
this field can differ between devices. This means validation must be handled within the backend application itself
rather than enforced by the database schema.

## 4.5 Partial conclusion

Storing runtime state separately from device metadata is the most suitable design because it prevents frequent updates
to static records and keeps the database structure stable. The use of a generic state field and JSON payloads allows
the platform to support multiple hardware types without requiring frequent schema changes.

# 5. Log design

## 5.1 Introduction

This chapter explains how historical events and system messages are stored within the platform and why a dedicated log
entity is necessary.

## 5.2 Event logging structure

The `LOG` entity stores historical events generated by embedded devices, such as state changes, sensor failures,
heartbeat events, and startup events. Storing these events within the `DEVICE` or `DEVICE_STATE` entities would cause
these tables to grow rapidly and would mix operational data with historical records, making both harder to query and
maintain.

A dedicated `LOG` entity keeps historical data separate, so that monitoring and debugging operations do not affect
device management performance.

## 5.3 Log levels and event types

The `level` field represents the severity of the event (`INFO`, `WARNING`, `ERROR`). Separating severity from the
event type allows the backend to filter logs by urgency without needing to parse the event description.

The `event_type` field categorises the type of event (`STATE_CHANGED`, `SENSOR_ERROR`, `DEVICE_STARTED`,
`HEARTBEAT`). This makes it possible to filter and analyse specific categories of events independently.

Additional details are stored in the `payload` JSON field. For example:

```json
{
  "previousState": "RED",
  "newState": "GREEN"
}
```

## 5.4 Limitations

Similar to the `data` field in `DEVICE_STATE`, the `payload` JSON field in `LOG` reduces strict database-level
validation. The structure of the payload can differ between event types, so validation must be enforced within the
backend application rather than at the database level.

## 5.5 Partial conclusion

A dedicated `LOG` entity is the most suitable design because it separates historical event data from operational device
records, preventing log growth from affecting device management performance. The use of structured level and event type
fields supports efficient filtering, while JSON payloads provide the flexibility needed to store event-specific
details.

# 6. Relationship design

## 6.1 Introduction

This chapter explains the relationships between the entities within the ERD and the reasoning behind these design
choices.

## 6.2 Hardware type and device relationship

The relationship between `HARDWARE_TYPE` and `DEVICE` is one-to-many. One hardware type can contain multiple devices,
but each device belongs to exactly one hardware type. This design avoids duplication of hardware category information
and ensures that changes to a hardware category automatically apply to all associated devices.

## 6.3 Device and log relationship

The relationship between `DEVICE` and `LOG` is one-to-many. A single device can generate many log entries over time,
but each log entry belongs to exactly one device. This structure was chosen because logs are device-specific and need
to be traceable back to the source device for debugging and historical analysis.

## 6.4 Device and device state relationship

The relationship between `DEVICE` and `DEVICE_STATE` is one-to-zero-or-one. A device may not yet have a state if it
has never reported one, so a strict one-to-one relationship would be incorrect. The foreign key is stored in
`DEVICE_STATE` rather than in `DEVICE` because the state depends on the existence of the device, not the other way
around. A uniqueness constraint on `device_id` ensures that each device has at most one active runtime state record.

This design also allows future scalability if historical state tracking is introduced, as the uniqueness constraint
could be relaxed to support multiple state records per device over time.

## 6.5 Partial conclusion

The chosen relationships are the most suitable design because they reflect the actual dependencies between entities
while avoiding unnecessary complexity. Storing foreign keys in dependent entities keeps the design consistent and
allows each entity to be extended independently in the future.

# 7. Security considerations

## 7.1 Introduction

This chapter explains why security measures are embedded within the database design itself, rather than being handled
solely at the application level.

## 7.2 Authentication design

Embedded devices communicate directly with the backend API, which means that any device could theoretically send
malicious or incorrect data if authentication is not enforced. Handling authentication only at the application level
creates a risk that design changes or bugs could accidentally bypass security checks.

By storing a hashed API key within the `DEVICE` entity, authentication is tied to the data model itself. The backend
validates requests by matching the `code` field and verifying the hashed API key before processing any incoming
payload. This ensures that even if application logic changes, the requirement for a valid device credential remains
part of the core data structure.

## 7.3 Payload validation

Because the `data` and `payload` fields use flexible JSON structures, strict validation cannot be enforced at the
database level. The backend must therefore validate all incoming payloads to ensure they conform to the expected
structure for each device type. This is a deliberate trade-off between flexibility and strictness.

Sensitive credentials such as API keys must never be stored in plaintext within the database. Hashing ensures that
compromised database access does not directly expose usable credentials.

## 7.4 Partial conclusion

Embedding authentication information within the database design is the most suitable approach because it ensures that
security requirements are part of the data model and cannot be bypassed by application-level changes. Combining this
with backend payload validation provides a layered security approach suited to a smart city environment.

# 8. Conclusion

This design research examined why the chosen database structure is the most suitable design for storing Smart City
devices, device information, device states, historical logs, and their relationships in a scalable and maintainable
way.

From the first subquestion, it can be concluded that a dedicated `HARDWARE_TYPE` entity is necessary to avoid
duplication and to support future hardware expansions without requiring schema changes.

The second subquestion showed that device identification and authentication must be handled at the device level to keep
communication simple and secure, while separating static metadata from frequently changing runtime data.

The third subquestion demonstrated that storing runtime state separately from device metadata is necessary to prevent
frequent updates to stable records and to support multiple hardware types through flexible state structures.

The fourth subquestion showed that a dedicated `LOG` entity is required to prevent log growth from affecting device
management performance and to support structured filtering of events.

The fifth subquestion demonstrated that the chosen relationships correctly reflect dependencies between entities while
allowing independent extensibility.

The sixth subquestion showed that embedding authentication within the data model ensures that security requirements
cannot be bypassed by application-level changes.

**Based on these findings, the main research question can be answered as follows:**

The chosen database structure is the most suitable design because it separates hardware categories, physical devices,
runtime states, and logs into dedicated entities, each with a clear responsibility. The use of flexible JSON payloads,
generic state fields, and hashed credentials allows the platform to remain scalable, maintainable, and secure as the
Smart Heaven platform expands.

# 9. Entity Relationship Diagram (ERD)

The following ERD represents the final database structure based on the design decisions discussed throughout this
document. It functions as the visual conclusion of the design research by combining the chosen entities, fields, and
relationships into one complete overview.

The diagram visualises how hardware types, devices, runtime states, and logs are connected within the Smart Heaven
platform.

```mermaid
erDiagram
    HARDWARE_TYPE {
        int id PK
        string key "RAILWAY_BARRIER | TRAFFIC_LIGHT | PARKING_SPOT"
        string name "Traffic Light"
        datetime created_at
        datetime updated_at
    }

    DEVICE {
        int id PK
        string name "Traffic light east"
        string code UK "TL 01-04"
        string description "Main intersection traffic light"
        int hardware_type_id FK
        string location_name "Main street intersection"
        string status "ONLINE | OFFLINE | MAINTENANCE | ERROR"
        boolean active "true"
        string api_key_hash "hashed_api_key_value"
        datetime last_seen_at
        datetime installed_at
        datetime created_at
        datetime updated_at
    }

    DEVICE_STATE {
        int id PK
        int device_id FK
        string state "Example: OPEN | GREEN | RED | OCCUPIED (device specific)"
        string status_message "Traffic flowing normally"
        json data "{ duration: 30 }"
        datetime created_at
        datetime updated_at
    }

    LOG {
        int id PK
        int device_id FK
        string level "INFO | WARNING | ERROR"
        string event_type "STATE_CHANGED | SENSOR_ERROR | DEVICE_STARTED | HEARTBEAT"
        string message "Traffic light switched from RED to GREEN"
        json payload "{ previousState: 'RED', newState: 'GREEN' }"
        datetime created_at
    }

    HARDWARE_TYPE ||--o{ DEVICE: contains
    DEVICE ||--o{ LOG: writes
    DEVICE ||--o| DEVICE_STATE: current_state
```

# 10. Recommendations

Based on the identified design considerations and limitations, the following recommendations are made:

- Use generic entities and flexible state structures, because Smart City platforms often expand with new hardware
  types, and flexible designs reduce the need for frequent database redesigns.

- Separate static device metadata from runtime state information, because runtime data changes frequently and should
  not continuously update device management data.

- Use JSON fields carefully, because although they improve flexibility, they reduce strict database-level validation.
  Validation should therefore be implemented within the backend application.

- Store API keys as hashed values only, because embedded devices communicate directly with the backend and plaintext
  credentials create unnecessary security risks.

- Keep logging structures separate from operational device data, because logs can grow rapidly and should not impact
  the performance of device management operations.

- Consider future historical state tracking, because Smart City platforms may later require analytics or auditing of
  previous device states over time.

- Design the system with scalability in mind, because additional devices and hardware categories will likely be added
  as the Smart Heaven platform expands.

# 11. References