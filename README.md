# Smart Cities Group Project - 2026
## Development Setup

This project uses Docker Compose to run the full development environment, including:

- Frontend – Angular
- Backend – NestJS
- Database – PostgreSQL
- ORM – Prisma

## Project structure (Monorepo)

````
smart-heaven-companion/
├── package.json
├── package-lock.json
├── docker-compose.yml
├── .env
├── tsconfig.base.json
├── README.md
├── README-api-architecture.md
├── README-web-architecture.md
├── docs/
│
├── apps/
│   ├── api/
│   │   ├── src/
│   │   ├── package.json
│   │   ├── tsconfig.json
│   │   └── Dockerfile.dev
│   │
│   └── web/
│       ├── src/
│       ├── package.json
│       ├── tsconfig.json
│       └── Dockerfile.dev
│
└── packages/shared-types/src
    │
    ├── api
    │   ├── api-response.type.ts
    │   ├── api-error-response.type.ts
    │   └── index.ts
    │
    ├── user
    │   ├── user.enums.ts
    │   ├── user-response.type.ts
    │   ├── create-user-request.type.ts
    │   └── index.ts
    │
    └── index.ts
````

## Environment Variables

All configuration is defined in the root .env file.

Copy this into the .env for development:

````
POSTGRES_USER=postgres
POSTGRES_PASSWORD=postgres
POSTGRES_DB=smart-heaven
DATABASE_URL=postgresql://postgres:postgres@db:5432/smart-heaven?schema=public

API_PORT=3000
WEB_PORT=4200
DB_PORT=5433
````

Important:

- Inside Docker, the database host is db
- From your local machine, the database is available on localhost:${DB_PORT}

## Starting the Development Environment

### Start all services

````
docker compose up
````

Services will be available at:

| Service                   |            URL             | 
|:--------------------------|:--------------------------:|
| Frontend                  |   http://localhost:4200    |
| Backend API               |   http://localhost:3000    | 
| Swagger API documentation | http://localhost:3000/docs | 
| postgreSQL                |       localhost:5433       |

To prevent editor errors about missing packages, also run the following command in the root of the project:

``npm install``

This installs the dependencies locally so your editor can resolve imports and types.
Note: the application itself runs entirely through Docker.

## Running Prisma Migrations / Database Commands

All Prisma commands should be executed from the root of the monorepo. After starting the api, run:

```npm run db:migrate```

If you want to update the database directly from the Prisma schema (without creating a migration), run:

``npm run db:push``

Example with migration name:

```npm run db:migrate -- --name init```

This will:

1. Generate a migration
2. Apply the migration to the database
3. Regenerate the Prisma client

### Resetting the database
To reset the database and reapply all migrations:

``npm run db:reset``

### Seeding the database
To seed the database with fake data:

``npm run db:seed``

## Database Access

The PostgreSQL database can be accessed locally using tools like TablePlus.

Connection settings:

| Field    |    Value    | 
|:---------|:-----------:|
| Host     |  localhost  |
| Port     |    5433     | 
| User     |  postgres   |
| Password |  postgres   |
| Database | smart-heaven |

## Useful Docker Commands

### View running containers

```docker ps```

### Stop all services

```docker compose down```

### Development Workflow

Typical development workflow:

1. Start the environment

```docker compose up```

2. Run database migrations or without

```npm run db:migrate```
```npm run db:push```

3. Open the applications

Frontend:
```http://localhost:4200```

Backend API:
```http://localhost:3000```

Notes:

- Hot reload is enabled for both NestJS and Angular
- All services run inside Docker containers
- The database is persisted using a Docker volume (pgdata)