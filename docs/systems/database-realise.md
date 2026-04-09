# Smart Heaven Backend – Database Implementation Documentation

<!-- TOC -->

* [Smart Heaven Backend – Database Implementation Documentation](#smart-heaven-backend--database-implementation-documentation)

  * [1. Introduction](#1-introduction)
  * [2. Purpose of the Implementation](#2-purpose-of-the-implementation)
  * [3. Technologies Used](#3-technologies-used)
  * [4. Database Design](#4-database-design)
  * [5. Docker Database Setup](#5-docker-database-setup)
  * [6. Connection with pgAdmin](#6-connection-with-pgadmin)
  * [7. Node.js Backend Connection](#7-nodejs-backend-connection)

    * [7.1 Explanation of the server.js Backend Implementation](#71-explanation-of-the-serverjs-backend-implementation)
    * [7.2 Importing Required Libraries](#72-importing-required-libraries)
    * [7.3 Creating the Overview Data Endpoint](#73-creating-the-overview-data-endpoint)
    * [7.4 Starting the Server](#74-starting-the-server)
  * [8. API Endpoints](#8-api-endpoints)
  * [9. Frontend Connection](#9-frontend-connection)
  * [10. Problems and Solutions During Implementation](#10-problems-and-solutions-during-implementation)
  * [11. Implementation Results](#11-implementation-results)
  * [12. Possible Future Extensions](#12-possible-future-extensions)
  * [13. Sources](#13-sources)

---

# 1. Introduction

This document describes the implementation of the backend database infrastructure for the **Smart Heaven project**. The goal of this implementation was to set up a scalable PostgreSQL database capable of registering and managing infrastructure components within a smart city environment through a backend API.

Within this project, multiple smart infrastructure systems are supported, including:

* smart parking system
* smart traffic light system
* smart bridge system
* railway crossing system

The database runs inside a Docker container to ensure a reproducible and portable development environment. Additionally, a simple Node.js API was developed to retrieve data from the database and make it available to a frontend dashboard.

---

# 2. Purpose of the Implementation

The purpose of this implementation was to:

* set up a PostgreSQL database in Docker
* implement an ERD structure
* create database tables
* connect the Node.js backend to PostgreSQL
* retrieve data from the database
* display data on a simple frontend page
* test database connectivity through API routes

These steps form the foundation for further expansion toward a complete smart city dashboard.

---

# 3. Technologies Used

The following technologies were used in this implementation:

| Technology | Purpose                       |
| ---------- | ----------------------------- |
| PostgreSQL | relational database           |
| Docker     | database containerization     |
| pgAdmin    | database management interface |
| Node.js    | backend API                   |
| Express.js | REST routing                  |
| HTML       | simple frontend visualization |

---

# 4. Database Design

The database was designed according to relational modeling principles using:

* primary keys (PK)
* foreign keys (FK)
* normalization
* crow’s foot ERD notation

The structure supports logging and monitoring of infrastructure components within the smart city environment.

The following tables were implemented:

* device
* infrastructure
* traffic_light
* bridge
* railway_crossing
* parking_spot
* event
* users
* control_command

Together, these tables form the core of the smart city backend system.

---

# 5. Docker Database Setup

The PostgreSQL database runs inside a Docker container so that:

* local installation is not required
* configuration remains reproducible
* deployment becomes easier
* multiple developers can use the same environment

The container was started with:

```
docker run --name pg-tutorial \
-e POSTGRES_PASSWORD=denzel \
-p 5432:5432 \
-d postgres
```

PostgreSQL is then available at:

```
localhost:5432
```

---

# 6. Connection with pgAdmin

Within this project, pgAdmin was used as a graphical management interface for the PostgreSQL database running inside Docker. This interface allowed tables to be inspected, queries to be executed, and test data to be inserted without using the terminal.

The database connection used the following settings:

```
host: localhost
port: 5432
user: postgres
password: denzel
database: smartheaven
```

Using this configuration, pgAdmin successfully connected to the PostgreSQL instance running inside Docker. Tables could then be created and modified, and test data could be inserted to verify backend functionality. SQL queries were also executed to confirm that the database structure matched the previously designed ERD model.

---

# 7. Node.js Backend Connection

The backend of the system was implemented using Node.js with the Express framework. Communication with PostgreSQL was handled using the **pg** library, which allows SQL queries to be executed from the server.

The database connection was created using a connection pool:

```
const { Pool } = require("pg");

const pool = new Pool({
  user: "postgres",
  host: "localhost",
  database: "smartheaven",
  password: "denzel",
  port: 5432,
});
```

This configuration connects the backend server to the Docker PostgreSQL database.

---

## 7.1 Explanation of the server.js Backend Implementation

The backend server connects the PostgreSQL database to the frontend interface. It provides API routes that allow the dashboard to retrieve infrastructure data from the database.

---

## 7.2 Importing Required Libraries

Several libraries are imported at the beginning of the backend file:

```
express
cors
path
pg
```

These libraries enable server creation, cross-origin communication, file handling, and database connectivity.

Middleware is then configured to:

* accept JSON requests
* allow frontend-backend communication
* serve static HTML files

This setup allows the browser to automatically load `index.html` when visiting the server.

---

## 7.3 Creating the Overview Data Endpoint

An endpoint retrieves all rows from the device table:

```
GET /overview-data
```

This endpoint executes a query on the database and returns the result as JSON so it can be displayed on the frontend page.

---

## 7.4 Starting the Server

The backend server runs on port 3000:

```
http://localhost:3000
```

After starting the server, the frontend becomes accessible and API routes are available.

---

# 8. API Endpoints

Several API endpoints were implemented to test database connectivity and provide data to the frontend.

The main endpoint:

```
/overview-data
```

executes:

```
SELECT * FROM public.device;
```

The results are returned as JSON and displayed in the dashboard.

---

# 9. Frontend Connection

A simple HTML frontend was created to test the backend functionality. It consists of two pages:

* index.html (start page)
* overview.html (database overview page)

The overview page retrieves data from the backend using a fetch request to:

```
/overview-data
```

and displays it in the browser.

---

# 10. Problems and Solutions During Implementation

Several technical issues occurred during implementation.

One issue was that Node.js initially connected to a different PostgreSQL instance than pgAdmin. This was resolved by verifying the active database using:

```
SELECT current_database();
```

Another issue occurred because Docker container IP addresses change dynamically. Initially, connections were attempted using internal container IP addresses such as:

```
172.17.x.x
```

This caused unstable connections. The solution was to always connect using:

```
localhost
```

A third issue occurred when Docker did not automatically restart after rebooting the computer. The database temporarily became unavailable. This was resolved using:

```
docker start pg-tutorial
```

A fourth issue occurred when the frontend received HTML instead of JSON. This was caused by calling the wrong endpoint. Updating the fetch request to:

```
/overview-data
```

resolved the problem.

---

# 11. Implementation Results

After completing the implementation, the system functions as intended. The PostgreSQL database runs inside Docker and can be managed using pgAdmin. The Node.js backend successfully connects to the database and provides data through REST endpoints. This data can then be retrieved and displayed on the frontend.

This provides a solid foundation for further development of the Smart Heaven backend system.

---

# 12. Possible Future Extensions

In a future development phase, the system can be extended with additional functionality such as:

* operator authentication
* infrastructure event logging
* real-time status updates
* advanced dashboard visualizations
* automatic device monitoring
* REST-based control commands

These extensions will support further development toward a complete smart city management platform.

---


# 13. Sources

1. PostgreSQL Documentation
   https://www.postgresql.org/docs/

2. Node-postgres Documentation
   https://node-postgres.com/

3. Eslam (2023) – Connecting PostgreSQL to Express
   https://dev.to/pyies/how-to-connect-a-postgres-database-to-express-a-step-by-step-guide-4hm3

4. Rascia (2026) – CRUD REST API with Node.js and PostgreSQL
   https://blog.logrocket.com/crud-rest-api-node-js-express-postgresql/

5. Docker Documentation
   https://docs.docker.com/guides/nodejs/develop/

6. Smoljames (2023) – CRUD API with Docker + Node.js + PostgreSQL
   https://www.youtube.com/watch?v=sDPw2Yp4JwE
