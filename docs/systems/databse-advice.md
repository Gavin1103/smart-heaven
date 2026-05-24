# Advisory Report for Backend Database Selection  
**Made by:** Denzel Purperhart  
**Date:** May 21, 2026  
**Company:** Smart heaven
**Version:** 0.9
**Subject:** Advisory report for the backend database selection for Smart Heaven
**Classification:** Intern

---

# Table of Contents

<<<<<<< HEAD
1. Introduction  
   1.1 Role and Context  
   1.2 Target Audience  
   1.3 Main Research Question  
2. Project Overview  
   2.1 Sub-conclusion  
3. System Requirements  
   3.1 Sub-conclusion  
4. Considered Database Options  
   4.1 PostgreSQL  
   4.2 MySQL and MariaDB  
   4.3 Microsoft SQL Server  
   4.4 SQLite  
   4.5 Sub-conclusion  
5. Societal Impact  
   5.1 Sub-conclusion  
6. Conclusion  
7. Recommendation  
8. Sources  
=======
**Made by:** Denzel Purperhart
**Date:** April 2, 2026
**Subject:** Advice document for the backend for smart heaven.
1. [Introduction: Advisory Report for the Backend Database Selection](#1-introduction-advisoryreport-for-the-backend-database-selection)
2. [Project Overview](#2-project-overview)
3. [System Requirements Summary](#3-system-requirements-summary)
4. [Considered Database Options](#4-considered-database-options)
   - [PostgreSQL](#postgresql)
   - [MySQL and MariaDB](#mysql-and-mariadb)
   - [Microsoft SQL Server](#microsoft-sql-server)
   - [SQLite](#sqlite)
5. [Recommendation](#5-recommendation)
6. [Societal Impact](#7-societal-impact)
7. [Conclusion](#8-conclusion)
8. [sources]((#9-Sources))
>>>>>>> main

---

# 1. Introduction

Smart city systems depend on reliable and scalable backend infrastructures to process and store real-time infrastructure data. The Smart City Tile platform uses ESP32 devices to monitor infrastructure components such as traffic lights and bridges. These devices continuously send status updates to a centralized backend system that communicates with monitoring dashboards and control systems (Purperhart, 2026).

Selecting a suitable relational database management system (RDBMS) is important because the backend infrastructure must support concurrent device communication, reliable data storage, scalability, and long-term maintainability (PostgreSQL Documentation, 2026).

This advisory report evaluates multiple relational database management systems to determine which solution is most suitable for the Smart City Tile backend architecture.

---

## 1.1 Role and Context

This advisory report was written by Denzel Purperhart as part of the Smart City Tile project. Within this project, the role of backend infrastructure research and database selection was assigned to the author.

The Smart City Tile platform focuses on monitoring smart city infrastructure using ESP32 microcontrollers connected to a centralized backend environment. The backend infrastructure must process infrastructure data efficiently while maintaining reliable and secure communication between devices and monitoring systems (Purperhart, 2026).

---

## 1.2 Target Audience

The target audience of this report consists of backend developers, project stakeholders, educational supervisors, and municipal partners involved in the Smart City Tile project.

The report supports decision-making regarding the implementation of a reliable and scalable relational database management system suitable for smart city infrastructure environments.

---

## 1.3 Main Research Question

The Smart City Tile platform requires a backend database system capable of processing infrastructure updates from multiple ESP32 devices simultaneously. Selecting an unsuitable database system may result in performance limitations, reduced scalability, inconsistent data handling, and insufficient reliability for real-time infrastructure monitoring (PostgreSQL Documentation, 2026).

To determine the most suitable database solution, the following main research question was defined:

Which relational database management system is most suitable for the backend architecture of the Smart City Tile platform considering scalability, reliability, concurrency, and maintainability requirements?

To answer this question, the following sub-questions were formulated:

1. What backend requirements does the Smart City Tile platform have?
2. Which relational database systems meet these requirements?
3. How do PostgreSQL, MySQL/MariaDB, Microsoft SQL Server, and SQLite compare in terms of concurrency, scalability, and reliability?
4. Which database solution best supports future smart city expansion?

This report evaluates several relational database systems and provides a recommendation based on technical and operational requirements.

---

# 2. Project Overview

This chapter explains the architecture and operational purpose of the Smart City Tile platform. It describes how ESP32 devices communicate with the backend infrastructure and which operational requirements influence the database selection process.

The Smart City Tile platform is designed to collect and monitor infrastructure data using ESP32 devices integrated into a smart city environment. These devices monitor infrastructure components such as traffic lights and bridges and continuously send status updates to a centralized backend system (Purperhart, 2026).

The backend infrastructure must process incoming device communication efficiently while maintaining reliable and secure communication with monitoring dashboards and APIs. During earlier research, multiple relational database systems were analysed to determine which solution best fits the project requirements (Purperhart, 2026).

The evaluation focused on several technical and operational criteria:

- scalability
- performance
- concurrency support
- reliability
- maintainability
- compatibility with IoT devices

These criteria are important because the backend system may eventually support multiple smart city components operating simultaneously within a municipal infrastructure environment (Purperhart, 2026).

---

## 2.1 Sub-conclusion

The Smart City Tile platform requires a backend infrastructure capable of processing continuous infrastructure updates, secure communication, and scalable data handling. These operational requirements directly influence the selection of the database management system.

---

# 3. System Requirements

This chapter describes the functional and non-functional requirements that the backend database system must support within the Smart City Tile platform.

The backend database must support structured and reliable storage of infrastructure status updates received from ESP32 devices. In addition to standard device communication, the Smart City Tile platform also uses experiment-based measurement sessions that group infrastructure data per experiment run (Purperhart, 2026).

Because multiple devices may send updates simultaneously, the database system must support concurrent read and write operations without causing conflicts or performance issues (PostgreSQL Documentation, 2026).

The system must also maintain transactional consistency to ensure that infrastructure data remains reliable during communication failures or simultaneous device interactions (PostgreSQL Global Development Group, 2024).

Furthermore, the database should support future scalability because additional smart tiles and infrastructure components may be integrated into the platform in future development phases.

The following requirements were identified as most important:

- reliable storage of infrastructure data
- support for concurrent device communication
- scalability for future expansion
- secure backend integration
- maintainability and long-term stability
- compatibility with dashboard applications and APIs

These requirements were used to evaluate the selected relational database systems (Purperhart, 2026).

---

## 3.1 Sub-conclusion

The backend database must support concurrent communication, transactional consistency, scalability, and secure API integration. These requirements reduce the suitability of lightweight database systems such as SQLite for large-scale smart city deployments.

---

# 4. Considered Database Options

This chapter evaluates several relational database management systems that could potentially support the Smart City Tile backend architecture. Each system was analysed based on scalability, concurrency support, reliability, maintainability, and suitability for IoT communication environments.

---

## 4.1 PostgreSQL

PostgreSQL is an open-source relational database management system designed for reliability, extensibility, and strong data integrity. The system supports ACID-compliant transactions and uses Multiversion Concurrency Control (MVCC), which allows multiple users and devices to perform simultaneous read and write operations without blocking each other (PostgreSQL Global Development Group, 2024).

These characteristics make PostgreSQL highly suitable for real-time infrastructure monitoring systems where multiple ESP32 devices continuously send status updates to the backend.

In addition, PostgreSQL supports advanced indexing, extensible data types, strong authentication mechanisms, and analytical extensions that improve scalability and maintainability within smart city environments (DigitalOcean, 2023; PostgreSQL Global Development Group, 2024).

Because the Smart City Tile platform may expand in the future, PostgreSQL provides a flexible and future-proof solution capable of handling larger workloads and analytical integrations.

---

## 4.2 MySQL and MariaDB

MySQL and MariaDB are widely used relational database systems known for strong performance and efficient integration with web applications and backend APIs.

Both systems are commonly used in dashboard-based monitoring systems and support structured infrastructure data storage (Oracle Corporation, 2024; MariaDB Foundation, 2026).

MariaDB is a community-developed fork of MySQL and provides several open-source optimizations. However, compared to PostgreSQL, both systems provide fewer extensibility and analytical capabilities for complex backend environments (Oracle Corporation, 2024).

Although MySQL and MariaDB can support concurrent operations, PostgreSQL generally provides stronger concurrency handling and transactional flexibility for systems requiring frequent simultaneous updates from multiple IoT devices.

As a result, MySQL and MariaDB are suitable alternatives but provide fewer advantages for future smart city scalability and advanced backend analysis.

---

## 4.3 Microsoft SQL Server

Microsoft SQL Server is an enterprise-level relational database management system that offers advanced analytics, security, reporting, and integration services (Microsoft, 2024).

The system provides strong transactional consistency and reliable concurrency handling. In addition, SQL Server integrates effectively with Microsoft development environments and cloud services.

However, licensing and infrastructure costs make SQL Server less suitable for educational projects, municipal prototypes, and research-based smart city implementations where open-source solutions are preferred (ERP Overzicht, n.d.).

Although SQL Server provides strong enterprise functionality, the additional costs and infrastructure complexity reduce its practicality for the Smart City Tile project.

---

## 4.4 SQLite

SQLite is a lightweight embedded relational database system designed for low-resource and standalone environments. The database requires minimal configuration and is commonly used in mobile and embedded systems.

Despite these advantages, SQLite uses a file-based locking mechanism that allows only one write operation at a time. This limitation reduces performance in systems where multiple devices attempt to send simultaneous updates (SQLite Consortium, 2024).

Because the Smart City Tile platform relies on continuous concurrent communication between multiple ESP32 devices, SQLite does not provide sufficient scalability or concurrency support for the backend infrastructure.

As a result, SQLite is less suitable for real-time smart city backend systems requiring reliable multi-device communication.

---

## 4.5 Sub-conclusion

Although all evaluated database systems provide relational database functionality, PostgreSQL provides the strongest balance between scalability, concurrency support, extensibility, and long-term maintainability for the Smart City Tile backend architecture.

---

# 5. Societal Impact

This chapter explains how the selected database solution may influence smart city infrastructure management and public-sector digital systems.

Using PostgreSQL as the backend database improves the reliability and stability of infrastructure monitoring systems such as traffic lights and bridges. Reliable monitoring enables operators to respond more quickly to technical failures and contributes to improved traffic safety within smart city environments.

Because PostgreSQL is open source, implementation and maintenance costs remain relatively low. This improves accessibility for municipalities, educational institutions, and research organizations that want to implement smart infrastructure solutions.

Secure and structured storage of infrastructure data also contributes to system stability and protection against unauthorized access. These factors are important because public-sector infrastructure systems require reliable and secure digital communication environments.

Furthermore, scalable backend systems support future smart city innovations that can improve traffic management, infrastructure maintenance, and urban sustainability.

---

## 5.1 Sub-conclusion

A reliable and scalable database system contributes to safer and more efficient smart city infrastructure management. PostgreSQL supports these goals through stable performance, secure data storage, and cost-efficient implementation.

---

# 6. Conclusion

The main research question of this report was:

> Which relational database management system is most suitable for the backend architecture of the Smart City Tile platform considering scalability, reliability, concurrency, and maintainability requirements?

The Smart City Tile platform requires a relational database system capable of handling structured infrastructure data, concurrent communication between multiple ESP32 devices, and reliable backend integration.

The analysis showed that PostgreSQL, MySQL/MariaDB, Microsoft SQL Server, and SQLite all provide relational database functionality. However, the systems differ significantly in scalability, concurrency handling, maintainability, and suitability for IoT backend environments.

PostgreSQL provides the strongest concurrency support because MVCC prevents read-write conflicts during simultaneous device communication (PostgreSQL Global Development Group, 2024).

In comparison, SQLite lacks sufficient concurrent write support, while SQL Server introduces unnecessary licensing complexity for this project.

PostgreSQL also best supports future smart city expansion because the system is scalable, extensible, and compatible with analytical and monitoring integrations.

Based on the evaluated technical requirements and database comparison, PostgreSQL is the most suitable database management system for the Smart City Tile backend architecture.

The database system provides reliable concurrent communication handling, strong transactional consistency, scalability, and cost-efficiency while remaining suitable for future smart city infrastructure expansion.

---

# 7. Recommendation

Based on the evaluated requirements and technical comparison, PostgreSQL is recommended as the database management system for the Smart City Tile backend architecture.

PostgreSQL provides strong concurrency support, scalability, transactional reliability, and long-term maintainability. These characteristics make the system highly suitable for smart city infrastructure environments where multiple ESP32 devices continuously send infrastructure updates.

## Follow-up Steps

To successfully implement PostgreSQL within the Smart City Tile platform, the following follow-up steps are recommended:

1. Design and implement the relational database schema for infrastructure data storage.
2. Integrate monitoring and logging tools to detect backend performance issues.
3. Expand the backend architecture with analytical features for predictive infrastructure maintenance.

These implementation steps will support the development of a reliable, scalable, and future-proof smart city backend infrastructure.

---

# 8. Sources

DigitalOcean. (2023). *PostgreSQL features and capabilities*. Retrieved May 2, 2026, from https://docs.digitalocean.com/products/databases/postgresql/details/features/

ERP Overzicht. (n.d.). *What is SQL Server?* Retrieved May 6, 2026, from https://www.erpoverzicht.nl/erp-software/microsoft/sql-server

MariaDB Foundation. (2026). *MariaDB server documentation*. Retrieved May 2, 2026, from https://mariadb.org/documentation/

Microsoft. (2024). *SQL Server technical documentation*. Retrieved May 2, 2026, from https://learn.microsoft.com/en-us/sql/sql-server/

Oracle Corporation. (2024). *MySQL reference manual*. Retrieved May 2, 2026, from https://dev.mysql.com/doc/

PostgreSQL Documentation. (2026). *Chapter 13. Concurrency control*. Retrieved May 6, 2026, from https://www.postgresql.org/docs/current/mvcc.html

PostgreSQL Global Development Group. (2024). *Multiversion concurrency control (MVCC)*. Retrieved May 2, 2026, from https://www.postgresql.org/docs/current/mvcc.html

Purperhart, D. (2026). *Relational database selection for the Smart City Tile backend*. Retrieved May 2, 2026, from https://gitlab.fdmci.hva.nl/

SQLite Consortium. (2024). *Isolation in SQLite*. Retrieved May 2, 2026, from https://www.sqlite.org/isolation.html\

Oud-Medewerker, & Oud-Medewerker. (2026, 5 maart). Informatieclassificatie & labeling, moet dat? Retrieved May 2, 2026 from https://www.ictrecht.nl/blog/informatieclassificatie-labeling-moet-dat