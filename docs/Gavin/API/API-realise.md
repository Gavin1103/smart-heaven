# API - Realise

- **Written by:** Gavin Tjin, software engineer
- **Date:** 01-06-2026
- **Classifications:** Public
- **Version:** 1.0
- **Target audience:** Backend engineers
- **Keywords:** NestJS, Prisma, PostgreSQL, JWT, API key, Docker, telemetry, Smart City
- **Client:** Gerald Stap (mayor)
- **Company:** Smart Heaven

# Table of contents

1. Introduction
2. Data collection from embedded devices
    - 2.1 Introduction
    - 2.2 Requirement
    - 2.3 Implementation
    - 2.4 Verification
    - 2.5 Partial conclusion
3. Authentication and authorization
    - 3.1 Introduction
    - 3.2 Requirement
    - 3.3 Implementation
    - 3.4 Verification
    - 3.5 Partial conclusion
4. Structured data storage with metadata
    - 4.1 Introduction
    - 4.2 Requirement
    - 4.3 Implementation
    - 4.4 Verification
    - 4.5 Partial conclusion
5. Docker deployment
    - 5.1 Introduction
    - 5.2 Requirement
    - 5.3 Implementation
    - 5.4 Verification
    - 5.5 Partial conclusion
6. Unrealised requirements
    - 6.1 Introduction
    - 6.2 Hub override control
    - 6.3 Code conventions documentation
    - 6.4 Partial conclusion
7. Conclusion
8. Recommendations
9. References

---

# 1. Introduction

This document describes the realisation of the Smart Heaven backend API and demonstrates that the implementation
satisfies the requirements defined in the API requirements document.

The Smart Heaven project is a model smart city containing embedded devices such as railway barriers, traffic lights,
and parking sensors. These devices continuously send telemetry data to a central backend, which stores it, monitors
device health, and exposes it to a web dashboard.

The following main question is central to this document:

**How was the Smart Heaven backend API realised, and does the implementation satisfy the defined requirements?**

To answer this question, the following subquestions are defined:

1. How was data collection from embedded devices implemented, and does it receive and store telemetry correctly?
2. How was authentication and authorization implemented for both users and embedded devices?
3. How was the data stored with proper metadata (timestamp, device, location), and can it be used for future
   analysis?
4. How were all backend services deployed using Docker?
5. Which requirements have not yet been realised, and what still needs to be built?

---

# 2. Data collection from embedded devices

## 2.1 Introduction

This chapter examines how the telemetry endpoint was implemented and demonstrates that the backend correctly receives
and processes data from embedded Smart City devices.

## 2.2 Requirement

The requirement states that the back-end is the brains of the project and that all data is collected from hubs which
have sensors and actuators. Every telemetry event must update the device shadow, create a log entry, and update the
device's `lastSeenAt` timestamp — all atomically.

## 2.3 Implementation

The telemetry endpoint is a single `POST /telemetry` route. Any embedded device can call this route using an API key
in the `X-Api-Key` header. The payload is validated using a DTO with required fields:

```typescript
// apps/api/src/modules/telemetry/dto/create-telemetry.dto.ts
export class CreateTelemetryDto {
    deviceCode: string;  // e.g. "bridge-01"
    eventType: string;   // e.g. "HEARTBEAT", "BRIDGE_OPENED"
    state: string;       // current functional state
    level: LogLevel;     // INFO | WARNING | ERROR
    message: string;
    data?: object;       // optional sensor snapshot
}
```

All three database writes happen inside a single Prisma transaction so that no partial state can occur:

```typescript
// apps/api/src/modules/telemetry/telemetry.repository.ts
await this.prisma.$transaction(async (tx) => {
    await tx.deviceState.upsert({ ... });   // update device shadow
    await tx.log.create({ ... });           // append log entry
    await tx.device.update({                // mark device active
        where: { id: device.id },
        data: { lastSeenAt: new Date(), status: 'ONLINE' },
    });
});
```

## 2.4 Verification

A telemetry POST from a railway barrier device:

