# API - Realise

- **Written by:** Gavin Tjin, software engineer
- **Date:** 01-06-2026
- **Classifications:** Public
- **Version:** 1.1
- **Target audience:** Backend engineers
- **Keywords:** NestJS, Prisma, PostgreSQL, JWT, API key, Docker, telemetry, Smart City
- **Client:** Gerald Stap (mayor)
- **Company:** Smart Heaven

# Table of contents

1. Introduction
2. Data collection from embedded devices
    - 2.1 Introduction
    - 2.2 Requirements
    - 2.3 Implementation
    - 2.4 Verification
    - 2.5 Partial conclusion
3. Authentication and authorization
    - 3.1 Introduction
    - 3.2 Requirements
    - 3.3 Implementation
    - 3.4 Verification
    - 3.5 Partial conclusion
4. Structured data storage with metadata
    - 4.1 Introduction
    - 4.2 Requirements
    - 4.3 Implementation
    - 4.4 Verification
    - 4.5 Partial conclusion
5. Docker deployment
    - 5.1 Introduction
    - 5.2 Requirements
    - 5.3 Implementation
    - 5.4 Verification
    - 5.5 Partial conclusion
6. Unrealised requirements
    - 6.1 Introduction
    - 6.2 Hub override control
    - 6.3 Monitoring event logging
    - 6.4 Code conventions documentation
    - 6.5 Partial conclusion
7. Requirements status overview
8. Conclusion
9. Recommendations
10. References
11. Appendix A: Requirements

---

# 1. Introduction

This document describes the realisation of the Smart Heaven backend API and demonstrates that the implementation
satisfies the requirements defined in the API requirements document (see Appendix A).

The Smart Heaven project is a model smart city containing embedded devices such as railway barriers, traffic lights,
and parking sensors. These devices continuously send telemetry data to a central backend, which stores it, monitors
device health, and exposes it to a web dashboard.

All requirements are listed in Appendix A with unique codes (for example [REQ-GEN-01]) and their validated status.
Throughout this document, each requirement is referenced by its code in the relevant section. Chapter 7 provides a
summary table of all categories. The appendix contains the full list.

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

## 2.2 Requirements

This chapter addresses the following requirements:

| Code | Requirement | Status |
|------|-------------|--------|
| [REQ-GEN-01] | Back-end collects all data from hubs with sensors and actuators | ✓ |
| [REQ-EP-18] | `POST /telemetry` (JWT or API key) → 204 | ✓ |
| [REQ-EP-18a] | Telemetry upserts device state | ✓ |
| [REQ-EP-18b] | Telemetry creates a log entry | ✓ |
| [REQ-EP-18c] | Telemetry updates device `lastSeenAt` | ✓ |
| [REQ-EP-18d] | Telemetry sets device status to ONLINE | ✓ |

## 2.3 Implementation

The telemetry endpoint is a single `POST /telemetry` route ([REQ-EP-18]). Any embedded device can call this route
using an API key in the `X-Api-Key` header. The payload is validated using a DTO with required fields:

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

All three database writes happen inside a single Prisma transaction so that no partial state can occur
([REQ-EP-18a], [REQ-EP-18b], [REQ-EP-18c], [REQ-EP-18d]):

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

To answer subquestion 1 — *how was data collection from embedded devices implemented, and does it receive and
store telemetry correctly?* — this can be answered by looking at the `POST /telemetry` endpoint ([REQ-EP-18]).
Each embedded device initiates contact with the API using an API key in the `X-Api-Key` header. The incoming
payload is validated by a DTO that enforces all required fields, and then processed entirely within a single
Prisma transaction. Using a transaction guarantees that the device shadow is updated ([REQ-EP-18a]), a log entry
is created ([REQ-EP-18b]), and the device `lastSeenAt` timestamp and `status` are refreshed ([REQ-EP-18c],
[REQ-EP-18d]) atomically — if any of the three writes fails, none of them are committed. Verification via HTTP
confirmed that after a successful POST, all three changes are reflected in the database simultaneously. Because
every hub and sensor in the Smart City sends its events through this single endpoint, the API serves as the
central data collection point described in [REQ-GEN-01].

