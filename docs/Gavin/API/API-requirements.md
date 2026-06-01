# API Requirements

- [x] The back-end is the brains of the project, this is where all the data gets collected from hubs, which have sensors
  and
  actuators.
- [ ] From the back-end it should be possible to override decisions of individual hubs, for example turning all traffic
  lights on a specific road to red to make room for a emergency vehicle.
- [x] The data of the city is stored so it can be used for future analysis. The data structure should be normalized and
  be
  saved with relevant meta-data (data/time, device, ip, location, ...)
- [x] All the services of the back-end run in Docker.
- [ ] The city has it own code conventions documented for the back-end application.

----

## Database Models

- [x] Users have: id, email (unique), hashed password, firstName, lastName, role (ADMIN/USER), createdAt
- [x] Devices have: id, name, code (unique), description, hardwareTypeId, locationName, apiKeyHash, status (
  ONLINE/OFFLINE/MAINTENANCE/ERROR, default: OFFLINE), lastSeenAt, installedAt, createdAt, updatedAt
- [x] HardwareTypes have: id, key (unique), name, createdAt, updatedAt
- [x] DeviceState has: id, deviceId (unique), state, statusMessage, data (JSON), updatedAt, createdAt — cascades on
  device
  delete
- [x] Logs have: id, deviceId, level (INFO/WARNING/ERROR, default: INFO), eventType, message, payload (JSON),
  createdAt —
  cascades on device delete
- [x] Database is PostgreSQL 16 via Prisma ORM

----

## Authentication & Authorization

- [x] JWT tokens are sent via `Authorization: Bearer <token>` header
- [x] JWT payload contains: sub (user id), email, role
- [x] JWT_SECRET is a required environment variable
- [x] Device API keys use header `X-Api-Key` with format `{deviceCode}.{randomHex}`
- [x] Device API keys are bcrypt-hashed (cost 10) before storage
- [x] API keys are device-specific and returned only once on generation
- [x] Rate limiting is per IP address (not global across all clients)
- [x] Global rate limit: 10 requests per 60 seconds per IP
- [x] Login endpoint rate limit: 3 requests per 60 seconds per IP
- [x] Devices sharing the same outgoing IP (e.g. behind a NAT or gateway) share the same rate limit bucket
- [x] All endpoints except `/auth/login`, `/health`, and `GET /hardware-types` require JWT
- [x] Admin-only endpoints: create/delete users, create/patch/delete devices, generate API keys, create logs,
  create/patch/delete hardware types
- [x] Device telemetry and state updates accept either JWT or API key
- [x] CORS allows `https://smart-heaven-web.gavintjin.nl` in production and `http://localhost:5173` in development

---

## API Endpoints

### Health

- [x] `GET /health` (public) → `{ ok, message }`

### Auth

- [x] `POST /auth/login` → `{ email, password }` → `{ token }`

### Users

- [x] `POST /users` (admin) → `{ email, password, firstName, lastName }` → User
- [x] `GET /users` (admin) → User[]
- [x] `GET /users/me` (authenticated) → User
- [x] `GET /users/:id` (admin) → User
- [x] `PATCH /users/:id` (authenticated) → `{ firstName?, lastName?, password? }` → User
- [x] `DELETE /users/:id` (admin) → 204

### Devices

- [x] `POST /devices` (admin) → `{ code, name, hardwareTypeKey, locationName?, description? }` → Device
- [x] `GET /devices` (authenticated) → Device[]
- [x] `GET /devices/:id` (authenticated) → Device
- [x] `PATCH /devices/:id` (admin) → `{ name?, locationName?, description? }` → Device
- [x] `DELETE /devices/:id` (admin) → 204
- [x] `POST /devices/:id/api-key` (admin) → `{ apiKey }` (one-time)

### Device State

- [x] `GET /device-state` (authenticated) → query `?deviceIds=1,2,3` → DeviceState[]
- [x] `GET /device-state/:deviceId` (authenticated) → DeviceState
- [x] `PUT /device-state/:deviceId` (JWT or API key) → `{ state, statusMessage?, data? }` → DeviceState

### Telemetry

- [x] `POST /telemetry` (JWT or API key) → `{ deviceCode, eventType, state, level, message, data? }` → 204
    - [x] Upserts device state
    - [x] Creates a log entry
    - [x] Updates device `lastSeenAt`
    - [x] Sets device status to ONLINE

### Logs

- [x] `POST /logs` (admin) → `{ deviceId, level, eventType, message, payload? }` → Log
- [x] `GET /logs` (authenticated) → query `?page=1&limit=25&deviceId=1` →
  `{ data: Log[], pagination: { total, page, limit, totalPages } }`

### Hardware Types

- [x] `POST /hardware-types` (admin) → `{ key, name }` → HardwareType
- [x] `GET /hardware-types` (public) → HardwareType[]
- [x] `GET /hardware-types/:key` (public) → HardwareType
- [x] `PATCH /hardware-types/:key` (admin) → `{ name? }` → HardwareType
- [x] `DELETE /hardware-types/:key` (admin) → 204

---

## Response Format

- [x] All success responses: `{ success: true, status, message, data, timestamp }`
- [x] All error responses: `{ success: false, status, message, errors: [], timestamp }`

---

## Device Monitoring

- [x] Cron job runs every minute to check device status
- [x] Device is considered offline if `lastSeenAt` is older than 90 seconds
- [x] ONLINE/MAINTENANCE/ERROR → OFFLINE automatically when overdue
- [x] OFFLINE → ONLINE automatically when recovered
- [ ] Logs events: `DEVICE_OFFLINE` and `DEVICE_RECOVERED`
- [x] Sends webhook alert to `ALERT_WEBHOOK_URL` on offline detection
- [x] Webhook payload: `{ deviceCode, deviceName, offlineSince }`
- [x] Webhook failure does not block the monitoring job

---

## Web Frontend

- [x] Login page: email/password form, JWT stored in localStorage, error banner, loading state
- [x] Dashboard: shows user email and role, navigation to Devices, Hardware Types, Users
- [x] Devices page: multi-step — select hardware type → select device → view logs
    - [x] Logs filterable by level (ALL/INFO/WARNING/ERROR)
    - [x] Logs paginated with "Load More"
    - [x] Auto-refresh toggle for logs
    - [x] Admin can create, edit, delete devices and generate API keys
    - [x] Device status badges and last seen timestamp
- [x] Hardware Types page: table with KEY, NAME, CREATED AT, UPDATED AT; admin can create, edit, delete
- [x] Users page (admin only): table with ID, EMAIL, FIRST NAME, LAST NAME; admin can create, edit, delete; cannot
  delete
  current user
- [x] Error pages: /401, /403; unknown routes redirect to home

---

## Deployment

- [x] Production: PostgreSQL + API + Web all in Docker via `docker-compose.yaml`
- [x] Development: PostgreSQL only via `docker-compose.dev.yaml`
- [x] Required env vars:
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

- [x] Swagger/OpenAPI available at `/docs`
- [x] Bearer JWT and X-Api-Key both documented as auth methods
