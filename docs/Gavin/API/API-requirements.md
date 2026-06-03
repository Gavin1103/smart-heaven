# API Requirements

- [x] **[REQ-GEN-01]** The back-end is the brains of the project, this is where all the data gets collected from hubs, which have sensors
  and
  actuators.
- [ ] **[REQ-GEN-02]** From the back-end it should be possible to override decisions of individual hubs, for example turning all traffic
  lights on a specific road to red to make room for a emergency vehicle.
- [x] **[REQ-GEN-03]** The data of the city is stored so it can be used for future analysis. The data structure should be normalized and
  be
  saved with relevant meta-data (data/time, device, ip, location, ...)
- [x] **[REQ-GEN-04]** All the services of the back-end run in Docker.
- [x] **[REQ-GEN-05]** The city has it own code conventions documented for the back-end application.

----

## Database Models

- [x] **[REQ-DB-01]** Users have: id, email (unique), hashed password, firstName, lastName, role (ADMIN/USER), createdAt
- [x] **[REQ-DB-02]** Devices have: id, name, code (unique), description, hardwareTypeId, locationName, apiKeyHash, status (
  ONLINE/OFFLINE/MAINTENANCE/ERROR, default: OFFLINE), lastSeenAt, installedAt, createdAt, updatedAt
- [x] **[REQ-DB-03]** HardwareTypes have: id, key (unique), name, createdAt, updatedAt
- [x] **[REQ-DB-04]** DeviceState has: id, deviceId (unique), state, statusMessage, data (JSON), updatedAt, createdAt — cascades on
  device
  delete
- [x] **[REQ-DB-05]** Logs have: id, deviceId, level (INFO/WARNING/ERROR, default: INFO), eventType, message, payload (JSON),
  createdAt —
  cascades on device delete
- [x] **[REQ-DB-06]** Database is PostgreSQL 16 via Prisma ORM

----

## Authentication & Authorization

- [x] **[REQ-AUTH-01]** JWT tokens are sent via `Authorization: Bearer <token>` header
- [x] **[REQ-AUTH-02]** JWT payload contains: sub (user id), email, role
- [x] **[REQ-AUTH-03]** JWT_SECRET is a required environment variable
- [x] **[REQ-AUTH-04]** Device API keys use header `X-Api-Key` with format `{deviceCode}.{randomHex}`
- [x] **[REQ-AUTH-05]** Device API keys are bcrypt-hashed (cost 10) before storage
- [x] **[REQ-AUTH-06]** API keys are device-specific and returned only once on generation
- [x] **[REQ-AUTH-07]** Rate limiting is per IP address (not global across all clients)
- [x] **[REQ-AUTH-08]** Global rate limit: 10 requests per 60 seconds per IP
- [x] **[REQ-AUTH-09]** Login endpoint rate limit: 3 requests per 60 seconds per IP
- [x] **[REQ-AUTH-10]** Devices sharing the same outgoing IP (e.g. behind a NAT or gateway) share the same rate limit bucket
- [x] **[REQ-AUTH-11]** All endpoints except `/auth/login`, `/health`, and `GET /hardware-types` require JWT
- [x] **[REQ-AUTH-12]** Admin-only endpoints: create/delete users, create/patch/delete devices, generate API keys, create logs,
  create/patch/delete hardware types
- [x] **[REQ-AUTH-13]** Device telemetry and state updates accept either JWT or API key
- [x] **[REQ-AUTH-14]** CORS allows `https://smart-heaven-web.gavintjin.nl` in production and `http://localhost:5173` in development

---

## API Endpoints

### Health

- [x] **[REQ-EP-01]** `GET /health` (public) → `{ ok, message }`

### Auth

- [x] **[REQ-EP-02]** `POST /auth/login` → `{ email, password }` → `{ token }`

### Users

- [x] **[REQ-EP-03]** `POST /users` (admin) → `{ email, password, firstName, lastName }` → User
- [x] **[REQ-EP-04]** `GET /users` (admin) → User[]
- [x] **[REQ-EP-05]** `GET /users/me` (authenticated) → User
- [x] **[REQ-EP-06]** `GET /users/:id` (admin) → User
- [x] **[REQ-EP-07]** `PATCH /users/:id` (authenticated) → `{ firstName?, lastName?, password? }` → User
- [x] **[REQ-EP-08]** `DELETE /users/:id` (admin) → 204

### Devices

- [x] **[REQ-EP-09]** `POST /devices` (admin) → `{ code, name, hardwareTypeKey, locationName?, description? }` → Device
- [x] **[REQ-EP-10]** `GET /devices` (authenticated) → Device[]
- [x] **[REQ-EP-11]** `GET /devices/:id` (authenticated) → Device
- [x] **[REQ-EP-12]** `PATCH /devices/:id` (admin) → `{ name?, locationName?, description? }` → Device
- [x] **[REQ-EP-13]** `DELETE /devices/:id` (admin) → 204
- [x] **[REQ-EP-14]** `POST /devices/:id/api-key` (admin) → `{ apiKey }` (one-time)