---

# 3. Authentication and authorization

## 3.1 Introduction

This chapter examines how authentication and authorization were implemented for both human users and embedded
devices.

## 3.2 Requirements

This chapter addresses the following requirements:

| Code | Requirement | Status |
|------|-------------|--------|
| [REQ-AUTH-01] | JWT tokens sent via `Authorization: Bearer <token>` header | ✓ |
| [REQ-AUTH-02] | JWT payload contains sub (user id), email, role | ✓ |
| [REQ-AUTH-03] | `JWT_SECRET` is a required environment variable | ✓ |
| [REQ-AUTH-04] | Device API keys use header `X-Api-Key` with format `{deviceCode}.{randomHex}` | ✓ |
| [REQ-AUTH-05] | Device API keys are bcrypt-hashed (cost 10) before storage | ✓ |
| [REQ-AUTH-06] | API keys are device-specific and returned only once on generation | ✓ |
| [REQ-AUTH-07] | Rate limiting is per IP address | ✓ |
| [REQ-AUTH-08] | Global rate limit: 10 requests per 60 seconds per IP | ✓ |
| [REQ-AUTH-09] | Login endpoint rate limit: 3 requests per 60 seconds per IP | ✓ |
| [REQ-AUTH-10] | Devices sharing the same outgoing IP share the same rate limit bucket | ✓ |
| [REQ-AUTH-11] | All endpoints except `/auth/login`, `/health`, `GET /hardware-types` require JWT | ✓ |
| [REQ-AUTH-12] | Admin-only endpoints: create/delete users, devices, hardware types, API keys | ✓ |
| [REQ-AUTH-13] | Telemetry and device state accept either JWT or API key | ✓ |
| [REQ-AUTH-14] | CORS configured for production and development origins | ✓ |

## 3.3 Implementation

Two authentication mechanisms are implemented side by side ([REQ-AUTH-13]).

**JWT for users ([REQ-AUTH-01], [REQ-AUTH-02], [REQ-AUTH-03]):** After login via `POST /auth/login`, the API
returns a signed JWT token. Every subsequent request from the dashboard includes this token in the
`Authorization: Bearer <token>` header. The JWT payload contains the user's id, email, and role (`ADMIN` or
`USER`). Role-based access is enforced by `RolesGuard` combined with the `@Roles()` decorator on admin-only
endpoints ([REQ-AUTH-12]).

**API keys for devices ([REQ-AUTH-04], [REQ-AUTH-05], [REQ-AUTH-06]):** An admin generates an API key for a
device via `POST /devices/:id/api-key`. The raw key is returned only once and is stored as a bcrypt hash in the
database. On every request, the device sends the key in the `X-Api-Key` header using the format
`{deviceCode}.{randomHex}`. The `JwtOrApiKeyGuard` accepts either authentication method on endpoints that both
users and devices need to reach (telemetry, device state).

Rate limiting is applied per IP address using `ThrottlerGuard` ([REQ-AUTH-07], [REQ-AUTH-08], [REQ-AUTH-09],
[REQ-AUTH-10]): 10 requests per 60 seconds globally, and 3 requests per 60 seconds on the login endpoint
specifically. Devices sharing the same outgoing IP (e.g. behind a NAT or gateway) share the same rate limit
bucket.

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