```http
POST /telemetry
X-Api-Key: bridge-01.<secret>
Content-Type: application/json

{
  "deviceCode": "bridge-01",
  "eventType": "BRIDGE_OPENED",
  "state": "Open",
  "level": "INFO",
  "message": "Bridge opened successfully",
  "data": { "uptimeMs": 84000, "rssi": -62 }
}
```

After this request, the database contains the updated device shadow in `device_states`, a new log entry in `logs`,
and an updated `lastSeenAt` and `status: ONLINE` on the device record.

## 2.5 Partial conclusion

Subquestion 1 — *How was data collection from embedded devices implemented, and does it receive and store telemetry
correctly?*

The `POST /telemetry` endpoint receives push-based events from embedded devices and processes them in a single
Prisma transaction that atomically updates the device shadow, appends a log entry, and sets `lastSeenAt`. This
satisfies the requirement that the back-end collects all data from hubs and their sensors.

---

# 3. Authentication and authorization

## 3.1 Introduction

This chapter examines how authentication and authorization were implemented for both human users and embedded
devices.

## 3.2 Requirement

The requirement states that admin users must be able to manage devices, users, and hardware types, while embedded
devices must be able to push telemetry securely. Both groups must be authenticated but use different mechanisms,
since embedded devices cannot perform a user login.

## 3.3 Implementation

Two authentication mechanisms are implemented side by side.

**JWT for users:** After login via `POST /auth/login`, the API returns a signed JWT token. Every subsequent
request from the dashboard includes this token in the `Authorization: Bearer <token>` header. The JWT payload
contains the user's id, email, and role (`ADMIN` or `USER`). Role-based access is enforced by `RolesGuard`
combined with the `@Roles()` decorator on admin-only endpoints.

**API keys for devices:** An admin generates an API key for a device via `POST /devices/:id/api-key`. The raw key
is returned only once and is stored as a bcrypt hash in the database. On every request, the device sends the key
in the `X-Api-Key` header using the format `{deviceCode}.{randomHex}`. The `JwtOrApiKeyGuard` accepts either
authentication method on endpoints that both users and devices need to reach (telemetry, device state).

Rate limiting is applied per IP address using `ThrottlerGuard`: 10 requests per 60 seconds globally, and 3
requests per 60 seconds on the login endpoint specifically. Devices sharing the same outgoing IP (e.g. behind
a NAT or gateway) share the same rate limit bucket.

## 3.4 Verification

An admin creates a device and generates an API key:

```http
POST /devices/1/api-key
Authorization: Bearer <admin-jwt>

→ { "apiKey": "bridge-01.a3f8c2e1d..." }
```

The device then uses this key to push telemetry:

```http
POST /telemetry
X-Api-Key: bridge-01.a3f8c2e1d...
```

A non-admin user attempting to create a device receives `403 Forbidden`. An unauthenticated request receives
`401 Unauthorized`.

## 3.5 Partial conclusion

Subquestion 2 — *How was authentication and authorization implemented for both users and embedded devices?*

JWT-based authentication handles user sessions with role-based access control. API key authentication handles
embedded devices that cannot perform a user login. Both mechanisms are supported on endpoints used by both
groups. Rate limiting is applied per IP to prevent abuse. This satisfies the authentication and authorization
requirements.

---

# 4. Structured data storage with metadata

## 4.1 Introduction

This chapter examines how the data from devices is stored and whether it is normalized and includes relevant
metadata for future analysis.

## 4.2 Requirement

The requirement states that the data of the city must be stored so it can be used for future analysis, and that
the data structure must be normalized and saved with relevant metadata including date/time, device, and location.

## 4.3 Implementation

The database contains five normalized models in PostgreSQL via Prisma ORM.

The `Log` model stores every event with structured metadata:

```prisma
// apps/api/prisma/models/log.prisma
model Log {
    id        Int      @id @default(autoincrement())
    deviceId  Int                         // links to the device
    level     LogLevel @default(INFO)     // INFO | WARNING | ERROR
    eventType String                      // e.g. HEARTBEAT, BRIDGE_OPENED
    message   String
    payload   Json?                       // sensor snapshot at event time
    createdAt DateTime @default(now())    // timestamp of the event

    @@index([deviceId])
    @@index([eventType])
    @@index([level])
    @@index([createdAt])
}
```

