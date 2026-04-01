# relational database

## 1. Introduction
This research is intended to determine which type of database is most suitable for this project. Different relational databases will be analysed in order to reach a conclusion about which relational database fits the project best.

The selection will be based on both functional and non-functional requirements, such as what data needs to be stored, how the data will be logged, and how fast the database needs to be. In addition, the requirements of the mayor will also be considered, for example whether the database needs to be connected to a front-end application.

![relationele DB](../assets/denzel/reldb.png)
(image 1: relational databse options)

## 2. What relational database are there?

A relational database is a type of database in which data points are stored and accessed in relation to each other. Relational databases are based on the relational model and provide a structured way to represent data in tables. In a relational database, each row in a table represents a record with a unique ID, which is also called a key. The columns in the table contain attributes of the data, and each record usually has a value for each attribute. This makes it easier to identify relationships between different data points. (What is a Relational Database?, n.d.)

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

For example, imagine that as a team we want to monitor when a traffic light should change from green to red. In a relational database, this information can be stored in a table with structured columns. For example, each row represents one traffic light event. The id column is the unique key, the traffic_light_id identifies the device, the current_color shows the current state, the next_color shows the upcoming state, and change_time indicates when the change will happen.


| ID | current state | current_color | next color | Time |
| :--- | :--- | :--- | :--- | :--- |
| 1 | TL_01 | green | Red | 14:30|
| 2 | TL_02 | green | Red | 14:30 |
| 3 | TL_03 | Red | Green | 14:30 |
    

This structure makes it easy to store, retrieve, and analyse timing data for smart city traffic control systems.

## 2.2 Advantages and disadvantages of relational databases
Relational databases are widely used because they store data in structured tables, which makes data easy to organize, manage, and retrieve. They ensure high data accuracy and integrity through keys, constraints, and ACID transactions, which keep data consistent even during system failures. They also provide strong security features, support complex SQL queries, and include backup and recovery options to protect data. In addition, normalization reduces redundancy, and performance optimization techniques help systems handle large datasets efficiently. 

However, relational databases also have some limitations. They use a fixed schema, which makes changes difficult when requirements evolve. Performance can decrease with very large datasets or complex joins, and scaling across multiple servers can be challenging. Designing and maintaining relational databases can also be complex and costly, especially for large systems. Furthermore, they are less suitable for unstructured data and real-time analytics, and concurrency control may slow performance when many users access the database at the same time. (GeeksforGeeks, 2025)

## 2.3 funcional requirment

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
## 2.4 Non-Functional Requirements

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
## 2.5 Project Constraints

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

# 4. Conclusion

| Database   | Open source | Multi-user support | Suitable for project |
|------------|-------------|--------------------|----------------------|
| PostgreSQL | Yes         | Yes                | Very suitable        |
| MySQL      | Yes         | Yes                | Suitable             |
| MariaDB    | Yes         | Yes                | Suitable             |
| SQL Server | No          | Yes                | Less suitable        |
| SQLite     | Yes         | Limited            | Not suitable         |

Also Based on the project requirements, PostgreSQL is the most suitable relational database. The system must store structured infrastructure data from many ESP32 tiles, support real-time monitoring through a dashboard, and allow secure multi-user access.

PostgreSQL offers strong scalability, reliability, and support for complex queries. It is also open source and works well with backend applications. Therefore, PostgreSQL is selected as the relational database for this project.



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
