# Smart City Tile Backend Database Selection  
## Advisory Report

**Author:** Denzel  
**Institution:** [Your School Name]  
**Course:** [Course Name]  
**Date:** May 6, 2026  
**Version:** 1.0

---

# Table of Contents

1. Introduction  
   1.1 Role and Context  
   1.2 Target Audience  
   1.3 Problem Statement  
   1.4 Main Research Question  
   1.5 Sub-Questions  

2. Project Overview  

3. System Requirements  

4. Database Comparison  
   4.1 PostgreSQL  
   4.2 MySQL and MariaDB  
   4.3 Microsoft SQL Server  
   4.4 SQLite  

5. Cost–Benefit Analysis  

6. Conclusion  

7. Recommendation  

8. Societal Impact  

9. References  

10. Appendix  

---

# 1. Introduction

## 1.1 Role and Context

This advisory report was written by Denzel as part of the Smart City Tile project. Within this project, the role of backend infrastructure research and database selection was assigned to the author.

The Smart City Tile platform uses ESP32 devices to monitor infrastructure components such as traffic lights and bridges. These devices continuously send status updates to a backend system that stores and processes the collected data.

---

## 1.2 Target Audience

The target audience of this report consists of backend developers, project stakeholders, educational supervisors, and municipal partners involved in the Smart City Tile project.

The report is intended to support decision-making regarding the implementation of a reliable and scalable relational database management system (RDBMS).

---

## 1.3 Problem Statement

The Smart City Tile platform requires a reliable database system capable of processing infrastructure updates from multiple ESP32 devices simultaneously.

Selecting an unsuitable database system may result in performance limitations, reduced scalability, inconsistent data handling, or insufficient reliability for real-time infrastructure monitoring.

Therefore, an evaluation of multiple relational database systems is required to determine the most suitable solution for the backend architecture.

---

## 1.4 Main Research Question

Which relational database management system is most suitable for the Smart City Tile backend infrastructure?

---

## 1.5 Sub-Questions

1. What are the functional requirements of the Smart City Tile backend?
2. Which relational database systems are suitable for IoT infrastructure monitoring?
3. How do PostgreSQL, MySQL, Microsoft SQL Server, and SQLite compare in scalability and reliability?
4. Which database solution provides the best balance between cost, scalability, maintainability, and reliability?

---

# 2. Project Overview

The Smart City Tile project focuses on monitoring infrastructure components within a smart city environment. ESP32 devices are used to collect data from infrastructure systems such as bridges and traffic lights.

The backend system stores device identifiers, timestamps, and infrastructure status updates in a structured database environment. This information is displayed through a monitoring dashboard for operators and stakeholders.

During earlier research phases, multiple relational database management systems were analysed to determine which solution best fits the technical and operational requirements of the platform.

The evaluation focused on scalability, performance, reliability, maintainability, and compatibility with embedded IoT devices.

---
# 3. System Requirements

The system requirements for the Smart City Tile backend are based on earlier research into relational database systems and infrastructure monitoring requirements for ESP32-based smart city environments (Purperhart, 2026).

The Smart City Tile platform consists of multiple smart tiles equipped with ESP32 microcontrollers that collect and transmit infrastructure data such as traffic light states, bridge activity, timestamps, and device identifiers. The backend system must process this information reliably and make it available through a monitoring dashboard.

To determine the most suitable database management system, both functional and non-functional requirements were analysed.

---

## 3.1 Functional Requirements

Functional requirements describe what the system must do.

### 3.2 Data Collection

The ESP32 devices must collect infrastructure status information from smart city components such as traffic lights and bridges.

Each smart tile must transmit sensor data to the backend system together with timestamps and device identifiers.

---

### 3.3 Data Storage

The backend database must store all incoming infrastructure data in structured relational tables.

Historical data must remain available for future analysis and infrastructure monitoring.

The system must also support experiment-based measurement sessions that group infrastructure data per experiment run.

---

### 3.4 Real-Time Monitoring

The system must provide near real-time monitoring through a dashboard interface.

Operators must be able to view:

- traffic light states
- bridge activity
- railway crossing states
- infrastructure alerts

---

### 3.5 Manual Infrastructure Control

Authorized users must be able to manually change infrastructure states through the dashboard.

The backend system must send control commands to ESP32 devices and store all control actions in the database for logging purposes.

---

### 3.6 Device Identification

Each smart tile must contain a unique identifier.

The backend must recognize which ESP32 device transmitted specific infrastructure data.