The `Device` model stores location metadata per device:

```prisma
model Device {
    id           Int      @id @default(autoincrement())
    name         String
    code         String   @unique
    locationName String?                  // physical location of the device
    hardwareTypeId Int                    // type of hardware (e.g. RAILWAY_BARRIER)
    lastSeenAt   DateTime?               // last telemetry timestamp
    installedAt  DateTime?               // installation date
    createdAt    DateTime @default(now())
    updatedAt    DateTime @updatedAt
}
```

Every log entry is therefore linked to a device, which in turn has a location, hardware type, and timestamps.
This allows future analysis queries such as "show all ERROR events from parking sensors in zone A between
date X and date Y".

The `GET /logs` endpoint supports paginated queries filtered by `deviceId`, and results are ordered by
`createdAt` descending so the most recent events are always returned first.

## 4.4 Verification

A log query returns entries with full metadata:

```json
{
  "id": 11,
  "deviceId": 1,
  "level": "INFO",
  "eventType": "HEARTBEAT",
  "message": "Heartbeat",
  "payload": { "uptimeMs": 125400, "rssi": -58 },
  "createdAt": "2026-05-28T09:59:52.000Z"
}
```

The device linked to `deviceId: 1` contains `locationName`, `hardwareTypeId`, and `installedAt`, providing
the full context needed for analysis.

## 4.5 Partial conclusion

Subquestion 3 — *How was the data stored with proper metadata, and can it be used for future analysis?*

The data is stored in a normalized PostgreSQL database with separate tables for devices, hardware types, logs,
and device state. Every log entry includes a timestamp, device reference, log level, event type, and optional
sensor payload. Device records include location name and hardware type. Database indexes on `deviceId`, `level`,
`eventType`, and `createdAt` make analysis queries efficient. This satisfies the requirement for normalized data
storage with relevant metadata.

---

# 5. Docker deployment

## 5.1 Introduction

This chapter examines how all backend services were deployed using Docker and whether the deployment satisfies
the requirement that all services run in Docker.

## 5.2 Requirement

The requirement states that all services of the back-end must run in Docker.

## 5.3 Implementation

Two Docker Compose configurations are provided.

**Production (`docker-compose.yaml`)** runs three services: a PostgreSQL 16 database, the NestJS API, and the
Vue.js web frontend. The services depend on each other in order: `db → api → web`. A named volume `pgdata`
persists the database across container restarts. All configuration is passed via environment variables from a
`.env` file.

**Development (`docker-compose.dev.yaml`)** runs only the PostgreSQL database, so the API and web can run
locally with hot reload while still using a containerized database.

Both the API and web application have their own `Dockerfile`. The API Dockerfile builds the NestJS application
and starts the production server. The web Dockerfile builds the Vue.js application with Vite and serves it.

The API is deployed to Railway, where it runs as a Docker container. The production URL is:

**`https://smart-heaven-production.up.railway.app`**

## 5.4 Verification

Starting the full stack locally:

```bash
docker compose up
```

All three services start in the correct order. The API is accessible at `http://localhost:3000` and the web
frontend at `http://localhost:80`. The API connects to the PostgreSQL container via the internal Docker network.

## 5.5 Partial conclusion

Subquestion 4 — *How were all backend services deployed using Docker?*

All backend services — the PostgreSQL database, the NestJS API, and the Vue.js web frontend — run in Docker
containers defined by `docker-compose.yaml`. A separate development configuration runs only the database
container for local development. This satisfies the requirement that all services run in Docker.

---

# 6. Unrealised requirements

## 6.1 Introduction

Not all requirements defined in the API requirements document have been realised. This chapter describes what
is still missing and needs to be built.

## 6.2 Hub override control

The requirement states that from the back-end it should be possible to override decisions of individual hubs —
for example, turning all traffic lights on a specific road to red to make room for an emergency vehicle.

This requirement has **not been implemented**. The current API can read and write device state, but there is no
command or control mechanism that allows the backend to proactively push instructions to an embedded device.
The current architecture is push-only from the device side: devices send telemetry to the API, but the API
cannot instruct a device to change its behaviour in real time.