To answer subquestion 2 — *how was authentication and authorization implemented for both users and embedded
devices?* — this can be answered by explaining that two distinct mechanisms were implemented, because human
users and embedded devices have fundamentally different capabilities. Users authenticate via JWT ([REQ-AUTH-01]),
obtained by posting their credentials to `POST /auth/login`. The signed token encodes the user's id, email,
and role ([REQ-AUTH-02]), and role-based access control using the `@Roles()` decorator restricts admin-only
operations such as creating devices and generating API keys to users with the ADMIN role ([REQ-AUTH-12]).
Embedded devices cannot perform a login flow, so they use bcrypt-hashed API keys ([REQ-AUTH-05]) sent via
the `X-Api-Key` header ([REQ-AUTH-04]). Keys are device-specific and only returned once at generation time
([REQ-AUTH-06]), after which only the bcrypt hash remains in the database. The `JwtOrApiKeyGuard` accepts
either mechanism on shared endpoints such as telemetry and device state ([REQ-AUTH-13]). Rate limiting is
scoped per IP address at 10 requests per 60 seconds globally and 3 requests per 60 seconds on the login
endpoint ([REQ-AUTH-07], [REQ-AUTH-08], [REQ-AUTH-09], [REQ-AUTH-10]), meaning devices behind a shared
gateway count toward the same bucket. All fourteen authentication and authorization requirements
[REQ-AUTH-01] through [REQ-AUTH-14] are fully satisfied.

---

# 4. Structured data storage with metadata

## 4.1 Introduction

This chapter examines how the data from devices is stored and whether it is normalized and includes relevant
metadata for future analysis.

## 4.2 Requirements

This chapter addresses the following requirements:

| Code | Requirement | Status |
|------|-------------|--------|
| [REQ-GEN-03] | Data stored for future analysis; normalized with metadata (date/time, device, location) | ✓ |
| [REQ-DB-01] | Users model with required fields and role | ✓ |
| [REQ-DB-02] | Devices model with location, hardware type, and timestamps | ✓ |
| [REQ-DB-03] | HardwareTypes model | ✓ |
| [REQ-DB-04] | DeviceState model — cascades on device delete | ✓ |
| [REQ-DB-05] | Logs model with level, eventType, payload — cascades on device delete | ✓ |
| [REQ-DB-06] | PostgreSQL 16 via Prisma ORM | ✓ |

## 4.3 Implementation

The database contains five normalized models in PostgreSQL via Prisma ORM ([REQ-DB-06]).

The `Log` model stores every event with structured metadata ([REQ-DB-05], [REQ-GEN-03]):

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

The `Device` model stores location metadata per device ([REQ-DB-02]):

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

To answer subquestion 3 — *how was the data stored with proper metadata, and can it be used for future
analysis?* — this can be answered by looking at the normalized PostgreSQL database ([REQ-DB-06]) built with
Prisma ORM, split across five models with clear responsibilities ([REQ-DB-01] through [REQ-DB-05]). The `Log` model
([REQ-DB-05]) captures every telemetry event with a timestamp, device reference, log level, event type,
human-readable message, and an optional JSON payload containing the full sensor snapshot at the time of the
event. The `Device` model ([REQ-DB-02]) carries the physical location name, a hardware type reference, and an
installation date, so every log entry can be enriched with the complete context of the device that produced it.
Four database indexes on `deviceId`, `level`, `eventType`, and `createdAt` ensure that analysis queries — such
as filtering all ERROR events from a specific hardware type within a date range — remain efficient even as the
dataset grows. Verification via the `GET /logs` endpoint confirmed that returned entries include all required
metadata fields. The stored data is therefore structured in a way that makes it directly usable for future
analysis, satisfying [REQ-GEN-03].

---

# 5. Docker deployment

## 5.1 Introduction

This chapter examines how all backend services were deployed using Docker and whether the deployment satisfies
the requirement that all services run in Docker.

## 5.2 Requirements

This chapter addresses the following requirements:

| Code | Requirement | Status |
|------|-------------|--------|
| [REQ-GEN-04] | All services of the back-end run in Docker | ✓ |
| [REQ-DEP-01] | Production: PostgreSQL + API + Web in Docker via `docker-compose.yaml` | ✓ |
| [REQ-DEP-02] | Development: PostgreSQL only via `docker-compose.dev.yaml` | ✓ |
| [REQ-DEP-03] | Required environment variables configured | ✓ |

