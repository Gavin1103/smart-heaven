# Smart City Tile Backend Database Selection  
## Advisory Report

**Author:** Denzel Purperhart  
**Company:** Smart Heaven  
**Function:** Backend Developer  
**Date:** May 6, 2026  
**Version:** 0.9 
**Classification:** Open  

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
   3.1 Introduction  
   3.2 Functional Requirements  
      3.2.1 Data Collection  
      3.2.2 Data Storage  
      3.2.3 Real-Time Monitoring  
      3.2.4 Manual Infrastructure Control  
      3.2.5 Device Identification  
      3.2.6 Communication  

   3.3 Non-Functional Requirements  
      3.3.1 Performance  
      3.3.2 Scalability  
      3.3.3 Reliability  
      3.3.4 Security  
      3.3.5 Compatibility  
      3.3.6 Cost Efficiency  

   3.4 Project Constraints  

4. Database Comparison  
   4.1 Introduction  
   4.2 PostgreSQL  
   4.3 MySQL and MariaDB  
   4.4 Microsoft SQL Server  
   4.5 SQLite  

5. Cost–Benefit Analysis  

6. Conclusion  

7. Recommendation  

8. References  

---

# 1. Introduction

This advisory report analyses multiple relational database management systems for the Smart City Tile backend infrastructure. The report evaluates technical requirements, scalability, reliability, cost efficiency, and compatibility with ESP32-based smart city monitoring systems (Purperhart, 2026).

The purpose of this report is to determine which relational database management system (RDBMS) is most suitable for storing and processing infrastructure data within the Smart City Tile platform.

---

## 1.1 Role and Context

This advisory report was written by Denzel Purperhart as part of the Smart City Tile project. Within this project, the role of backend infrastructure research and database selection was assigned to the author.

The Smart City Tile platform uses ESP32 devices to monitor infrastructure components such as traffic lights and bridges. These devices continuously send status updates to a backend system that stores and processes the collected data (Purperhart, 2026).

---

## 1.2 Target Audience

The target audience of this report consists of backend developers, project stakeholders, educational supervisors, and municipal partners involved in the Smart City Tile project.

The report supports decision-making regarding the implementation of a reliable and scalable relational database management system (RDBMS).

---

## 1.3 Problem Statement

The Smart City Tile platform requires a reliable database system capable of processing infrastructure updates from multiple ESP32 devices simultaneously.

Selecting an unsuitable database system may result in performance limitations, reduced scalability, inconsistent data handling, or insufficient reliability for real-time infrastructure monitoring (PostgreSQL Documentation, 2026).

Therefore, multiple relational database systems must be evaluated to determine the most suitable solution for the backend architecture.

---

## 1.4 Main Research Question

Which relational database management system is most suitable for the Smart City Tile backend infrastructure?

---

## 1.5 Sub-Questions

1. What are the functional and non functional requirements of the Smart City Tile backend?  
2. Which relational database systems are there?   
3. Which database solution provides the best cost belance?  

---


# 2. System Requirements

## 2.1 Introduction

This chapter describes the functional and non-functional requirements of the Smart City Tile backend system. These requirements are based on earlier backend research requirements for ESP32-based smart city. (Purperhart, 2026).

The Smart City Tile platform consists of multiple smart tiles equipped with ESP32 microcontrollers that collect and transmit infrastructure data such as traffic light states, bridge activity, timestamps, and device identifiers.

To determine the most suitable database management system, both functional and non-functional requirements were analysed. Here is a summry of the research from Denzel Purperhart 2026

---

## 2.2 Functional Requirements

The Functional requirements define the core functionalities needed realise the cities backend.
During the research we wanted to determine which backend functionalities are necessary to support reliable smart city  backend end infrastructure management 
Functional requirements describe what the system must do (Purperhart, 2026).

---
### 2.2.1 Data Collection

The ESP32 devices must collect infrastructure status information from smart city components such as traffic lights and bridges.

Each smart tile must transmit sensor data to the backend system together with timestamps and device identifiers (Purperhart, 2026).

---

### 2.2.2 Data Storage

The backend database must store all incoming infrastructure data in structured relational tables.

Historical data must remain available for future analysis and infrastructure monitoring.

The system must also support experiment-based measurement sessions that group infrastructure data per experiment run (Purperhart, 2026).. 

---

### 2.2.3 Real-Time Monitoring

The system must provide near real-time monitoring through a dashboard interface.

Operators must be able to view:

- traffic light states  
- bridge activity  
- railway crossing states  
- infrastructure alerts  

