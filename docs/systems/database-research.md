# relational database

## 1. Introduction
This research is intended to determine which type of database is most suitable for this project. Different relational databases will be analysed in order to reach a conclusion about which relational database fits the project best.

The selection will be based on both functional and non-functional requirements, such as what data needs to be stored, how the data will be logged, and how fast the database needs to be. In addition, the requirements of the mayor will also be considered, for example whether the database needs to be connected to a front-end application.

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

### 2.1 What does such a table look like?

For example, imagine that as a team we want to monitor when a traffic light should change from green to red. In a relational database, this information can be stored in a table with structured columns. For example, each row represents one traffic light event. The id column is the unique key, the traffic_light_id identifies the device, the current_color shows the current state, the next_color shows the upcoming state, and change_time indicates when the change will happen.


| ID | current state | current_color | next color | Time |
| :--- | :--- | :--- | :--- | :--- |
| 1 | TL_01 | green | Red | 14:30|
| 2 | TL_02 | green | Red | 14:30 |
| 3 | TL_03 | Red | Green | 14:30 |
    

This structure makes it easy to store, retrieve, and analyse timing data for smart city traffic control systems.

## 2.2 voordelen en nadelen van rationele databases



## .. sources
1. Wat is een relationele database? (z.d.). https://www.oracle.com/nl/database/what-is-a-relational-database/