## 5.3 Implementation

Two Docker Compose configurations are provided ([REQ-DEP-01], [REQ-DEP-02]).

**Production (`docker-compose.yaml`)** runs three services: a PostgreSQL 16 database, the NestJS API, and the
Vue.js web frontend. The services depend on each other in order: `db → api → web`. A named volume `pgdata`
persists the database across container restarts. All configuration is passed via environment variables from a
`.env` file ([REQ-DEP-03]).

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

To answer subquestion 4 — *how were all backend services deployed using Docker?* — this can be answered by
looking at the two Docker Compose files that define all services. The production
configuration (`docker-compose.yaml`) runs the PostgreSQL database, the NestJS API, and the Vue.js web
frontend as a coordinated stack with enforced startup order ([REQ-DEP-01]). The development configuration
(`docker-compose.dev.yaml`) runs only the database, so that the API and frontend can run locally with hot
reload while still connecting to a real PostgreSQL instance ([REQ-DEP-02]). Each service has its own
`Dockerfile`, and all runtime configuration — database credentials, JWT secret, ports, and CORS origins — is
supplied through environment variables from a `.env` file ([REQ-DEP-03]). Verification confirmed that the full
stack starts correctly with a single `docker compose up` command and that all services communicate over the
internal Docker network. In addition, the API is deployed to Railway as a production Docker container.
This means all back-end services run in Docker, which satisfies [REQ-GEN-04].

---

# 6. Unrealised requirements

## 6.1 Introduction

Not all requirements defined in the API requirements document have been realised. This chapter describes the two
requirements that remain open and clarifies the status of a third that was previously misclassified.

## 6.2 Hub override control

Requirement [REQ-GEN-02] states that from the back-end it should be possible to override decisions of individual
hubs — for example, turning all traffic lights on a specific road to red to make room for an emergency vehicle.

This requirement has **not been implemented**. The current API can read and write device state, but there is no
command or control mechanism that allows the backend to proactively push instructions to an embedded device.
The current architecture is push-only from the device side: devices send telemetry to the API, but the API
cannot instruct a device to change its behaviour in real time.

Implementing this would require one of the following approaches:

- **Polling by the device:** the device periodically calls `GET /device-state/:id` to check for a pending
  command and acts on it. This is the simplest extension and fits the existing architecture.
- **MQTT broker:** the backend publishes a command to an MQTT topic that the device is subscribed to. This
  provides near-instant delivery without polling.

Until this is built, override control from the backend dashboard is not possible.

## 6.3 Monitoring event logging

Requirement [REQ-MON-05] states that the device monitoring job must log a `DEVICE_OFFLINE` event when a device
goes offline and a `DEVICE_RECOVERED` event when it comes back online.

This requirement has **not been implemented**. The cron job ([REQ-MON-01]) currently detects when a device's
`lastSeenAt` has exceeded the 90-second threshold ([REQ-MON-02]) and transitions its status to `OFFLINE`
([REQ-MON-03]). It also sends a webhook notification ([REQ-MON-06]). However, it does not write a
`DEVICE_OFFLINE` or `DEVICE_RECOVERED` log entry to the `logs` table. As a result, these state transitions are
not visible in the device log history in the web dashboard.

Implementing this requires adding two `tx.log.create()` calls inside the monitoring job — one when a device
transitions to OFFLINE and one when it recovers to ONLINE — within the existing Prisma transaction.

## 6.4 Code conventions documentation

Requirement [REQ-GEN-05] states that the city has its own code conventions documented for the back-end
application.

This requirement **has been realised**, but was previously listed as unchecked in the requirements document.
The conventions were established together with the other backend developer before development started and are
documented in `API-code-conventions.md`. They cover the module architecture, file naming, TypeScript and
Prettier rules, controller and DTO conventions, the response envelope, and guard usage. The checkbox in
`API-requirements.md` has been corrected to reflect the actual status.