---

### 3.7 Communication

ESP32 devices must communicate with the backend through Wi-Fi or another network protocol.

The backend must confirm successful receipt of infrastructure data packets.

---

## 3.8 Non-Functional Requirements

Non-functional requirements describe how well the system must perform.

### 3.9 Performance

The backend system must process incoming infrastructure data with minimal delay.

Status updates should become visible on the dashboard in near real time.

---

### 3.10 Scalability

The system must support future expansion with additional smart tiles distributed throughout the city.

The database must handle increasing amounts of sensor data and concurrent device connections.

---

### 3.11 Reliability

The backend system must remain operational even when some ESP32 devices temporarily disconnect.

The database system must minimize data loss during communication failures.

---

### 4. Security

Only authorized users may access dashboard control functionality.

Communication between ESP32 devices and the backend must be secured.

Infrastructure data stored in the database must be protected against unauthorized access.

---

### 5. Compatibility

The backend must support integration with:

- web dashboards
- REST APIs
- embedded ESP32 hardware
- Docker-based deployment environments

---

### 6. Cost Efficiency

The selected database solution should preferably be open source and free to use.

This is important because the Smart City Tile platform is intended for educational, research, and municipal prototype environments.

---

## 3.3 Project Constraints

Several technical constraints influence the backend architecture and database selection.

The Smart City Tile platform uses ESP32 microcontrollers with wireless communication capabilities. Because these devices continuously transmit infrastructure data, the backend database must support multiple simultaneous write operations.

The backend infrastructure is deployed using Docker containers to improve portability, maintainability, and scalability across development environments.

The system must also support structured storage of:

- device identifiers
- timestamps
- infrastructure states
- control commands
- experiment measurement sessions

These constraints were used during evaluation of the relational database management systems discussed in later chapters.

---

### Reference

Purperhart, D. (2026). *Relational database selection for the Smart City Tile backend*.

# 4. Database Comparison

Several relational database systems were evaluated for the Smart City Tile backend architecture.

---

# 4.1 PostgreSQL

PostgreSQL is an open-source relational database system designed for reliability, extensibility, and data integrity.

One of the most important PostgreSQL features is Multiversion Concurrency Control (MVCC). MVCC allows multiple devices and users to perform simultaneous read and write operations without blocking each other. (DigitalOcean, 2019)

This is highly relevant for the Smart City Tile platform because multiple ESP32 devices may continuously send infrastructure updates at the same time.

PostgreSQL also supports:

- ACID-compliant transactions
- advanced indexing
- extensible data types
- strong authentication and security systems

Additionally, PostgreSQL scales efficiently for larger infrastructure environments and supports future analytics integration.

Based on the evaluated system requirements, PostgreSQL provides strong support for concurrent IoT communication and scalable infrastructure monitoring. (Chapter 13. Concurrency Control, 2026)

---

# 4.2 MySQL and MariaDB

MySQL and MariaDB are widely used relational database systems commonly integrated into web applications and dashboard systems.

These systems are known for good performance and ease of use. They are suitable for standard backend APIs and moderate-scale monitoring platforms.

However, compared to PostgreSQL, MySQL and MariaDB provide fewer extensibility features and less advanced concurrency handling capabilities.

Although both systems remain reliable solutions for many web-based applications, PostgreSQL offers stronger scalability and infrastructure-oriented functionality for future smart city expansion.

Based on the evaluated requirements, MySQL and MariaDB are suitable alternatives but provide fewer advanced capabilities compared to PostgreSQL. (MariaDB.org, 2026), 

---

# 4.3 Microsoft SQL Server

Microsoft SQL Server is an enterprise-level relational database management system developed by Microsoft.

The platform provides advanced analytics tools, strong security integration, and extensive enterprise support.

SQL Server performs well in large commercial environments and supports complex reporting systems.

However, licensing costs and infrastructure requirements make SQL Server less suitable for educational projects, prototype environments, and municipal research deployments where open-source solutions are preferred.

Additionally, the Smart City Tile platform does not currently require the advanced enterprise integrations offered by SQL Server.

Based on the evaluated requirements and cost considerations, Microsoft SQL Server is not the most practical solution for the Smart City Tile project. (ERP Overzicht - Wat Is SQL Server?, z.d.)

---

# 4.4 SQLite

SQLite is a lightweight embedded relational database system designed for low-resource environments.

The database operates using a file-based architecture and requires minimal system resources.

