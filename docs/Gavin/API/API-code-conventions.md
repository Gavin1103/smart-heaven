# API - Code Conventions

- **Written by:** Gavin Tjin, software engineer
- **Date:** 01-06-2026
- **Classifications:** Public
- **Version:** 1.0
- **Target audience:** Backend engineers
- **Keywords:** NestJS, TypeScript, Prisma, code conventions, architecture, Smart City
- **Client:** Gerald Stap (mayor)
- **Company:** Smart Heaven

These conventions were established together with the other backend developer and apply to all engineers
contributing to the Smart Heaven API.

---

## Module architecture

- Every domain is a self-contained NestJS module following a four-layer structure:
  `Controller → Service → Repository → Prisma → PostgreSQL`
- Controllers handle routing and request parsing only — no business logic
- Services contain all business logic and throw NestJS exceptions on errors
- Repositories contain all Prisma queries — controllers and services never call Prisma directly
- DTOs live in a `dto/` subfolder inside the module

File naming uses `kebab-case` with a dot-separated layer suffix:

| File type | Convention | Example |
|:----------|:-----------|:--------|
| Module | `<domain>.module.ts` | `device.module.ts` |
| Controller | `<domain>.controller.ts` | `device.controller.ts` |
| Service | `<domain>.service.ts` | `device.service.ts` |
| Repository | `<domain>.repository.ts` | `device.repository.ts` |
| DTO | `<action>-<domain>.dto.ts` | `create-device.dto.ts` |
| Guard | `<name>.guard.ts` | `jwt-auth.guard.ts` |
| Decorator | `<name>.decorator.ts` | `roles.decorator.ts` |

---

## TypeScript and formatting

- Prettier is configured in `.prettierrc`: single quotes, trailing commas
- Avoid `any` — use `unknown` with a type guard instead
- Use Prisma-generated types from `@generated/prisma/client` instead of redefining models manually
- Use enums from `@generated/prisma/enums` (e.g. `Role`, `LogLevel`, `DeviceStatus`) instead of string literals

---

## Controllers

- Controllers return `{ message, data }` — never raw data directly
- The global `ResponseInterceptor` wraps this into the standard API envelope automatically
- Delete endpoints use `@HttpCode(HttpStatus.NO_CONTENT)` and return `Promise<void>`
- Every endpoint is documented with `@ApiOperation`, `@ApiSuccessResponseDecorator`, and `@ApiErrorResponsesDecorator`
- Every controller class has an `@ApiTags('<domain>')` decorator

---

## DTOs and validation

- Every request body has a dedicated DTO class with `class-validator` decorators
- Create and update DTOs are always separate classes — never reuse a create DTO for updates
- Update DTOs use `@IsOptional()` on all fields
- Every DTO property is documented with `@ApiProperty` for Swagger
- The global `ValidationPipe` strips unknown fields (`whitelist: true`) and throws on invalid input
  (`forbidNonWhitelisted: true`)

---

## Response envelope

Success:
```json
{
  "success": true,
  "status": 200,
  "message": "Devices fetched successfully",
  "data": [],
  "timestamp": "2026-06-01T10:00:00.000Z"
}
```

Error:
```json
{
  "success": false,
  "status": 404,
  "message": "Device with id: 99 not found",
  "timestamp": "2026-06-01T10:00:00.000Z"
}
```

Validation error (400) also includes an `errors` array with per-field messages.

---

## Authentication

| Access level | Guard | Extra |
|:-------------|:------|:------|
| Public | — | `@Public()` |
| Any authenticated user | `JwtAuthGuard` (global default) | — |
| Admin only | `JwtAuthGuard` + `RolesGuard` | `@Roles(Role.ADMIN)` |
| User or device | `JwtOrApiKeyGuard` | `@UseGuards(JwtOrApiKeyGuard)` |

- `JwtAuthGuard` is registered globally — all endpoints require JWT by default
- Public endpoints override this with `@Public()`
- Admin endpoints add `@UseGuards(RolesGuard)` and `@Roles(Role.ADMIN)` on the method
- Rate limiting is per IP: 10 requests per 60 seconds globally, 3 per 60 seconds on the login endpoint
