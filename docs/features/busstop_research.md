# Smart City Busstop research

**Title:** Smart City Busstop research
**Made by:** Denzel Purperhart  
**Date:** 3-6-2026  
**Classification:** open
**Client:** Geralt Stap
**Company:** Smartheaven 
**Subject:** Database implementation with the busstop

<!-- TOC -->

* [1. Introduction](#1-introduction)
  * [1.1 Problem Statement](#11-problem-statement)
  * [1.2 Main Research Question](#12-main-research-question)
  * [1.3 Sub Questions](#13-sub-questions)

* [2. Bus Stops and Bus Timetables in the Netherlands](#2-bus-stops-and-bus-timetables-in-the-netherlands)
  * [2.1 Sub-Conclusion](#21-sub-conclusion)

* [3. Management of Bus Stops](#3-management-of-bus-stops)
  * [3.1 Sub-Conclusion](#31-sub-conclusion)

* [4. Digital Bus Timetables](#4-digital-bus-timetables)
  * [4.1 Sub-Conclusion](#41-sub-conclusion)

* [5. Public Transport Data and Database Regulation](#5-public-transport-data-and-database-regulation)
  * [5.1 Sub-Conclusion](#51-sub-conclusion)

* [6. Cost of a Bus Stop](#6-cost-of-a-bus-stop)
  * [6.1 Sub-Conclusion](#61-sub-conclusion)

* [7. Safety Regulations](#7-safety-regulations)
  * [7.1 Sub-Conclusion](#71-sub-conclusion)

* [8. Conclusion](#8-conclusion)

* [9. Recommendations](#9-recommendations)

* [10. Sources](#10-sources)

# 1. Introduction

Public transport is an essential part of the Dutch transportation infrastructure. Every day, millions of passengers rely on buses to travel between cities, schools, workplaces, and other destinations. To support these services, both physical infrastructure and digital information systems are required.

Bus stops provide passengers with a safe and accessible location to board and exit buses, while digital timetable systems provide information about routes, departure times, and delays. These systems depend on centralized databases that collect and distribute public transport information from various transport operators.

As smart city technologies continue to develop, digital bus stop systems play an increasingly important role in improving mobility, accessibility, and passenger experience. Understanding how bus stops, digital timetable systems, and public transport databases are organized helps explain how modern public transport services operate and support urban mobility.

## 1.1 Problem Statement

Modern public transport systems depend on accurate and reliable information regarding bus routes, departure times, delays, and service disruptions. Passengers increasingly rely on digital information systems to plan their journeys and receive real-time updates. To ensure efficient public transport operations, bus stop infrastructure and digital timetable systems must be properly organized, maintained, and supported by reliable databases.

Understanding how these systems operate is important for the development of smart city solutions that improve mobility, accessibility, safety, and sustainability within urban environments.

## 1.2 Main Research Question

How are bus stops and digital bus timetable systems organized and managed within the Dutch public transport infrastructure?

## 1.3 Sub Questions

1. How are bus transport services organized and regulated in the Netherlands?
2. How are bus stops designed, managed, and maintained within Dutch municipalities?
3. How do digital bus timetable systems collect, process, and display public transport information?
4. How does the NDOV database support the distribution of public transport data in the Netherlands?
5. What are the costs and safety requirements associated with modern bus stop infrastructure?
6. What societal impact do digital bus stop systems and public transport data have on accessibility, mobility, and sustainability?



# 2. Bus Stops and Bus Timetables in the Netherlands
This chapter examines how responsibilities for public transport are divided between the national government, regional transport authorities, municipalities, and transport operators.

Public transport in the Netherlands is organized by different authorities. The national government sets the general rules for public transport. Regional governments, such as provinces and transport regions, are responsible for organizing bus transport in their area.


Examples of transport companies in the Netherlands include:
- Arriva
- Connexxion
- Qbuzz
- GVB
- RET

These companies operate buses according to the rules set by the regional authorities. (Ministerie van Infrastructuur en Waterstaat, 2018)

### 2.1 Sub-Conclusion

The Dutch public transport system is organized through cooperation between governmental authorities and transport operators. This structure ensures that bus services are coordinated efficiently while maintaining national standards and regional flexibility.



# 3. Management of Bus Stops
This chapter investigates the physical infrastructure of bus stops, including shelters, information poles, seating facilities, lighting, and maintenance responsibilities.

Bus stops are usually managed by the municipality. The municipality decides where bus stops are placed and is responsible for maintaining the infrastructure.


A typical bus stop often includes:
- an ABRI (bus shelter) with a roof and seating (3d model)
- a bus stop pole with route information (3d model)
- a display with bus arrival times (oled screen)
- sometimes an advertising screen (oled screen)

Some modern bus shelters also include extra features such as lighting, green roofs, or digital information screens.

### 3.1 Sub-Conclusion

Bus stops are primarily managed by municipalities and serve as essential public infrastructure. Their design focuses on accessibility, passenger comfort, safety, and support for public transport operations.


# 4. Digital Bus Timetables
This chapter explains how timetable information is collected from transport operators and displayed to passengers through digital information systems and bus stop displays.

Many modern bus stops have a digital display that shows the arrival times of buses. This information usually comes from a database with public transport data.

This database contains information such as:
- bus routes
- bus stop locations
- scheduled departure times
- real-time delays

The data is updated regularly so passengers can see when the next bus will arrive.

![busstop](../assets/denzel/busstopexample.png)
image 1: busstop example

## 4.1 sub-conclusion

Digital timetable systems improve passenger experience by providing accurate and up-to-date travel information. Real-time updates allow travelers to make informed decisions regarding their journeys.


# 5. How does Public Transport Data and Databases be regulated 
This chapter examines the role of the National Public Transport Data Database (NDOV) in collecting, storing, and distributing transport information to external systems and applications.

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

![NDOV](../assets/denzel/NDOV.png)
(image2 : who works with NDOV)
### 5.1 subconclusion
This chapter examines the role of the National Public Transport Data Database (NDOV) in collecting, storing, and distributing transport information to external systems and applications.

# 6. Cost of a busstop
This chapter investigates the financial and safety aspects of bus stop construction, maintenance, digital equipment, and public accessibility requirements.

The cost of a bus stop (also called an ABRI) can vary depending on the size, materials, and extra features such as lighting or digital screens. Basic bus shelters can cost around €2,800 to €5,000 for standard models made of steel and glass.

More advanced bus stops, for example with digital displays, lighting, or larger structures, can be significantly more expensive. In some cases, including installation and infrastructure, the total cost can increase to tens of thousands of euros. (SKWshop, z.d.-b)

In addition to construction costs, there are also operational costs, such as maintenance and advertising panels. For example, advertising space in a bus stop can cost around €75–€110 per week per shelter, depending on the location. (Rosa, 2025b)
Sub-Conclusion
### 6.1 sub-conlusion
Modern bus stops require significant investment in infrastructure, maintenance, and technology. Safety regulations and durable construction materials ensure that bus stops remain reliable and accessible public facilities.

# 7. Safty regulations

This chapter evaluates the broader societal effects of digital public transport systems, including their influence on mobility, accessibility, sustainability, and smart city development.

Safety is an important aspect of bus stop design. Modern bus stops are built using materials and design choices that improve safety for passengers.

First, many bus shelters are made with hardened safety glass and strong steel constructions. These materials are designed to be vandalism-resistant and durable, which is important in public spaces. (SKWshop, z.d.-b)

In addition, bus stops are often placed in visible and well-lit locations. Lighting increases safety at night and makes passengers feel more secure while waiting.

### 7.1 Sub-Conclusion

Digital bus stop systems contribute positively to society by improving accessibility, increasing transport efficiency, supporting sustainable mobility, and enabling future smart city innovations.

# 8. Conclusion

The main research question of this study was:

**How are bus stops and digital bus timetable systems organized and managed within the Dutch public transport infrastructure?**

The research shows that Dutch public transport is organized through cooperation between the national government, regional transport authorities, municipalities, and transport operators. This structure allows public transport services to operate efficiently while maintaining national standards and regional flexibility.

The study also demonstrated that municipalities play an important role in managing bus stop infrastructure. Modern bus stops provide passengers with shelter, seating, route information, and increasingly digital information systems that improve the travel experience.

Digital bus timetable systems rely on databases containing route information, stop locations, departure schedules, and real-time delay information. These systems allow passengers to receive accurate and up-to-date travel information.

Furthermore, the NDOV database serves as the central platform for collecting and distributing public transport data in the Netherlands. By combining static timetable information with real-time operational data, NDOV enables travel applications and digital displays to provide reliable passenger information.

The research also found that modern bus stop infrastructure requires significant investment in construction, maintenance, and digital technology. Safety requirements such as durable materials, proper lighting, and accessible locations are important for ensuring passenger safety.

Overall, bus stops, digital timetable systems, and public transport databases work together to improve accessibility, mobility, and sustainability within Dutch public transport. These systems form an important component of modern smart city infrastructure and contribute to a better travel experience for passengers.

# 9. Recommendations

Several recommendations can be made based on the findings of this research.

First, municipalities and transport operators should continue investing in digital passenger information systems to improve the accuracy and availability of real-time travel information.

Second, additional smart technologies such as interactive information screens, environmental sensors, and smart lighting could be integrated into future bus stop designs to further improve passenger comfort and safety.

Third, public transport organizations should continue improving the quality and availability of open transport data through platforms such as NDOV. This allows developers to create innovative applications that support travelers and improve mobility services.

Finally, future research could examine the implementation of smart bus stops within broader smart city projects, focusing on sustainability, accessibility, and integration with emerging technologies such as Internet of Things (IoT) devices and artificial intelligence.

By implementing these recommendations, public transport infrastructure can continue to evolve and better support the mobility needs of future smart cities.

# 10. sources

1. Ministerie van Infrastructuur en Waterstaat. (2018, 23 februari). Organisation of public transport. Mobility, Public Transport And Road Safety | Government.nl. https://www.government.nl/topics/mobility-public-transport-and-road-safety/public-transport/organisation-of-public-transport

2. Bochen, N. (2024, 20 maart). Public transportation in the Netherlands – What you need to know to get around. Adams Multilingual Recruitment. https://adamsrecruitment.com/blog/public-transportation-in-the-netherlands-what-you-need-to-know-to-get-around

3. NDOV. (z.d.). Vervoerregio Amsterdam. https://vervoerregio.nl/artikel/20181119-ndov

4. NDOV loket. (z.d.). https://ndovloket.nl/  

5. SKWshop. (z.d.). Busabri kopen | Bushokjes voor openbare ruimte | SKWshop. https://www.skwshop.nl/bushokjes/?srsltid=AfmBOopDMHn-2KUcXE6LBuqDaUOykgbk5ze0ewQ0j0zR8ycpX-ZSNzzV

6. Rosa. (2025, 19 februari). Bushokje reclame ➔. One Media. https://onemedia.nl/bushokje-reclame/