# Smart City Backend – Database Implementation Documentation (Prisma + TypeScript)

**Title:** Smart City Backend – Database Implementation Documentation (Prisma + TypeScript)  
**Made by:** Denzel Purperhart  
**Date:** may 28, 2026  
**Classification:** Database Implementation Documentation  
**Client:** Gerald Stap  
**Company:** Smart heaven  
**Subject:** Database implementation document for the Smart City ParkingSpot backend
<!-- TOC -->

* [Smart City Backend – Database Implementation Documentation (Prisma + TypeScript)](#smart-city-backend--database-implementation-documentation-prisma--typescript)
  * [1. Introduction](#1-introduction)
  * [2. Purpose of the Implementation](#2-purpose-of-the-implementation)
  * [3. Technologies Used](#3-technologies-used)
  * [4. Database Design with Prisma](#4-database-design-with-prisma)
  * [5. Prisma Schema Structure](#5-prisma-schema-structure)
  * [6. Database Connection Configuration](#6-database-connection-configuration)
  * [7. Running Prisma Migrations](#7-running-prisma-migrations)
  * [8. Backend Integration with Prisma Client (NestJS)](#8-backend-integration-with-prisma-client-nestjs)
  * [9. Backend Module Structure – Parking Module Implementation](#9-backend-module-structure--parking-module-implementation)
  * [10. Problems During Implementation and Conclusion](#10-problems-during-implementation-and-conclusion)

# 1. Introduction

Smart city systems increasingly rely on digital infrastructure to monitor and manage urban environments efficiently. Within modern smart city architectures, parking management and public transport monitoring play an important role in improving mobility, reducing congestion, and optimizing infrastructure usage. To support these functionalities, a stable and scalable backend database system is required that can process, store, and expose real-time infrastructure data.

The Smart City ParkingSpot project focuses on the development of a backend architecture that integrates PostgreSQL, Prisma ORM, and NestJS within a TypeScript environment. The system is designed to manage parking occupancy information, public transport schedules, and device monitoring data through REST API endpoints. Prisma ORM is used as the database abstraction layer to simplify database interaction and ensure type-safe queries and migrations.

A major challenge during the implementation process was creating a maintainable database architecture that remains scalable while supporting modular backend development. Additional technical challenges included database connectivity, Docker networking configuration, schema migrations, and integration between Prisma Client and the NestJS backend framework.

Problem Statement

Modern smart city applications require reliable backend systems capable of processing and managing infrastructure data efficiently. Traditional database implementations often lead to complex SQL management, limited scalability, and maintenance difficulties when applications grow in size and complexity. Within the Smart City ParkingSpot backend, there was a need for a structured and scalable database implementation that supports modular development, reliable data storage, and maintainable backend integration using modern TypeScript technologies.

The main Research Question is:

How can a scalable and maintainable database architecture be implemented for the Smart City ParkingSpot backend using PostgreSQL, Prisma ORM, and NestJS within a TypeScript environment?

Sub-Questions
1. How can Prisma ORM be used to model and manage relational PostgreSQL databases within a NestJS backend architecture?
2. How can database migrations and schema synchronization be implemented using Prisma Migrate?
3. How does a modular backend architecture improve maintainability and scalability within smart city infrastructure systems?

---

# 2. Prisma ORM Integration within the Smart City Backend

## 2.1 Introduction

Within the Smart City ParkingSpot backend architecture, Prisma ORM plays a central role in managing communication between the NestJS backend and the PostgreSQL database. Modern backend systems require structured database interaction that remains scalable, maintainable, and type-safe during development. Prisma ORM was selected because it simplifies relational database management while integrating efficiently with TypeScript and NestJS (Prisma, 2026).

This chapter explains how Prisma ORM is implemented within the Smart City backend architecture. The chapter discusses schema modelling, database abstraction, Prisma Client generation, and the advantages of using Prisma inside a modular backend environment.

---

## 2.2 Prisma ORM as Database Abstraction Layer

Prisma ORM functions as an layer between the backend application and the PostgreSQL database. Instead of writing SQL queries manually, Prisma allows developers to define database models using the Prisma schema language. These models are automatically translated into PostgreSQL tables through migration files (Prisma, 2026).

This approach improves maintainability because the database structure is centrally managed inside a single schema file.  (Prisma, 2026)

Example of our Prisma model:

```ts id="2h0h4q"
model ParkingSpot {
  id         Int      @id @default(autoincrement())
  occupied   Boolean
  createdAt  DateTime @default(now())
  updatedAt  DateTime @updatedAt

  locationId Int
  deviceId   Int
}
```

This model defines the structure of the ParkingSpot table inside PostgreSQL. Prisma automatically generates the required SQL statements during migration execution.

---

## 2.3 Schema Modelling in Prisma

The Prisma schema file contains all relational database models used within the Smart City backend system. Each model represents a specific infrastructure component.

The implemented schema contains the following entities:

* Location
* Device
* ParkingSpot
* ParkingLog
* BusSchedule
* BusLog

The modular schema structure allows the backend to scale efficiently when additional smart city datasets are introduced in future development phases.

Relationships between entities can also be defined directly inside Prisma models. This simplifies relational database management and improves readability compared to traditional SQL-based implementations (PostgreSQL Global Development Group, 2026).

---

## 2.4 Prisma Client Generation

After defining the database schema, Prisma Client is automatically generated. Prisma Client provides type-safe methods for interacting with the database inside the NestJS backend.

The Prisma Client is generated using the following command:

```bash id="xwv0we"
npx prisma generate
```

This command creates TypeScript database methods based on the Prisma schema models.

Example query:

```ts id="zfgxjw"
const parkingSpots = await prisma.parkingSpot.findMany();
```

This replaces manually written SQL queries and reduces the risk of syntax errors and invalid database operations.

According to the Prisma documentation, Prisma Client improves developer productivity by generating fully typed database queries directly from the schema models (Prisma, 2026).

---

## 2.5 Integration with NestJS

Prisma Client is integrated into the NestJS backend through a dedicated Prisma service. This service is injected into repositories and services using the NestJS dependency injection system (NestJS, 2026).

Example Prisma service:

```ts id="mdyizw"
import { PrismaClient } from '@prisma/client';

export const prisma = new PrismaClient();
```

The integration between Prisma and NestJS improves modularity and keeps database logic separated from controller and service logic.

This layered architecture improves:

* scalability
* code readability
* maintainability
* separation of concerns

---

## 2.6 Advantages of Prisma ORM

Using Prisma ORM within the Smart City backend provides several technical advantages:

| Advantage         | Description                                  |
| ----------------- | -------------------------------------------- |
| Type safety       | Prevents invalid database operations         |
| Migration support | Simplifies schema version control            |
| Readability       | Improves code structure                      |
| Maintainability   | Centralized schema management                |
| Integration       | Works efficiently with NestJS and TypeScript |

These advantages improve development speed and reduce backend complexity during implementation.  (Prisma, 2026)

---

## 2.7 Sub-Conclusion

Prisma ORM provides a structured and maintainable solution for managing relational PostgreSQL databases within the Smart City ParkingSpot backend architecture. By using Prisma models, migrations, and Prisma Client integration, the backend system supports scalable and type-safe database operations inside the NestJS TypeScript environment.

The implementation demonstrates that Prisma ORM simplifies database development while improving maintainability, modularity, and backend scalability for smart city infrastructure systems.

---

# 3. Database Migrations and Schema Synchronization using Prisma Migrate

## 3.1 Introduction

Within modern backend development, maintaining consistency between the application models and the database structure is essential. As backend systems evolve, database tables, relationships, and fields frequently change during development. Managing these changes manually using SQL scripts can become complex and error-prone.

To solve this problem, the Smart City ParkingSpot backend uses Prisma Migrate for database migrations and schema synchronization. Prisma Migrate automatically generates migration files based on changes inside the Prisma schema and applies these changes directly to the PostgreSQL database (Prisma, 2026).

This chapter explains how database migrations are implemented using Prisma Migrate and how schema synchronization is maintained within the NestJS TypeScript backend architecture.

---

## 3.2 Prisma Schema Definition

Database migrations in Prisma start with defining models inside the `schema.prisma` file. This file acts as the central definition of the database structure.

Example Prisma schema:

```prisma id="tztffl"
model ParkingSpot {
  id         Int      @id @default(autoincrement())
  occupied   Boolean
  createdAt  DateTime @default(now())
  updatedAt  DateTime @updatedAt

  locationId Int
  deviceId   Int
}
```

Each model inside the schema represents a PostgreSQL table. Prisma uses this schema definition to generate migration files automatically.

This approach improves consistency because the database structure is managed from a single centralized location.

---

## 3.3 Database Connection Configuration

Before migrations can be executed, Prisma must connect to the PostgreSQL database. The connection is configured inside the `.env` file using the `DATABASE_URL` environment variable.

Example configuration:

```env id="h6ekoq"
DATABASE_URL="postgresql://user:password@localhost:5433/smartcity"
```

This connection string allows Prisma to communicate with the PostgreSQL Docker container used during development.

Using environment variables improves:

* portability
* security
* environment configuration management

(NestJS, 2026).

---

## 3.4 Running Prisma Migrations

After updating the Prisma schema, migrations are generated and executed using Prisma Migrate.

The following command creates and applies a migration:

```bash id="bptvop"
npx prisma migrate dev --name init
```

This command performs multiple tasks automatically:

* generates SQL migration files
* applies schema changes to PostgreSQL
* updates Prisma Client
* synchronizes the database structure

Prisma stores generated migration files inside the `prisma/migrations` directory. These migration files provide version control for database changes and allow the backend team to track schema updates over time (Prisma, 2026).

---

## 3.5 Schema Synchronization

Schema synchronization ensures that the PostgreSQL database always matches the Prisma schema definitions.

Whenever changes are made to models, Prisma compares the updated schema with the current database structure. Prisma then generates the required migration SQL automatically.

For example, adding a new column:

```prisma id="imyg3s"
model ParkingSpot {
  id          Int      @id @default(autoincrement())
  occupied    Boolean
  sensorCode  String
  createdAt   DateTime @default(now())
}
```

After running migrations, Prisma updates the PostgreSQL table structure automatically without requiring manually written SQL queries.

This synchronization process reduces development errors and ensures consistency between backend code and database tables.

---

## 3.6 Migration Workflow within the Smart City Backend

The migration workflow used during backend development follows several steps:

1. Update the Prisma schema
2. Run migration commands
3. Generate updated Prisma Client
4. Test backend endpoints
5. Verify PostgreSQL table structure

This workflow ensures that all backend components remain synchronized during development.

The migration system is especially useful within modular smart city systems because infrastructure datasets may expand over time with additional sensors, devices, or monitoring modules.

---

## 3.7 Problems Encountered During Migration

Several technical problems occurred during migration implementation.

One issue occurred when SQL statements were accidentally added directly inside the Prisma schema file. Prisma schemas only support Prisma model syntax and do not allow raw SQL commands such as `CREATE TABLE`. Removing the SQL statements resolved the issue.

Another issue occurred when the PostgreSQL Docker container was not running during migration execution. This caused connection errors because Prisma could not reach the database server.

Additionally, incorrect `DATABASE_URL` configurations caused migration failures when Prisma attempted to connect using unsupported SSL settings or incorrect Docker hostnames.

These problems were resolved by:

* correcting the `.env` configuration
* disabling SSL for local development
* using `localhost:5433`
* restarting the PostgreSQL container

(Docker Documentation, 2026).

---



## 3.9 Sub-Conclusion

Prisma Migrate provides an efficient solution for managing database migrations and schema synchronization within the Smart City ParkingSpot backend architecture. By automatically generating migration files and synchronizing PostgreSQL tables with Prisma schema models, the backend system remains maintainable, scalable, and consistent during development.

The implementation demonstrates that Prisma Migrate simplifies database version control while reducing configuration errors and improving development efficiency inside the NestJS TypeScript environment.

---

# 4. Modular Backend Architecture within Smart City Infrastructure Systems

## 4.1 Introduction

Modern smart city systems process large amounts of infrastructure data originating from sensors, devices, parking systems, public transportation services, and monitoring platforms. As these systems grow, backend architectures become increasingly complex and require structured software designs that remain scalable and maintainable over time.

Within the Smart City ParkingSpot backend, a modular backend architecture was implemented using NestJS and TypeScript. This architecture separates system functionality into independent modules, each responsible for a specific infrastructure domain such as parking management, device monitoring, or public transport scheduling.

This chapter explains how a modular backend architecture improves maintainability and scalability within smart city infrastructure systems and how the architecture was implemented within the Smart City backend environment.

---

## 4.2 Concept of Modular Backend Architecture

A modular backend architecture divides the backend application into smaller independent modules. Each module contains its own controllers, services, repositories, DTOs, and database logic.

Within the Smart City ParkingSpot backend, separate modules were created for:

* Parking management
* Device monitoring
* Bus scheduling
* Database access

This separation improves organization and reduces dependencies between system components.

NestJS supports modular architecture through its built-in module system (NestJS, 2026). Each module can operate independently while remaining connected to the overall backend application.

Example module structure:

```plaintext id="crjwhh"
src/
├── parking/
│   ├── parking.controller.ts
│   ├── parking.service.ts
│   ├── parking.repository.ts
│   ├── parking.module.ts
│   └── dto/
├── prisma/
├── bus/
├── device/
```

This structure improves readability and simplifies backend maintenance.

---

## 4.3 Separation of Responsibilities

One of the main advantages of modular architecture is separation of responsibilities, also known as separation of concerns.

Within the Parking module:

* the controller handles HTTP requests
* the service contains business logic
* the repository communicates with the database
* DTOs validate incoming data

Example controller:

```ts id="dvvj0m"
@Controller('parking-spots')
export class ParkingController {
  constructor(private readonly parkingService: ParkingService) {}

  @Get()
  findAll() {
    return this.parkingService.getAllParkingSpots();
  }
}
```

Example service:

```ts id="w8q5q8"
@Injectable()
export class ParkingService {
  constructor(
    private readonly parkingRepository: ParkingRepository,
  ) {}

  getAllParkingSpots() {
    return this.parkingRepository.findAll();
  }
}
```

This layered structure improves maintainability because each component has a clearly defined responsibility.

---

## 4.6 Integration with Prisma and PostgreSQL

The modular architecture also improves integration between Prisma ORM and PostgreSQL.

Each module can use dedicated repositories that communicate with Prisma Client. This separates database logic from business logic and improves backend abstraction.

Example repository:

```ts id="nk6w2j"
@Injectable()
export class ParkingRepository {
  constructor(private prisma: PrismaService) {}

  findAll() {
    return this.prisma.parkingSpot.findMany();
  }
}
```

This repository-based structure improves scalability because database operations remain centralized and reusable across the backend system.
(Prisma, 2026).

---

## 4.7 Benefits within Smart City Infrastructure Systems

Smart city infrastructure systems often require real-time processing, multiple datasets, and integration between different services. A modular architecture supports these requirements by improving backend flexibility.

The implemented backend architecture supports:

* parking occupancy management
* bus schedule monitoring
* device status tracking
* REST API communication
* future infrastructure expansion

Because each infrastructure domain operates within its own module, the system remains manageable even when the platform grows significantly.

According to software architecture principles, modular systems improve long-term sustainability and reduce technical debt within large-scale applications (TypeScript Documentation, 2026).

---

## 4.8 Sub-Conclusion

The modular backend architecture implemented within the Smart City ParkingSpot system significantly improves maintainability and scalability. By separating backend functionality into independent modules consisting of controllers, services, repositories, and DTOs, the system remains organized, extensible, and easier to maintain.

The architecture also supports future smart city expansion by allowing new infrastructure modules to be integrated without affecting existing functionality. Combined with NestJS, Prisma ORM, and PostgreSQL, the modular backend structure provides a scalable foundation for long-term smart city infrastructure development.

---

# 5. Code Review and Backend Evaluation
# 5.1 Introduction

Code reviews are an important part of modern software development because they improve code quality, maintainability, consistency, and scalability. Within backend development projects, code reviews help identify architectural problems, missing best practices, and potential maintainability issues before deployment.

During the development of the Smart City ParkingSpot backend, a code review was performed on several Prisma migration files, schema definitions, NestJS controllers, and Docker configurations. The review focused on improving backend consistency, API documentation, database standards, and development environment stability.

This chapter discusses the findings of the code review process and explains how the suggested improvements contributed to a more maintainable and scalable backend architecture. (Sign in · GitLab, z.d.)

# 5.2 Database Timestamp Standardization

One of the first findings during the code review was the absence of updatedAt and createdAt fields within several database tables.

Example review comment:

“Should add updatedAt as well.”

The reviewer recommended that every table should contain both timestamp fields to improve database consistency and support state tracking. (Sign in · GitLab, z.d.)

Example improved Prisma model:
```ts
model ParkingSpot {
  id         Int      @id @default(autoincrement())
  spotCode   String   @unique
  location   String
  occupied   Boolean

  createdAt  DateTime @default(now())
  updatedAt  DateTime @updatedAt
}
```

# 5.3 Prisma Schema Consistency Review

The code review also identified inconsistencies between Prisma models. Some models included timestamp fields while others did not.

Review comment:

“createdAt and updatedAt are 2 items that are kinda default for tables.”

To resolve this issue, all major database entities were updated to use a consistent schema structure.

Example updated model:
```ts
model BusSchedule {
  id          Int      @id @default(autoincrement())
  line        String
  destination String
  arrivalTime DateTime

  createdAt   DateTime @default(now())
  updatedAt   DateTime @updatedAt
}
```

Applying standardized schema conventions improves backend consistency and simplifies future maintenance when additional smart city modules are added. (Sign in · GitLab, z.d.)

# 5.4 API Documentation Improvements

Another important code review finding involved missing Swagger API documentation annotations inside the NestJS controllers.

Review comment:

“you should add @ApiResponse with the response for API documentation”

The reviewer recommended improving API documentation by adding Swagger decorators to backend endpoints. (Sign in · GitLab, z.d.)

Original controller:
```ts
@Get()
getAllParking() {
  return this.parkingService.getAllParking()
}

Improved controller:

@ApiResponse({
  status: 200,
  description: 'Returns all parking spots',
})
@Get()
getAllParking() {
  return this.parkingService.getAllParking()
}
```
# 5.5 Docker Environment Improvements

The code review also identified improvements for the Docker development environment.

Review comment:

“You can add an api docker-compose container here.”

The reviewer suggested adding the backend API container directly inside the docker-compose.yml configuration so that both the PostgreSQL database and backend API start together automatically.

Example improved Docker Compose structure:
```
services:
  db:
    image: postgres:16
    ports:
      - "5433:5432"

  api:
    build: .
    ports:
      - "3000:3000"
    depends_on:
      - db
``` 
(Sign in · GitLab, z.d.)

# 5.6 Overall Evaluation of the Code Review

The code review process improved multiple aspects of the Smart City backend architecture.

The review contributed to:

- Database consistency	Standardized timestamps
- API documentation
- Maintainability	Better code structure
- Better scalability
- Development environment	Better Docker configuration

The feedback also demonstrated the importance of collaborative software development practices within backend engineering projects.(Sign in · GitLab, z.d.)

# 6. Conclusion and Recommendations

## 6.1 Conclusion

The main research question of this document was:

**How can a scalable and maintainable database architecture be implemented for the Smart City ParkingSpot backend using PostgreSQL, Prisma ORM, and NestJS within a TypeScript environment?**

The implementation of the Smart City ParkingSpot backend demonstrates that a scalable and maintainable backend architecture can successfully be achieved through the integration of PostgreSQL, Prisma ORM, NestJS, and TypeScript.

The first sub-question focused on how Prisma ORM can be used to model and manage relational PostgreSQL databases within a NestJS backend architecture. The implementation showed that Prisma ORM provides a structured abstraction layer that simplifies relational database management through schema modelling, Prisma Client generation, and type-safe database operations. This improved maintainability, readability, and backend scalability within the smart city environment.

The second sub-question examined how database migrations and schema synchronization can be implemented using Prisma Migrate. The results demonstrated that Prisma Migrate simplifies database version control by automatically generating migration files and synchronizing the PostgreSQL database with Prisma schema definitions. This reduced manual SQL management and improved consistency during backend development.

The third sub-question analyzed how a modular backend architecture improves maintainability and scalability within smart city infrastructure systems. The implementation showed that separating backend functionality into independent modules improves organization, scalability, and separation of responsibilities. The modular NestJS architecture also allows future infrastructure extensions such as traffic monitoring, smart lighting, and environmental sensors to be integrated efficiently.

During the implementation process, several technical issues occurred related to PostgreSQL connectivity, Docker container networking, migration execution, and Prisma configuration. These issues were successfully resolved through environment configuration improvements, proper Docker setup, and Prisma schema corrections.

Overall, the implemented backend architecture provides a stable and extensible foundation for smart city infrastructure management. The combination of Prisma ORM, PostgreSQL, NestJS, and TypeScript creates a maintainable backend environment capable of supporting future smart city expansion and real-time infrastructure monitoring.

---

# 6.2 Recommendations

Although the implemented Smart City ParkingSpot backend successfully supports database management and infrastructure monitoring, several improvements can further enhance the system in future development phases.

One recommendation is the implementation of authentication and authorization mechanisms using technologies such as JWT authentication and role-based access control. This would improve backend security and restrict access to sensitive infrastructure data.

Another recommendation is the integration of real-time communication technologies such as WebSockets. This would allow parking occupancy updates and public transport schedules to be transmitted instantly to the frontend dashboard without requiring repeated HTTP requests.

By implementing these recommendations, the Smart City ParkingSpot platform can evolve into a more advanced, scalable, and production-ready smart city infrastructure system.



# Sources

* Prisma. (2026). *Prisma ORM Documentation*.Retrieved 22-5-2026. Retrieved from https://www.prisma.io/docs

* NestJS. (2026). *NestJS Official Documentation*.Retrieved 20-5-2026. Retrieved from https://docs.nestjs.com

* PostgreSQL Global Development Group. (2026). *PostgreSQL Documentation*.Retrieved 22-5-2026. Retrieved from https://www.postgresql.org/docs

* TypeScript. (2026). *TypeScript Documentation*.Retrieved 22-5-2026. Retrieved from https://www.typescriptlang.org/docs

* Docker Documentation. (2026). *Docker Official Documentation*.Retrieved 22-5-2026. Retrieved from https://docs.docker.com

* Sign in · GitLab. (2026). Retrieved 22-5-2026. Retrieved from https://gitlab.fdmci.hva.nl/studio/smart-cities/projecten/2025-2026-semester-2/city-sim-learning-group/city-smart-heaven-city-sim-learning-group/-/merge_requests/14
