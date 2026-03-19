# Research: Bus Stops and Bus Timetables in the Netherlands

Public transport in the Netherlands is organized by different authorities. The national government sets the general rules for public transport. Regional governments, such as provinces and transport regions, are responsible for organizing bus transport in their area.


Examples of transport companies in the Netherlands include:
- Arriva
- Connexxion
- Qbuzz
- GVB
- RET

These companies operate buses according to the rules set by the regional authorities. (Ministerie van Infrastructuur en Waterstaat, 2018)



## Management of Bus Stops

Bus stops are usually managed by the municipality. The municipality decides where bus stops are placed and is responsible for maintaining the infrastructure.

A typical bus stop often includes:
- an ABRI (bus shelter) with a roof and seating (3d model)
- a bus stop pole with route information (3d model)
- a display with bus arrival times (oled screen)
- sometimes an advertising screen (oled screen)

Some modern bus shelters also include extra features such as lighting, green roofs, or digital information screens.

## Digital Bus Timetables

Many modern bus stops have a digital display that shows the arrival times of buses. This information usually comes from a database with public transport data.

This database contains information such as:
- bus routes
- bus stop locations
- scheduled departure times
- real-time delays

The data is updated regularly so passengers can see when the next bus will arrive.

## How does Public Transport Data and Databases be regulated 

The "databank Nationale Data Openbaar Vervoer" (NDOV) is a central database in which all important information about public transport in the Netherlands is collected. This database contains both static information and real-time travel information.

The static information consists of scheduled timetables, while the real-time information includes, for example, delays, cancelled trips, and the current status of vehicles. As a result, the system can always provide travelers with the most up-to-date information.

The NDOV database contains data for various forms of public transport, such as buses, trams, and metros. Different types of data are stored and shared for these modes of transport.

For example, the database includes:
- scheduled timetables, indicating when vehicles are planned to operate
- real-time information about punctuality, such as delays
- information per stop, such as notifications or additional text information
- updates about changes in the operational process
- fare information, such as travel prices, used for applications like 9292.nl

These data are provided by transport companies and then centrally stored via NDOV. Other systems, such as travel apps and digital displays at bus stops, use this data to inform travelers. (NDOV, n.d.-b)

![ndov](/docs/assets/denzel/NDOV.png)
(image: who works with NDOV)




# advice raport: smart bus stop

This report explains why the Smart Bus Stop  should be included in the project. The concept is based on real public transport systems in the Netherlands and combines embedded systems with backend data processing. By doing this, the project reflects how modern smart city infrastructure works in practice.

## how will the database work?

Public transport systems in the Netherlands use centralized databases such as NDOV to manage both static and real-time data. This data is used by applications and digital displays at bus stops to inform passengers.

The proposed Smart Bus Stop is directly based on this real-world system. It simulates how:
- transport data is stored in a database
- a backend processes this data
- and a display shows the result to users

## Embedded value
The Smart Bus Stop combines several important technical concepts within one system. The ESP32 functions as an embedded system that reads sensor input, processes data, and controls output devices such as OLED displays. At the same time, a backend system is used to store and process transport data, similar to real systems like NDOV.

The addition of a bus detection sensor makes the system interactive. Instead of only showing static information, the system can respond to real-world events by detecting when a bus is approaching and updating the display accordingly.(this is a nice to have) This interaction increases the technical depth of the project and demonstrates a clear understanding of embedded systems.

## Added value to the project

The Smart Bus Stop adds significant value to the overall project because it closely resembles real-world systems used in public transport. 

It also increases the technical complexity in a meaningful way. The integration of a backend, real-time logic, and sensor interaction shows a deeper understanding of system design. At the same time, the concept remains practical and relevant, as it is based on existing smart city solutions.

## What are the cost?
The project is technically achievable within the available time and resources. All required components, such as the ESP32, OLED displays, and sensors, are already available. The backend can be implemented in a simple way, which makes the system manageable while still demonstrating the core concepts of real transport systems.

## Conclusion

The Smart Bus Stop is a valuable addition to the project because it is realistic and technically meaningful,It demonstrates how modern public transport systems work by combining databases, backend processing, and embedded systems. For these reasons, it is strongly recommended to include this feature in the project.

# sources
1. Ministerie van Infrastructuur en Waterstaat. (2018, 23 februari). Organisation of public transport. Mobility, Public Transport And Road Safety | Government.nl. https://www.government.nl/topics/mobility-public-transport-and-road-safety/public-transport/organisation-of-public-transport

2. Bochen, N. (2024, 20 maart). Public transportation in the Netherlands – What you need to know to get around. Adams Multilingual Recruitment. https://adamsrecruitment.com/blog/public-transportation-in-the-netherlands-what-you-need-to-know-to-get-around

3. NDOV. (z.d.). Vervoerregio Amsterdam. https://vervoerregio.nl/artikel/20181119-ndov

4. NDOV loket. (z.d.). https://ndovloket.nl/  