Implementing this would require one of the following approaches:

- **Polling by the device:** the device periodically calls a `GET /device-state/:id` endpoint to check for a
  pending command, and acts on it. This is the simplest extension and fits the existing architecture.
- **MQTT broker:** the backend publishes a command to an MQTT topic that the device is subscribed to. This
  provides near-instant delivery without polling.

Until this is built, override control from the backend dashboard is not possible.

## 6.3 Code conventions documentation

The requirement states that the city has its own code conventions documented for the back-end application.

The conventions were established together with the other backend developer before development started and are
documented in `API-code-conventions.md`. They cover the module architecture, file naming, TypeScript and
Prettier rules, controller and DTO conventions, the response envelope, and guard usage.

## 6.4 Partial conclusion

Subquestion 5 — *Which requirements have not yet been realised, and what still needs to be built?*

One requirement remains unrealised. Hub override control — the ability for the backend to push instructions to
individual embedded devices — does not exist yet. The current architecture only supports inbound telemetry from
devices. Code conventions were established before development and are documented in `API-code-conventions.md`,
satisfying that requirement.

---

# 7. Conclusion

This realisation aimed to answer how the Smart Heaven backend API was realised and whether it satisfies the
defined requirements.

From subquestion 1, it can be concluded that the `POST /telemetry` endpoint correctly collects data from
embedded devices and atomically stores the telemetry event, updates the device shadow, and records `lastSeenAt`
in a single database transaction.

Subquestion 2 showed that authentication was implemented for both users (JWT with role-based access) and
embedded devices (bcrypt-hashed API keys via the `X-Api-Key` header). Rate limiting is applied per IP address.

Subquestion 3 demonstrated that data is stored in a normalized PostgreSQL database with structured metadata
per log entry, including timestamp, device reference, level, event type, and optional sensor payload. Location
and hardware type metadata are stored on the device record.

Subquestion 4 showed that all services — the database, API, and web frontend — run in Docker containers and
can be started with a single `docker compose up` command.

Subquestion 5 identified one unrealised requirement: hub override control is not yet implemented. Code
conventions were established before development together with the other backend developer and are documented
in `API-code-conventions.md`.

**Based on these findings, the main question can be answered as follows:**
The Smart Heaven backend API was realised using NestJS, Prisma, and PostgreSQL in a modular layered
architecture, deployed using Docker. The core requirements for data collection, authentication, structured
storage, Docker deployment, and code conventions are satisfied. Hub override control — the ability to push
commands to embedded devices from the backend — has not been implemented and remains to be built.

---

# 8. Recommendations

Based on the realisation, the following recommendations are made:

- Implement hub override control using a polling mechanism on the device side, where the device calls
  `GET /device-state/:id` at a fixed interval and checks for a pending command flag. This requires no new
  infrastructure and fits the existing architecture.

- Add a dedicated `commands` table or `pendingCommand` field to the `DeviceState` model to store the override
  instruction, so that the device can read and acknowledge it.

- Consider replacing polling with an MQTT broker for time-critical overrides such as emergency vehicle routing,
  since polling introduces a delay equal to the polling interval.

- Remove the global rate limit from the telemetry endpoint using `@SkipThrottle()`, because a fleet of five
  devices each sending a heartbeat every 30 seconds already reaches the current limit of 10 requests per
  60 seconds per IP.

---

# 9. References

- NestJS. (n.d.). Guards. NestJS Documentation. Retrieved June 1, 2026,
  from https://docs.nestjs.com/guards

- NestJS. (n.d.). Task scheduling. NestJS Documentation. Retrieved June 1, 2026,
  from https://docs.nestjs.com/techniques/task-scheduling

- Prisma. (n.d.). Transactions and batch queries. Prisma Documentation. Retrieved June 1, 2026,
  from https://www.prisma.io/docs/orm/prisma-client/queries/transactions

- Railway. (2026). Railway Documentation. Retrieved June 1, 2026,
  from https://docs.railway.com/

- Docker Inc. (2025). Docker Documentation. Retrieved June 1, 2026,
  from https://docs.docker.com/
