# relational database

<!-- TOC -->

* [Analysis: Selecting a Relational Database for the Smart City Tile Backend](#analysis-selecting-a-relational-database-for-the-smart-city-tile-backend)
  * [Introduction](#introduction)
    * [1.1 Target Audience and Stakeholder Context](#11-target-audience-and-stakeholder-context)
    * [1.2 Problem Statement: Distributed Infrastructure Data Logging](#12-problem-statement-distributed-infrastructure-data-logging)
    * [1.3 Central Research Question](#13-central-research-question)
  * [Chapter 1: Functional Requirements of the Infrastructure Monitoring System](#chapter-1-functional-requirements-of-the-infrastructure-monitoring-system)
    * [2.1 Data Collection from ESP32 Devices](#21-data-collection-from-esp32-devices)
    * [2.2 Structured Storage of Infrastructure Events](#22-structured-storage-of-infrastructure-events)
    * [2.3 Real-Time Dashboard Monitoring](#23-real-time-dashboard-monitoring)
    * [2.4 Logging Manual Infrastructure Control Actions](#24-logging-manual-infrastructure-control-actions)
    * [2.5 Device Identification and Communication Requirements](#25-device-identification-and-communication-requirements)
    * [2.6 Sub-Conclusion: Need for Structured Multi-Device Logging Support](#26-sub-conclusion-need-for-structured-multi-device-logging-support)
  * [Chapter 2: Non-Functional Requirements and Project Constraints](#chapter-2-non-functional-requirements-and-project-constraints)
    * [3.1 Performance Requirements for Real-Time Monitoring](#31-performance-requirements-for-real-time-monitoring)
    * [3.2 Scalability for City-Wide Smart Tile Deployment](#32-scalability-for-city-wide-smart-tile-deployment)
    * [3.3 Reliability and Data Integrity Through ACID Compliance](#33-reliability-and-data-integrity-through-acid-compliance)
    * [3.4 Security Requirements for Infrastructure Control Systems](#34-security-requirements-for-infrastructure-control-systems)
    * [3.5 Compatibility with ESP32 Devices and Dashboard Integration](#35-compatibility-with-esp32-devices-and-dashboard-integration)
    * [3.6 Cost Constraints and Open-Source Requirements](#36-cost-constraints-and-open-source-requirements)
    * [3.7 Sub-Conclusion: Importance of Scalable and Secure Open-Source Solutions](#37-sub-conclusion-importance-of-scalable-and-secure-open-source-solutions)
  * [Chapter 3: Comparison of Candidate Relational Database Management Systems](#chapter-3-comparison-of-candidate-relational-database-management-systems)
    * [4.1 PostgreSQL](#41-postgresql)
    * [4.2 MySQL](#42-mysql)
    * [4.3 MariaDB](#43-mariadb)
    * [4.4 Microsoft SQL Server](#44-microsoft-sql-server)
    * [4.5 SQLite](#45-sqlite)
    * [4.6 Sub-Conclusion: PostgreSQL as the Most Balanced Technical Candidate](#46-sub-conclusion-postgresql-as-the-most-balanced-technical-candidate)
  * [Chapter 4: Advantages and Limitations of Relational Databases for Infrastructure Monitoring](#chapter-4-advantages-and-limitations-of-relational-databases-for-infrastructure-monitoring)
    * [5.1 Structured Data Management and Normalization](#51-structured-data-management-and-normalization)
    * [5.2 ACID Transactions and Data Integrity](#52-acid-transactions-and-data-integrity)
    * [5.3 Multi-User Access and Security Control](#53-multi-user-access-and-security-control)
    * [5.4 Limitations in Scalability and Schema Flexibility](#54-limitations-in-scalability-and-schema-flexibility)
    * [5.5 Sub-Conclusion: Suitability of Relational Databases for Smart City Infrastructure Systems](#55-sub-conclusion-suitability-of-relational-databases-for-smart-city-infrastructure-systems)
  * [Final Recommendation: The Most Viable Option (MVO)](#final-recommendation-the-most-viable-option-mvo)
    * [Technical Justification Based on Functional Requirements](#technical-justification-based-on-functional-requirements)
    * [Technical Justification Based on Non-Functional Requirements](#technical-justification-based-on-non-functional-requirements)
    * [Selection of PostgreSQL as the Backend Database Solution](#selection-of-postgresql-as-the-backend-database-solution)
  * [Source Contribution Mapping Document](#source-contribution-mapping-document)
<!-- TOC -->

## 1. Introduction
    This research is intended to determine which type of database is most suitable for this project. Different relational databases will be analysed in order to reach a conclusion about which relational database fits the project best.

    The selection will be based on both functional and non-functional requirements, such as what data needs to be stored, how the data will be logged, and how fast the database needs to be. In addition, the requirements of the mayor will also be considered, for example whether the database needs to be connected to a front-end application.

![relationele DB](../assets/denzel/reldb.png)
(image 1: relational databse options)

## 2. What is a relational database?

A relational database is a collection of information that organizes data in predefined relationships where data is stored in one or more tables (or "relations") of columns and rows, making it easy to see and understand how different data structures relate to each other. Relationships are a logical connection between different tables, established on the basis of interaction among these tables. (What is a Relational Database?, n.d.)

Examples of relational databases include PostgreSQL, MySQL, MariaDB, Microsoft SQL Server, Oracle, and SQLite. these type of databases will be discussed in later chapter. Relational databases retrieve information using SQL queries. SQL (Structured Query Language) is used to store, retrieve, update, and manage data in relational database systems.

Examples of SQL statements and functions that are commonly used in queries include:

- SELECT – retrieves data from a table
- INSERT – adds new data to a table
- UPDATE – modifies existing data
- DELETE – removes data from a table
- WHERE – filters results based on conditions
- JOIN – combines data from multiple tables
- ORDER BY – sorts query results
- GROUP BY – groups rows with similar values
- COUNT() – counts the number of records
- MAX() / MIN() – finds highest or lowest values
- AVG() – calculates the average value

Data in relational databases can be stored, retrieved, and modified. These functions are performed through an RDBMS (Relational Database Management System).

### 2.1 How does such table look like?

Think of the relational database as a collection of spreadsheet files that help businesses organize, manage, and relate data. In the relational database model, each “spreadsheet” is a table that stores information, represented as columns (attributes) and rows (records or tuples). 

Attributes (columns) specify a data type, and each record (or row) contains the value of that specific data type. All tables in a relational database have an attribute known as the primary key, which is a unique identifier of a row, and each row can be used to create a relationship between different tables using a foreign key—a reference to a primary key of another existing table.
Say we have a trafic light system:

The TrafficLight table contains data about each traffic light device:

TrafficLight ID (primary key)
Location
Current color
Next color

In the TrafficLight table, the TrafficLight ID is the primary key that uniquely identifies each traffic light in the relational database. No other traffic light has the same ID.

The TrafficLightEvent table contains status change information about traffic lights:

Event ID (primary key)
TrafficLight ID (foreign key)
Current color
Next color
Change time

Here, the primary key that identifies a specific event is the Event ID. The system connects a traffic light to its status change events by using a foreign key that links the TrafficLight ID from the TrafficLight table.

The two tables are now related based on the shared TrafficLight ID, which means you can query both tables together to monitor infrastructure behavior. For example, a city operator could generate a report showing when a specific traffic light changed color during the day or detect unusual timing patterns in traffic light activity.

This structure makes it possible to store and analyse infrastructure data from multiple smart tiles with ESP32 devices in a structured and reliable way. Because the relationships between the tables are predefined, the system can retrieve information efficiently using SQL queries. (What Is A Relational Database (RDBMS)? | Google Cloud, z.d.)


| ID | current state | current_color | next color | Time |
| :--- | :--- | :--- | :--- | :--- |
| 1 | TL_01 | green | Red | 14:30|
| 2 | TL_02 | green | Red | 14:30 |
| 3 | TL_03 | Red | Green | 14:30 |

## 2.2 Relational database management system (RDBMS) 
Relatioan datavase managemant systems (RDBMS) is a program used to create, update, and manage relational databases. Some of the most well-known RDBMSs include MySQL, PostgreSQL, MariaDB, Microsoft SQL Server, and Oracle Database.(What Is A Relational Database (RDBMS)? | Google Cloud, z.d.)
    
## 2.3 Advantages and disadvantages of relational databases
Relational databases are flexible because tables and relationships can be added, updated, or removed without changing the whole system. They support ACID n(Atomicity, Consistency, Isolation, Durability) properties, which ensure data remains correct even if errors occur. SQL makes it easy to perform complex queries, and multiple users can access the database at the same time. They also include role-based security to control access and use normalization to reduce duplicate data and improve data integrity. (What Is A Relational Database (RDBMS)? | Google Cloud, z.d.)

However, relational databases also have some limitations. They use a fixed schema, which makes changes difficult when requirements evolve. Performance can decrease with very large datasets or complex joins, and scaling across multiple servers can be challenging. Designing and maintaining relational databases can also be complex and costly, especially for large systems. Furthermore, they are less suitable for unstructured data and real-time analytics, and concurrency control may slow performance when many users access the database at the same time. (GeeksforGeeks, 2025)

## 2.4 funcional requirment

Functional requirements describe what the system must do. 

The system consists of smart tiles with an ESP32 microcontroller that collect and send city infrastructure data (for example traffic lights and bridges) to a backend database. The system must also allow operators to manually control infrastructure using a dashboard interface.

The functional requirements are:
1. Data collection

The ESP32 must collect status data from infrastructure components such as traffic lights and bridges.
Each tile must send sensor data to the backend system.
The system must log timestamps together with each event.

2. Data storage

The backend must store all received infrastructure data in a structured database.
Historical data must remain available for later analysis.

3. Real-time monitoring

The system must display current infrastructure status on a dashboard.
Operators must be able to see which traffic lights are active.
Operators must be able to see whether a bridge is open or closed.

4. Manual control

Authorized users must be able to change infrastructure states manually via the dashboard.
The system must send control commands from the dashboard to the ESP32 devices.
Changes must be logged in the database.

5. Device identification

Each smart tile must have a unique ID.
The backend must recognize which tile sends which data.

6. Communication

ESP32 devices must communicate with the backend through Wi-Fi or another network connection.
The backend must confirm receipt of data packets.
## 2.5 Non-Functional Requirements

Non-functional requirements describe how well the system must perform.(Masters, 2020) 

These requirements are important for selecting the correct database and backend architecture.

1. Performance

The system must process incoming data with minimal delay.
Status updates should appear on the dashboard in near real time.

2. Scalability

The system must support many tiles distributed across the city.
The database must handle large volumes of incoming sensor data.

3. Reliability

The system must continue operating even if some tiles temporarily disconnect.
Data loss must be minimized during transmission.

4. Security

Only authorized users may control infrastructure components.
Communication between ESP32 devices and backend must be secured.
Stored infrastructure data must be protected from unauthorized access.

5. Compatibility

The backend must support integration with a web dashboard.
The system must support communication with embedded ESP32 hardware.

6. cost

the system must be free to use.
## 2.6 Project Constraints

There are also some technical limits that influence the system design.
The system uses ESP32 microcontrollers, so the solution must support embedded devices. The tiles communicate wirelessly with the backend system. The system must support real-time monitoring through a dashboard. It must also store structured data such as device IDs, timestamps, and infrastructure status changes.

These constraints help decide which database is the best choice for the project.

# 3 Comparison of Relational Databases

In this chapter, several relational databases are described and compared. The goal is to decide which relational database is the most suitable for the smart city tile system with ESP32 devices and a monitoring dashboard.

## 3.1 PostgreSQL

PostgreSQL is an open-source relational database system that is known for reliability, scalability, and strong support for complex queries. It supports large datasets and multiple users at the same time. PostgreSQL also provides strong data integrity through ACID transactions and advanced security features.

Because this project needs to store infrastructure data from many ESP32 tiles and support dashboard communication, PostgreSQL is a strong candidate. It is especially useful when working with structured data such as timestamps, device IDs, and status updates. (PostgreSQL: About, z.d.)


## 3.2 MySQL

MySQL is widely used in web applications and is known for good performance and easy integration with backend systems.

MySQL is suitable for systems that require fast data processing and stable performance. It also supports multiple users and structured datasets. However, compared to PostgreSQL, it has fewer advanced features for complex queries and large-scale analytics.

For this project, MySQL could be a good solution because it works well with dashboards and real-time applications.(Jackson, 2025)

## 3.3 MariaDB

MariaDB is a relational database that was developed as an improved version of MySQL. It is also open source and offers good performance and security. MariaDB is compatible with MySQL, which makes migration between the two systems easier.

MariaDB is suitable for applications that require fast data processing and reliability. It can also handle multiple device connections at the same time, which is useful for ESP32-based systems.(MariaDB.org, 2019)

## 3.4 Microsoft SQL Server

Microsoft SQL Server is a database system developed by Microsoft. It provides strong performance, security, and integration with enterprise software systems.

Although SQL Server is powerful, it requires licenses and is mainly used in large business environments. For smaller smart city projects or embedded systems, it may be less practical than open-source alternatives. (MashaMSFT, z.d.)

## 3.5 SQLite

SQLite is a lightweight relational database that runs locally inside applications. It does not require a server and is easy to set up.

However, SQLite is designed for small systems with limited users. It does not support many simultaneous connections, which makes it less suitable for projects with multiple ESP32 devices sending data at the same time. (About SQLite, z.d.)

## 3.6 6 Comparison Based on Functional and Non-Functional Requirements

To select the most suitable relational database for the smart city tile system, the databases were compared using the functional and non-functional requirements defined earlier.

### Functional Requirements Comparison

The database must store structured infrastructure data, support real-time monitoring, allow manual control logging, and handle multiple ESP32 devices sending data simultaneously.

PostgreSQL supports structured sensor data storage, strong multi-user access, and reliable logging with timestamps and device IDs. It also works well with dashboard integrations.

MySQL supports structured data storage and real-time monitoring but has fewer advanced features for handling complex infrastructure data compared to PostgreSQL.

MariaDB performs similarly to MySQL and supports multiple device connections, but it provides fewer advanced analytical capabilities.

Microsoft SQL Server supports all functional requirements but requires a license, which conflicts with the project constraint that the system must be free to use.

SQLite does not support many simultaneous connections and is therefore not suitable for multiple ESP32 devices sending data at the same time.

### Non-Functional Requirements Comparison

The system must be scalable, reliable, secure, compatible with ESP32 devices, and free to use.

PostgreSQL provides strong scalability and reliability. It supports multiple simultaneous connections and includes advanced security features. It is also open source, which meets the cost requirement.

MySQL offers good performance and compatibility with web dashboards, but it is slightly less scalable than PostgreSQL for complex systems.

MariaDB provides good performance and open-source availability, making it suitable for medium-scale infrastructure monitoring systems.

Microsoft SQL Server offers high performance and security but does not meet the cost requirement because it requires licensing.

SQLite is lightweight and free but does not meet scalability and multi-user requirements.

# 4. Conclusion

Based on the functional and non-functional requirements, PostgreSQL is the most suitable relational database for this project. The system must handle multiple ESP32 devices, support real-time monitoring through a dashboard, store structured infrastructure data, and remain scalable for future expansion. PostgreSQL meets all these requirements while also being open source and reliable. Therefore, PostgreSQL is selected as the database solution for this smart city infrastructure system.



# 4. sources
1. Wat is een relationele database? (z.d.). https://www.oracle.com/nl/database/what-is-a-relational-database/

2. GeeksforGeeks. (2025, 23 juli). RDBMS Benefits and Limitations. GeeksforGeeks. http://geeksforgeeks.org/dbms/rdbms-benefits-and-limitations/

3. Staff, R. (2024, 12 juli). What are Functional Requirements? Requirements.com. https://requirements.com/Content/What-is/what-are-functional-requirements

4. Masters, M. (2020, 20 september). What are Non Functional Requirements? Requirements.com. https://requirements.com/Content/What-is/what-are-non-functional-requirements

5. PostgreSQL: about. (z.d.). The PostgreSQL Global Development Group. https://www.postgresql.org/about/

6. Jackson, B. (2025, 1 oktober). Wat is MySQL? Een beginnersvriendelijke uitleg. Kinsta®. https://kinsta.com/nl/blog/wat-is-mysql/

7. MariaDB.org. (2019, 13 november). MariaDB Foundation - MariaDB.org. https://mariadb.org/

8. MashaMSFT. (z.d.). SQL Server Technical Documentation - SQL Server. Microsoft Learn. https://learn.microsoft.com/en-us/sql/sql-server/?view=sql-server-ver17

9. About SQLite. (z.d.). https://www.sqlite.org/about.html

10. What is a relational database (RDBMS)? | Google Cloud. (z.d.). Google Cloud. https://cloud.google.com/learn/what-is-a-relational-database