## 6.5 Partial conclusion

To answer subquestion 5 — *which requirements have not yet been realised, and what still needs to be built?* —
this can be answered by stating that two requirements remain open after validation. Hub override control ([REQ-GEN-02]) is the most
significant gap: the backend currently has no mechanism to proactively push instructions to individual embedded
devices because the architecture supports only inbound telemetry from devices to the API. Until this is built,
scenarios such as turning all traffic lights on a road to red for an emergency vehicle cannot be triggered from
the dashboard. Building this feature requires either adding a polling endpoint that devices call at a fixed
interval, or introducing an MQTT broker for real-time command delivery. The second open requirement is
monitoring event logging ([REQ-MON-05]): the cron-based monitoring job detects offline devices and sends
webhook alerts, but it does not write `DEVICE_OFFLINE` or `DEVICE_RECOVERED` entries to the log table, meaning
these status transitions are invisible in the device log history on the web dashboard. Alongside these two open
items, a discrepancy was found during validation: code conventions documentation ([REQ-GEN-05]) was marked as
unchecked in the requirements document, but was in fact completed before development in
`API-code-conventions.md`. The requirements document has been corrected accordingly.

---

# 7. Requirements status overview

The table below summarises the validated status of all requirements by category. Full requirement descriptions
and individual statuses are in Appendix A.

| Category | Total | Realised | Not realised |
|----------|------:|--------:|------------:|
| General | 5 | 4 | 1 ([REQ-GEN-02]) |
| Database models | 6 | 6 | 0 |
| Authentication & authorization | 14 | 14 | 0 |
| API endpoints | 29 | 29 | 0 |
| Response format | 2 | 2 | 0 |
| Device monitoring | 8 | 7 | 1 ([REQ-MON-05]) |
| Web frontend | 11 | 11 | 0 |
| Deployment | 3 | 3 | 0 |
| API documentation | 2 | 2 | 0 |
| **Total** | **80** | **78** | **2** |

---

# 8. Conclusion

This realisation aimed to answer how the Smart Heaven backend API was realised and whether it satisfies the
defined requirements.

From subquestion 1, it can be concluded that the `POST /telemetry` endpoint correctly collects data from
embedded devices and atomically stores the telemetry event, updates the device shadow, and records `lastSeenAt`
in a single database transaction, satisfying [REQ-GEN-01] and [REQ-EP-18] through [REQ-EP-18d].

Subquestion 2 showed that authentication was implemented for both users (JWT with role-based access,
[REQ-AUTH-01] through [REQ-AUTH-03], [REQ-AUTH-11], [REQ-AUTH-12]) and embedded devices (bcrypt-hashed API
keys via the `X-Api-Key` header, [REQ-AUTH-04] through [REQ-AUTH-06]). Rate limiting and CORS are applied as
required by [REQ-AUTH-07] through [REQ-AUTH-10] and [REQ-AUTH-14].

Subquestion 3 demonstrated that data is stored in a normalized PostgreSQL database ([REQ-DB-01] through
[REQ-DB-06]) with structured metadata per log entry, including timestamp, device reference, level, event type,
and optional sensor payload, satisfying [REQ-GEN-03].

Subquestion 4 showed that all services — the database, API, and web frontend — run in Docker containers
([REQ-DEP-01] through [REQ-DEP-03]) and can be started with a single `docker compose up` command, satisfying
[REQ-GEN-04].

Subquestion 5 identified two unrealised requirements: hub override control ([REQ-GEN-02]) and monitoring event
logging ([REQ-MON-05]). Code conventions documentation ([REQ-GEN-05]) was previously marked as unrealised but
has been validated as complete and the requirements document corrected accordingly.

**Based on these findings, the main question can be answered as follows:**
The Smart Heaven backend API was realised using NestJS, Prisma, and PostgreSQL in a modular layered
architecture, deployed using Docker. Of the 80 defined requirements, 78 are fully satisfied. Two requirements
remain open: hub override control ([REQ-GEN-02]) — the ability to push commands to embedded devices from the
backend — and monitoring event logging ([REQ-MON-05]) — the creation of `DEVICE_OFFLINE` and
`DEVICE_RECOVERED` log entries during device status transitions.

