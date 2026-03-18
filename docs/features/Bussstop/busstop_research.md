# Research: Bus Stops and Bus Timetables in the Netherlands

Public transport in the Netherlands is organized by different authorities. The national government sets the general rules for public transport. Regional governments, such as provinces and transport regions, are responsible for organizing bus transport in their area.


Examples of transport companies in the Netherlands include:
- Arriva
- Connexxion
- Qbuzz
- GVB
- RET

These companies operate buses according to the rules set by the regional authorities. (Ministerie van Infrastructuur en Waterstaat, 2018)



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

#  How does Public Transport Data and Databases be regulated 

De databank Nationale Data Openbaar Vervoer (NDOV) is een centrale database waarin alle belangrijke informatie over het openbaar vervoer in Nederland wordt verzameld. Deze database bevat zowel statische informatie als actuele reisinformatie. 

De statische informatie bestaat uit geplande dienstregelingen, terwijl de actuele informatie bijvoorbeeld gaat over vertragingen, uitgevallen ritten en de huidige status van voertuigen. Hierdoor kan het systeem altijd de meest recente informatie geven aan reizigers.

De NDOV database bevat gegevens voor verschillende vormen van openbaar vervoer, zoals bussen, trams en metro’s. Voor deze vervoersmiddelen wordt verschillende soorten data opgeslagen en gedeeld.

Zo bevat de database onderanderen 
- de geplande dienstregeling, waarin staat wanneer voertuigen volgens planning moeten rijden
- actuele informatie over punctualiteit, zoals vertragingen
- informatie per halte, zoals meldingen of extra tekstinformatie
- updates over veranderingen in het operationele proces
- tariefinformatie, zoals prijzen van reizen dit is onderandere voor apps zoals 9292.nl 

Deze gegevens worden door vervoersbedrijven aangeleverd en vervolgens centraal opgeslagen via NDOV. Andere systemen, zoals reisapps en digitale schermen bij bushaltes, gebruiken deze data om reizigers te informeren. (NDOV, z.d.-b) 

![ndov](/docs/assets/denzel/NDOV.png)
(image: ndov en dienstregelingen beschickbaarheid)




# advice 

De informatie uit de NDOV database wordt in dit project gebruikt als inspiratie voor het ontwerp van de backend.

In echte systemen:
- wordt data centraal opgeslagen (zoals in NDOV)
- wordt deze data verwerkt door een backend
- en daarna doorgestuurd naar displays bij bushaltes

In dit project wordt een vereenvoudigde versie van dit systeem gebouwd.

De database in dit project bevat:
- bushaltes
- buslijnen
- realtime updates (zoals vertragingen) Optioneel

De backend gebruikt deze data om te berekenen:
- hoe laat de bus komt
- hoeveel minuten het nog duurt

De ESP32 ontvangt vervolgens alleen de verwerkte informatie, zoals:
- lijnnummer
- bestemming
- wachttijd (bijvoorbeeld: “over 7 minuten”)

The bus stop iself has three main components:
- Digital Time Table (OLED display)
  The OLED screen shows the bus timetable. The times can come from a database or be simulated in the software.

- Bus Detection Sensor (Sonar / IR sensor)
  A sensor detects when a bus is approaching the stop.

- Digital Advert Screen (OLED – extra)
 A second screen can show advertisements or additional information.

The microcontroller (ESP32) processes the sensor data and controls the displays.


# sources
1. Ministerie van Infrastructuur en Waterstaat. (2018, 23 februari). Organisation of public transport. Mobility, Public Transport And Road Safety | Government.nl. https://www.government.nl/topics/mobility-public-transport-and-road-safety/public-transport/organisation-of-public-transport

2. Bochen, N. (2024, 20 maart). Public transportation in the Netherlands – What you need to know to get around. Adams Multilingual Recruitment. https://adamsrecruitment.com/blog/public-transportation-in-the-netherlands-what-you-need-to-know-to-get-around

3. NDOV. (z.d.). Vervoerregio Amsterdam. https://vervoerregio.nl/artikel/20181119-ndov

4. NDOV loket. (z.d.). https://ndovloket.nl/  