Although SQLite performs well in small local applications, it has important limitations regarding concurrent write operations. SQLite allows only one write operation at a time because of its file-locking mechanism (SQLite Consortium, 2024).

This limitation makes SQLite less suitable for real-time IoT backend systems where multiple ESP32 devices may send updates simultaneously.

Additionally, SQLite provides fewer scalability options for future smart city infrastructure expansion.

Based on the evaluated requirements, SQLite is not recommended for concurrent infrastructure monitoring systems. (Isolation in SQLite, z.d.)

---

# 5. Cost–Benefit Analysis

The following comparison evaluates operational and implementation factors for each database system.

| Database System | License Costs | Hardware Costs | Maintenance Costs | Scalability | Educational Suitability |
|---|---|---|---|---|---|
| PostgreSQL | Free | Moderate | Low | High | Excellent |
| MySQL/MariaDB | Free | Moderate | Low | Medium | Good |
| Microsoft SQL Server | High | High | High | High | Limited |
| SQLite | Free | Very Low | Very Low | Low | Moderate |

PostgreSQL provides the strongest balance between scalability, reliability, and operational costs.

Because PostgreSQL is fully open source, the system does not require licensing investments. Maintenance requirements remain relatively low while still supporting advanced infrastructure applications.

Although Microsoft SQL Server provides enterprise-level functionality, implementation and licensing costs significantly increase total operational expenses.

SQLite provides minimal operational costs but does not meet the concurrency and scalability requirements of the Smart City Tile platform.

Based on both technical and financial evaluation criteria, PostgreSQL provides the most cost-effective long-term solution.

---

# 6. Conclusion

The Smart City Tile platform requires a reliable and scalable relational database system capable of handling concurrent infrastructure updates from multiple ESP32 devices.

Based on the technical comparison and cost–benefit analysis, PostgreSQL provides the strongest overall balance between scalability, reliability, maintainability, concurrency support, and operational costs.

PostgreSQL supports ACID-compliant transactions, MVCC concurrency control, advanced security functionality, and future scalability for smart infrastructure expansion.

The database system also aligns well with educational and municipal environments because it is fully open source and does not require licensing costs.

---

# 7. Recommendation

It is recommended to implement PostgreSQL as the backend database system for the Smart City Tile platform.

The database should communicate with ESP32 devices through a secure API connection and store infrastructure data using structured relational tables.

The backend architecture should include:

- device identifiers
- timestamps
- infrastructure status updates
- experiment-based measurement sessions

PostgreSQL provides a future-proof solution capable of supporting additional smart infrastructure components and future analytics integrations.

---

# 8. Societal Impact

Using PostgreSQL as the backend database improves the reliability of infrastructure monitoring systems such as traffic lights and bridges.

Reliable monitoring enables operators to respond faster to technical failures and contributes to improved traffic safety within smart city environments.

Because PostgreSQL is open source, implementation costs remain accessible for municipalities, educational institutions, and research projects.

Secure and structured storage of infrastructure data also contributes to improved system stability and protection against unauthorized access.

---

# 9. References

DigitalOcean. (2023). *PostgreSQL features and capabilities*. Retrieved May 2, 2026, from https://docs.digitalocean.com/products/databases/postgresql/details/features/

MariaDB.org. (2026, 28 januari). *MariaDB server documentation*. Retrieved May 2, 2026, from https://mariadb.org/documentation/

Microsoft. (2024). *SQL Server technical documentation*. Retrieved May 2, 2026, from https://learn.microsoft.com/en-us/sql/sql-server/

Oracle Corporation. (2024). *MySQL reference manual*. Retrieved May 2, 2026, from https://dev.mysql.com/doc/

Chapter 13. Concurrency control. (2026, 26 februari). *PostgreSQL Documentation*. Retrieved May 6, 2026, from https://www.postgresql.org/docs/current/mvcc.html

SQLite Consortium. (2024). *Isolation in SQLite*. Retrieved May 2, 2026, from https://www.sqlite.org/isolation.html

Purperhart, D. (2026). *Relational database selection for the Smart City Tile backend*. Retrieved May 2, 2026, from https://gitlab.fdmci.hva.nl/studio/smart-cities/projecten/2025-2026-semester-2/city-sim-learning-group/city-smart-heaven-city-sim-learning-group/-/blob/main/docs/systems/database-research.md?ref_type=heads\

ERP Overzicht - Wat is SQL Server? (z.d.). Retrieved May 6, 2026 https://www.erpoverzicht.nl/erp-software/microsoft/sql-server
---