---

# 9. Recommendations

Based on the realisation, the following recommendations are made:

- Implement hub override control ([REQ-GEN-02]) using a polling mechanism on the device side, where the device
  calls `GET /device-state/:id` at a fixed interval and checks for a pending command flag. This requires no new
  infrastructure and fits the existing architecture.

- Add a dedicated `commands` table or `pendingCommand` field to the `DeviceState` model to store the override
  instruction, so that the device can read and acknowledge it.

- Consider replacing polling with an MQTT broker for time-critical overrides such as emergency vehicle routing,
  since polling introduces a delay equal to the polling interval.

- Implement [REQ-MON-05] by adding two `tx.log.create()` calls in the monitoring cron job: one creating a
  `DEVICE_OFFLINE` log entry when a device transitions to offline, and one creating a `DEVICE_RECOVERED` entry
  when it returns online. Both writes should be inside the existing Prisma transaction.

- Remove the global rate limit from the telemetry endpoint using `@SkipThrottle()`, because a fleet of five
  devices each sending a heartbeat every 30 seconds already reaches the current limit of 10 requests per
  60 seconds per IP.

---

# 10. References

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

---

# Appendix A: Requirements

This appendix lists all 80 defined requirements with their unique codes and validated status.

## A.1 General

| Code | Requirement | Status |
|------|-------------|--------|
| REQ-GEN-01 | The back-end is the brains of the project; all data is collected from hubs with sensors and actuators | ✓ |
| REQ-GEN-02 | From the back-end it should be possible to override decisions of individual hubs (e.g. turning all traffic lights red for an emergency vehicle) | ✗ |
| REQ-GEN-03 | The data of the city is stored for future analysis; normalized with relevant metadata (date/time, device, ip, location) | ✓ |
| REQ-GEN-04 | All services of the back-end run in Docker | ✓ |
| REQ-GEN-05 | The city has its own code conventions documented for the back-end application | ✓ |

## A.2 Database models

| Code | Requirement | Status |
|------|-------------|--------|
| REQ-DB-01 | Users have: id, email (unique), hashed password, firstName, lastName, role (ADMIN/USER), createdAt | ✓ |
| REQ-DB-02 | Devices have: id, name, code (unique), description, hardwareTypeId, locationName, apiKeyHash, status (ONLINE/OFFLINE/MAINTENANCE/ERROR, default: OFFLINE), lastSeenAt, installedAt, createdAt, updatedAt | ✓ |
| REQ-DB-03 | HardwareTypes have: id, key (unique), name, createdAt, updatedAt | ✓ |
| REQ-DB-04 | DeviceState has: id, deviceId (unique), state, statusMessage, data (JSON), updatedAt, createdAt — cascades on device delete | ✓ |
| REQ-DB-05 | Logs have: id, deviceId, level (INFO/WARNING/ERROR, default: INFO), eventType, message, payload (JSON), createdAt — cascades on device delete | ✓ |
| REQ-DB-06 | Database is PostgreSQL 16 via Prisma ORM | ✓ |

## A.3 Authentication and authorization

