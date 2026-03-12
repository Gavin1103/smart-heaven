# Research: Bus Stops and Bus Timetables in the Netherlands

Public transport in the Netherlands is organized by different authorities. The national government sets the general rules for public transport. Regional governments, such as provinces and transport regions, are responsible for organizing bus transport in their area.


Examples of transport companies in the Netherlands include:
- Arriva
- Connexxion
- Qbuzz
- GVB
- RET

These companies operate buses according to the rules set by the regional authorities. (Ministerie van Infrastructuur en Waterstaat, 2018)
---

# Management of Bus Stops

Bus stops are usually managed by the municipality. The municipality decides where bus stops are placed and is responsible for maintaining the infrastructure.

A typical bus stop often includes:
- an ABRI (bus shelter) with a roof and seating (3d model)
- a bus stop pole with route information (3d model)
- a display with bus arrival times (oled screen)
- sometimes an advertising screen (oled screen)

Some modern bus shelters also include extra features such as lighting, green roofs, or digital information screens.

# Digital Bus Timetables

Many modern bus stops have a digital display that shows the arrival times of buses. This information usually comes from a database with public transport data.

This database contains information such as:
- bus routes
- bus stop locations
- scheduled departure times
- real-time delays

The data is updated regularly so passengers can see when the next bus will arrive.

# Public Transport Data and Databases

In the Netherlands, public transport data is often shared through open data systems. One well-known system is 9292,

The 9292 system combines data from multiple transport companies and provides travel advice for users.

Another commonly used system is the GTFS standard (General Transit Feed Specification). This is an international format for public transport data.

Application in This Project

In the Smart Bus Stop project, a simplified version of this system will be created. (Bochen, 2024)

The bus stop has three main components:

Digital Time Table (OLED display)
The OLED screen shows the bus timetable. The times can come from a database or be simulated in the software.

Bus Detection Sensor (Sonar / IR sensor)
A sensor detects when a bus is approaching the stop.

Digital Advert Screen (OLED – extra)
A second screen can show advertisements or additional information.

The microcontroller (ESP32) processes the sensor data and controls the displays.

# sources
1. Ministerie van Infrastructuur en Waterstaat. (2018, 23 februari). Organisation of public transport. Mobility, Public Transport And Road Safety | Government.nl. https://www.government.nl/topics/mobility-public-transport-and-road-safety/public-transport/organisation-of-public-transport

2. Bochen, N. (2024, 20 maart). Public transportation in the Netherlands – What you need to know to get around. Adams Multilingual Recruitment. https://adamsrecruitment.com/blog/public-transportation-in-the-netherlands-what-you-need-to-know-to-get-around