### Device State

- [x] **[REQ-EP-15]** `GET /device-state` (authenticated) → query `?deviceIds=1,2,3` → DeviceState[]
- [x] **[REQ-EP-16]** `GET /device-state/:deviceId` (authenticated) → DeviceState
- [x] **[REQ-EP-17]** `PUT /device-state/:deviceId` (JWT or API key) → `{ state, statusMessage?, data? }` → DeviceState

### Telemetry

- [x] **[REQ-EP-18]** `POST /telemetry` (JWT or API key) → `{ deviceCode, eventType, state, level, message, data? }` → 204
    - [x] **[REQ-EP-18a]** Upserts device state
    - [x] **[REQ-EP-18b]** Creates a log entry
    - [x] **[REQ-EP-18c]** Updates device `lastSeenAt`
    - [x] **[REQ-EP-18d]** Sets device status to ONLINE

### Logs

- [x] **[REQ-EP-19]** `POST /logs` (admin) → `{ deviceId, level, eventType, message, payload? }` → Log
- [x] **[REQ-EP-20]** `GET /logs` (authenticated) → query `?page=1&limit=25&deviceId=1` →
  `{ data: Log[], pagination: { total, page, limit, totalPages } }`

### Hardware Types

- [x] **[REQ-EP-21]** `POST /hardware-types` (admin) → `{ key, name }` → HardwareType
- [x] **[REQ-EP-22]** `GET /hardware-types` (public) → HardwareType[]
- [x] **[REQ-EP-23]** `GET /hardware-types/:key` (public) → HardwareType
- [x] **[REQ-EP-24]** `PATCH /hardware-types/:key` (admin) → `{ name? }` → HardwareType
- [x] **[REQ-EP-25]** `DELETE /hardware-types/:key` (admin) → 204

---

## Response Format

- [x] **[REQ-RES-01]** All success responses: `{ success: true, status, message, data, timestamp }`
- [x] **[REQ-RES-02]** All error responses: `{ success: false, status, message, errors: [], timestamp }`

---

## Device Monitoring

- [x] **[REQ-MON-01]** Cron job runs every minute to check device status
- [x] **[REQ-MON-02]** Device is considered offline if `lastSeenAt` is older than 90 seconds
- [x] **[REQ-MON-03]** ONLINE/MAINTENANCE/ERROR → OFFLINE automatically when overdue
- [x] **[REQ-MON-04]** OFFLINE → ONLINE automatically when recovered
- [ ] **[REQ-MON-05]** Logs events: `DEVICE_OFFLINE` and `DEVICE_RECOVERED`
- [x] **[REQ-MON-06]** Sends webhook alert to `ALERT_WEBHOOK_URL` on offline detection
- [x] **[REQ-MON-07]** Webhook payload: `{ deviceCode, deviceName, offlineSince }`
- [x] **[REQ-MON-08]** Webhook failure does not block the monitoring job

---

## Web Frontend

- [x] **[REQ-WEB-01]** Login page: email/password form, JWT stored in localStorage, error banner, loading state
- [x] **[REQ-WEB-02]** Dashboard: shows user email and role, navigation to Devices, Hardware Types, Users
- [x] **[REQ-WEB-03]** Devices page: multi-step — select hardware type → select device → view logs
    - [x] **[REQ-WEB-03a]** Logs filterable by level (ALL/INFO/WARNING/ERROR)
    - [x] **[REQ-WEB-03b]** Logs paginated with "Load More"
    - [x] **[REQ-WEB-03c]** Auto-refresh toggle for logs
    - [x] **[REQ-WEB-03d]** Admin can create, edit, delete devices and generate API keys
    - [x] **[REQ-WEB-03e]** Device status badges and last seen timestamp
- [x] **[REQ-WEB-04]** Hardware Types page: table with KEY, NAME, CREATED AT, UPDATED AT; admin can create, edit, delete
- [x] **[REQ-WEB-05]** Users page (admin only): table with ID, EMAIL, FIRST NAME, LAST NAME; admin can create, edit, delete; cannot
  delete
  current user
- [x] **[REQ-WEB-06]** Error pages: /401, /403; unknown routes redirect to home

---

## Deployment

- [x] **[REQ-DEP-01]** Production: PostgreSQL + API + Web all in Docker via `docker-compose.yaml`
- [x] **[REQ-DEP-02]** Development: PostgreSQL only via `docker-compose.dev.yaml`
- [x] **[REQ-DEP-03]** Required env vars:
    - `POSTGRES_USER`,
    - `POSTGRES_PASSWORD`,
    - `POSTGRES_DB`,
    - `JWT_SECRET`,
    - `DATABASE_URL`,
    - `API_PORT`,
      `WEB_PORT`,
    - `VITE_API_URL`,
    - `ALERT_WEBHOOK_URL` (optional),
    - `NODE_ENV`
  
---

## API Documentation

- [x] **[REQ-DOC-01]** Swagger/OpenAPI available at `/docs`
- [x] **[REQ-DOC-02]** Bearer JWT and X-Api-Key both documented as auth methods