| Code | Requirement | Status |
|------|-------------|--------|
| REQ-AUTH-01 | JWT tokens sent via `Authorization: Bearer <token>` header | ✓ |
| REQ-AUTH-02 | JWT payload contains: sub (user id), email, role | ✓ |
| REQ-AUTH-03 | `JWT_SECRET` is a required environment variable | ✓ |
| REQ-AUTH-04 | Device API keys use header `X-Api-Key` with format `{deviceCode}.{randomHex}` | ✓ |
| REQ-AUTH-05 | Device API keys are bcrypt-hashed (cost 10) before storage | ✓ |
| REQ-AUTH-06 | API keys are device-specific and returned only once on generation | ✓ |
| REQ-AUTH-07 | Rate limiting is per IP address (not global across all clients) | ✓ |
| REQ-AUTH-08 | Global rate limit: 10 requests per 60 seconds per IP | ✓ |
| REQ-AUTH-09 | Login endpoint rate limit: 3 requests per 60 seconds per IP | ✓ |
| REQ-AUTH-10 | Devices sharing the same outgoing IP share the same rate limit bucket | ✓ |
| REQ-AUTH-11 | All endpoints except `/auth/login`, `/health`, and `GET /hardware-types` require JWT | ✓ |
| REQ-AUTH-12 | Admin-only endpoints: create/delete users, create/patch/delete devices, generate API keys, create logs, create/patch/delete hardware types | ✓ |
| REQ-AUTH-13 | Device telemetry and state updates accept either JWT or API key | ✓ |
| REQ-AUTH-14 | CORS allows `https://smart-heaven-web.gavintjin.nl` in production and `http://localhost:5173` in development | ✓ |

## A.4 API endpoints

| Code | Requirement | Status |
|------|-------------|--------|
| REQ-EP-01 | `GET /health` (public) → `{ ok, message }` | ✓ |
| REQ-EP-02 | `POST /auth/login` → `{ email, password }` → `{ token }` | ✓ |
| REQ-EP-03 | `POST /users` (admin) → `{ email, password, firstName, lastName }` → User | ✓ |
| REQ-EP-04 | `GET /users` (admin) → User[] | ✓ |
| REQ-EP-05 | `GET /users/me` (authenticated) → User | ✓ |
| REQ-EP-06 | `GET /users/:id` (admin) → User | ✓ |
| REQ-EP-07 | `PATCH /users/:id` (authenticated) → `{ firstName?, lastName?, password? }` → User | ✓ |
| REQ-EP-08 | `DELETE /users/:id` (admin) → 204 | ✓ |
| REQ-EP-09 | `POST /devices` (admin) → `{ code, name, hardwareTypeKey, locationName?, description? }` → Device | ✓ |
| REQ-EP-10 | `GET /devices` (authenticated) → Device[] | ✓ |
| REQ-EP-11 | `GET /devices/:id` (authenticated) → Device | ✓ |
| REQ-EP-12 | `PATCH /devices/:id` (admin) → `{ name?, locationName?, description? }` → Device | ✓ |
| REQ-EP-13 | `DELETE /devices/:id` (admin) → 204 | ✓ |
| REQ-EP-14 | `POST /devices/:id/api-key` (admin) → `{ apiKey }` (one-time) | ✓ |
| REQ-EP-15 | `GET /device-state` (authenticated) → query `?deviceIds=1,2,3` → DeviceState[] | ✓ |
| REQ-EP-16 | `GET /device-state/:deviceId` (authenticated) → DeviceState | ✓ |
| REQ-EP-17 | `PUT /device-state/:deviceId` (JWT or API key) → `{ state, statusMessage?, data? }` → DeviceState | ✓ |
| REQ-EP-18 | `POST /telemetry` (JWT or API key) → `{ deviceCode, eventType, state, level, message, data? }` → 204 | ✓ |
| REQ-EP-18a | Telemetry: upserts device state | ✓ |
| REQ-EP-18b | Telemetry: creates a log entry | ✓ |
| REQ-EP-18c | Telemetry: updates device `lastSeenAt` | ✓ |
| REQ-EP-18d | Telemetry: sets device status to ONLINE | ✓ |
| REQ-EP-19 | `POST /logs` (admin) → `{ deviceId, level, eventType, message, payload? }` → Log | ✓ |
| REQ-EP-20 | `GET /logs` (authenticated) → paginated `{ data: Log[], pagination: { total, page, limit, totalPages } }` | ✓ |
| REQ-EP-21 | `POST /hardware-types` (admin) → `{ key, name }` → HardwareType | ✓ |
| REQ-EP-22 | `GET /hardware-types` (public) → HardwareType[] | ✓ |
| REQ-EP-23 | `GET /hardware-types/:key` (public) → HardwareType | ✓ |
| REQ-EP-24 | `PATCH /hardware-types/:key` (admin) → `{ name? }` → HardwareType | ✓ |
| REQ-EP-25 | `DELETE /hardware-types/:key` (admin) → 204 | ✓ |

