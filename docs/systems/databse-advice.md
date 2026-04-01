# advice rapport for the back-end
This advisory report provides a recommendation for selecting a suitable database system for the smart city tile project. The system uses ESP32 devices to collect infrastructure data such as traffic light status and bridge activity. The database must store this data reliably and support communication with a monitoring dashboard.

The goal of this report is to recommend the most appropriate relational database based on functional and non-functional requirements.

# 1. project overview
In the prior research we looked at which type of database is most suitable for this project. Different relational databases were analysed in order to reach a conclusion about which relational database fits the project best.

The selection will be based on both functional and non-functional requirements, such as what data needs to be stored, how the data will be logged, and how fast the database needs to be. In addition, the requirements of the mayor were also considered, for example whether the database needs to be connected to a front-end application.

