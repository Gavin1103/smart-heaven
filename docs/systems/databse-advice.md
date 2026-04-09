## Table of Contents

- [Advice rapport for the back-end](#advice-rapport-for-the-back-end)
- [1. Project Overview](#1-project-overview)
- [2. System Requirements Summary](#2-system-requirements-summary)
- [3. Considered Database Options](#3-considered-database-options)
- [4. Recommendation](#4-recommendation)
- [5. Societal Impact](#5-societal-impact)
- [6. Conclusion](#6-conclusion)

# advice rapport for the back-end
This advisory report provides a recommendation for selecting a suitable database system for the smart city tile project. The system uses ESP32 devices to collect infrastructure data such as traffic light status and bridge activity. The database must store this data reliably and support communication with a monitoring dashboard.

The goal of this report is to recommend the most appropriate relational database to the other back end developer.

# 1. project overview
In the prior research we looked at which type of database is most suitable for this project. Different relational databases were analysed in order to reach a conclusion about which relational database fits the project best.

The selection will be based on both functional and non-functional requirements, such as what data needs to be stored, how the data will be logged, and how fast the database needs to be. In addition, the requirements of the mayor were also considered, for example whether the database needs to be connected to a front-end application.

# 2. System Requirements Summary

The smart city tile system uses ESP32 devices to collect infrastructure data such as traffic light status, bridge activity, timestamps, and device IDs. This data is sent to a backend system where it is stored and displayed on a monitoring dashboard.

The database must:

- store structured infrastructure data from multiple ESP32 devices
- support real-time monitoring through a dashboard
- allow manual control of infrastructure components
- handle multiple simultaneous device connections
- provide secure access for authorized users
- remain scalable for future expansion
- be free to use (open source)

These requirements were used to determine the most suitable database solution.

# 3. Considered Database Options

Based on the research, several relational database systems were evaluated, including PostgreSQL, MySQL, MariaDB, Microsoft SQL Server, and SQLite.

PostgreSQL provides strong scalability, reliability, and support for complex queries.

MySQL and MariaDB offer good performance and integration with web-based applications.

Microsoft SQL Server provides advanced enterprise features but requires licensing costs.

SQLite is lightweight but does not support many simultaneous device connections.

Based on these characteristics, PostgreSQL was identified as the most suitable solution.

# 4. Recommendation

It is recommended to use PostgreSQL as the database system for the smart city tile backend.

PostgreSQL supports structured data storage for infrastructure monitoring and can handle multiple ESP32 devices sending data at the same time. It also provides strong reliability through ACID compliance and supports secure multi-user access for dashboard operators.

In addition, PostgreSQL is open source, which means there are no licensing costs. This makes it suitable for municipal or educational smart city projects.

Because the system may expand in the future with additional smart tiles and infrastructure components, PostgreSQL provides a scalable and future-proof solution.

# 5. Societal Impact

Using PostgreSQL as the backend database improves the reliability of infrastructure monitoring systems such as traffic lights and bridges. This helps city operators respond faster to technical problems and improves traffic safety.

Because PostgreSQL is open source, it also reduces implementation costs for municipalities. This makes the system more accessible for public-sector projects.

Secure data storage also helps protect infrastructure information from unauthorized access, which is important for public safety and system stability.

# 6. conclusion

It is recommended to implement PostgreSQL that communicates with ESP32 devices through a secure API connection.

The database should store device IDs, timestamps, and infrastructure status updates in structured tables. In the future, the system can be expanded with additional analytics features to support predictive maintenance of city infrastructure.