## A.5 Response format

| Code | Requirement | Status |
|------|-------------|--------|
| REQ-RES-01 | All success responses: `{ success: true, status, message, data, timestamp }` | ✓ |
| REQ-RES-02 | All error responses: `{ success: false, status, message, errors: [], timestamp }` | ✓ |

## A.6 Device monitoring

| Code | Requirement | Status |
|------|-------------|--------|
| REQ-MON-01 | Cron job runs every minute to check device status | ✓ |
| REQ-MON-02 | Device is considered offline if `lastSeenAt` is older than 90 seconds | ✓ |
| REQ-MON-03 | ONLINE/MAINTENANCE/ERROR → OFFLINE automatically when overdue | ✓ |
| REQ-MON-04 | OFFLINE → ONLINE automatically when recovered | ✓ |
| REQ-MON-05 | Logs events: `DEVICE_OFFLINE` and `DEVICE_RECOVERED` | ✗ |
| REQ-MON-06 | Sends webhook alert to `ALERT_WEBHOOK_URL` on offline detection | ✓ |
| REQ-MON-07 | Webhook payload: `{ deviceCode, deviceName, offlineSince }` | ✓ |
| REQ-MON-08 | Webhook failure does not block the monitoring job | ✓ |

## A.7 Web frontend

| Code | Requirement | Status |
|------|-------------|--------|
| REQ-WEB-01 | Login page: email/password form, JWT stored in localStorage, error banner, loading state | ✓ |
| REQ-WEB-02 | Dashboard: shows user email and role, navigation to Devices, Hardware Types, Users | ✓ |
| REQ-WEB-03 | Devices page: multi-step — select hardware type → select device → view logs | ✓ |
| REQ-WEB-03a | Logs filterable by level (ALL/INFO/WARNING/ERROR) | ✓ |
| REQ-WEB-03b | Logs paginated with "Load More" | ✓ |
| REQ-WEB-03c | Auto-refresh toggle for logs | ✓ |
| REQ-WEB-03d | Admin can create, edit, delete devices and generate API keys | ✓ |
| REQ-WEB-03e | Device status badges and last seen timestamp | ✓ |
| REQ-WEB-04 | Hardware Types page: table with KEY, NAME, CREATED AT, UPDATED AT; admin can create, edit, delete | ✓ |
| REQ-WEB-05 | Users page (admin only): table with ID, EMAIL, FIRST NAME, LAST NAME; admin CRUD; cannot delete current user | ✓ |
| REQ-WEB-06 | Error pages: /401, /403; unknown routes redirect to home | ✓ |

## A.8 Deployment

| Code | Requirement | Status |
|------|-------------|--------|
| REQ-DEP-01 | Production: PostgreSQL + API + Web all in Docker via `docker-compose.yaml` | ✓ |
| REQ-DEP-02 | Development: PostgreSQL only via `docker-compose.dev.yaml` | ✓ |
| REQ-DEP-03 | Required env vars: POSTGRES_USER, POSTGRES_PASSWORD, POSTGRES_DB, JWT_SECRET, DATABASE_URL, API_PORT, WEB_PORT, VITE_API_URL, ALERT_WEBHOOK_URL (optional), NODE_ENV | ✓ |

## A.9 API documentation

| Code | Requirement | Status |
|------|-------------|--------|
| REQ-DOC-01 | Swagger/OpenAPI available at `/docs` | ✓ |
| REQ-DOC-02 | Bearer JWT and X-Api-Key both documented as authentication methods | ✓ |