Real-time monitoring is important for maintaining infrastructure visibility and operational response times (Purperhart, 2026).

---

### 2.2.4 Manual Infrastructure Control

Authorized users must be able to manually change infrastructure states through the dashboard.

The backend system must send control commands to ESP32 devices and store all control actions in the database for logging purposes (Purperhart, 2026).

---

### 2.2.5 Device Identification

Each smart tile must contain a unique identifier.

The backend must recognize which ESP32 device transmitted specific infrastructure data (Purperhart, 2026).

---

### 2.2.6 Communication

ESP32 devices must communicate with the backend through Wi-Fi or another network protocol.

The backend must confirm successful receipt of infrastructure data packets to minimize data loss (Purperhart, 2026).

---

## 2.3 Non-Functional Requirements

This Section describes the non-functional requirements of the Smart City Tile backend system. Non-functional requirements describe how well the system must perform.
During the research, the non-functional requirements were analysed to determine which quality attributes are necessary to support scalable and reliable smart city backend infrastructure management (Purperhart, 2026).


---

### 2.3.1 Performance

The backend system must process incoming infrastructure data with minimal delay.
Status updates should become visible on the dashboard in near real time. (Purperhart, 2026).

---

### 2.3.2 Scalability

The system must support future expansion with additional smart tiles distributed throughout the city.

The database must handle increasing amounts of sensor data and concurrent device connections (Purperhart, 2026).

---

### 2.3.3 Reliability

The backend system must remain operational even when some ESP32 devices temporarily disconnect.

The database system must minimize data loss during communication failures(Purperhart, 2026).

---

### 2.3.4 Security

The backend infrastructure must protect infrastructure data against unauthorized access.

Authentication and access-control mechanisms are required for dashboard users and API communication (Purperhart, 2026).

---

### 2.3.5 Compatibility

The selected database system must integrate effectively with backend APIs, dashboard systems, and ESP32 communication protocols(Purperhart, 2026).

---

### 2.3.6 Cost Efficiency

The selected solution should provide strong functionality while minimizing licensing and maintenance costs.

Open-source solutions are preferred for educational and municipal deployment environments (Purperhart, 2026).

---

## 2.4 Sub-Conclusion for functional and non functional requirments

The functional and non-functional requirements demonstrate that the Smart City Tile backend system must support reliable real-time communication, structured data storage, scalability, and secure infrastructure monitoring.

The system must be capable of processing concurrent infrastructure updates from multiple ESP32 devices while maintaining performance and minimizing data loss. In addition, the selected database solution must remain cost-efficient and compatible with future smart city expansion.

Based on these requirements, the most suitable relational database management system should provide strong concurrency handling, scalability, reliability, and long-term maintainability(Purperhart, 2026).

---

# 4. Database Comparison

## 4.1 Introduction

This chapter compares multiple relational database systems based on scalability, reliability, concurrency support, maintainability, and operational costs.
The selected systems were PostgreSQL, MySQL/MariaDB, Microsoft SQL Server, and SQLite because these systems are commonly used within backend infrastructure environments and in the research from Denzel Purperhart he looked at which RDMS is most suitable for the tile city project the conclusion was that these RMDS are most suitable if you look at the requirments which where explained in the last chapter.(Purperhart, 2026).

---

## 4.2 PostgreSQL

PostgreSQL is an open-source relational database system designed for reliability, extensibility, and data integrity.

One of the most important PostgreSQL features is Multiversion Concurrency Control (MVCC). MVCC allows multiple devices and users to perform simultaneous read and write operations without blocking each other (PostgreSQL Documentation, 2026).

This functionality is highly relevant for the Smart City Tile platform because multiple ESP32 devices continuously send infrastructure updates simultaneously.

PostgreSQL also supports:

- ACID-compliant transactions  
- advanced indexing  
- extensible data types  
- strong authentication and security systems  

Additionally, PostgreSQL scales efficiently for larger infrastructure environments and supports future analytics integration (DigitalOcean, 2023).

### Sub-Conclusion

Based on the evaluated system requirements, PostgreSQL provides strong support for concurrent IoT communication and scalable infrastructure monitoring.

---

## 4.3 MySQL and MariaDB

MySQL and MariaDB are widely used relational database systems commonly integrated into web applications and dashboard systems.

These systems are known for good performance and ease of use (Oracle Corporation, 2024).

They are suitable for standard backend APIs and moderate-scale monitoring platforms.

However, compared to PostgreSQL, MySQL and MariaDB provide fewer extensibility features and less advanced concurrency handling capabilities (MariaDB.org, 2026).

### Sub-Conclusion

MySQL and MariaDB are suitable alternatives but provide fewer advanced scalability and infrastructure-oriented capabilities compared to PostgreSQL.

---

## 4.4 Microsoft SQL Server

Microsoft SQL Server is an enterprise-level relational database management system developed by Microsoft.

The platform provides advanced analytics tools, strong security integration, and extensive enterprise support (Microsoft, 2024).

SQL Server performs well in large commercial environments and supports complex reporting systems.

However, licensing costs and infrastructure requirements make SQL Server less suitable for educational projects and municipal prototype environments.

### Sub-Conclusion

Although SQL Server provides strong enterprise functionality, the operational and licensing costs make the platform less practical for the Smart City Tile project.

---

## 4.5 SQLite

SQLite is a lightweight embedded relational database system designed for low-resource environments.

The database operates using a file-based architecture and requires minimal system resources.

Although SQLite performs well in small local applications, it has important limitations regarding concurrent write operations. SQLite allows only one write operation at a time because of its file-locking mechanism (SQLite Consortium, 2024).

This limitation makes SQLite less suitable for real-time IoT backend systems where multiple ESP32 devices may send updates simultaneously.

### Sub-Conclusion

SQLite is not recommended for concurrent infrastructure monitoring systems because of scalability and concurrency limitations.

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

Because PostgreSQL is fully open source, the system does not require licensing investments (DigitalOcean, 2023).

SQLite provides minimal operational costs but does not meet the concurrency and scalability requirements of the Smart City Tile platform (SQLite Consortium, 2024).

Based on both technical and financial evaluation criteria, PostgreSQL provides the most cost-effective long-term solution.

---

# 6. Conclusion

This report answered the main research question:

> Which relational database management system is most suitable for the Smart City Tile backend infrastructure?

Based on the technical comparison and cost–benefit analysis, PostgreSQL provides the strongest overall balance between scalability, reliability, maintainability, concurrency support, and operational costs.

The sub-conclusions from the database comparison demonstrate that:

- PostgreSQL provides the strongest concurrency and scalability support.  
- MySQL and MariaDB are suitable alternatives but offer fewer advanced features.  
- Microsoft SQL Server provides enterprise-level functionality but introduces high licensing costs.  
- SQLite lacks sufficient concurrency support for real-time IoT infrastructure systems.  

PostgreSQL supports ACID-compliant transactions, MVCC concurrency control, advanced security functionality, and future scalability for smart infrastructure expansion (PostgreSQL Documentation, 2026).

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

#### Follow-Up Steps

To continue development of the Smart City Tile backend infrastructure, the following steps are recommended:

1. Set up a PostgreSQL development server environment.  
2. Design relational database schemas for infrastructure data.  
3. Develop secure API communication between ESP32 devices and the backend system.  
4. Implement authentication and authorization for dashboard users.  
5. Perform scalability and load testing with multiple ESP32 devices.  
6. Integrate dashboard monitoring and analytics functionality.  

PostgreSQL provides a future-proof solution capable of supporting additional smart infrastructure components and future analytics integrations.

---

# 8. References

DigitalOcean. (2023). *PostgreSQL features and capabilities*. Retrieved May 2, 2026, from https://docs.digitalocean.com/products/databases/postgresql/details/features/

MariaDB.org. (2026, January 28). *MariaDB server documentation*. Retrieved May 2, 2026, from https://mariadb.org/documentation/

Microsoft. (2024). *SQL Server technical documentation*. Retrieved May 2, 2026, from https://learn.microsoft.com/en-us/sql/sql-server/

Oracle Corporation. (2024). *MySQL reference manual*. Retrieved May 2, 2026, from https://dev.mysql.com/doc/

PostgreSQL Documentation. (2026, February 26). *Chapter 13. Concurrency control*. Retrieved May 6, 2026, from https://www.postgresql.org/docs/current/mvcc.html

SQLite Consortium. (2024). *Isolation in SQLite*. Retrieved May 2, 2026, from https://www.sqlite.org/isolation.html

Purperhart, D. (2026). *Relational database selection for the Smart City Tile backend*. Retrieved May 2, 2026, from https://gitlab.fdmci.hva.nl/

ERP Overzicht. (n.d.). *What is SQL Server?*. Retrieved May 6, 2026, from https://www.erpoverzicht.nl/erp-software/microsoft/sql-server

---