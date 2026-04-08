# Smart Heaven Backend – Database Realisatie Documentatie

## 1. Introductie

Dit document beschrijft de realisatie van de backend database-infrastructuur voor het Smart Heaven project. Het doel van deze implementatie is het opzetten van een schaalbare PostgreSQL database die infrastructuurcomponenten binnen een smart city kan registreren en beheren via een backend API.

Binnen dit project worden verschillende slimme infrastructuursystemen ondersteund, waaronder:

- smart parking systeem
- smart traffic light systeem
- smart bridge systeem
- railway crossing systeem

De database moet in een Docker container om een reproduceerbare en portable ontwikkelomgeving te garanderen. Daarnaast is een eenvoudige Node.js API ontwikkeld om data uit de database op te halen en beschikbaar te maken voor een frontend dashboard.

---

## 2. Doel van de implementatie

Het doel van deze realisatie was:

- opzetten van een PostgreSQL database in Docker
- implementeren van een ERD structuur
- realiseren van database tabellen
- koppelen van Node.js backend met PostgreSQL
- ophalen van data 
- tonen van data in een eenvoudige frontend pagina
- testen van databaseconnectiviteit via API routes

Deze stappen vormen de basis voor verdere uitbreiding richting een volledig smart city dashboard.

---

## 3. Gebruikte technologieën

Binnen deze implementatie zijn de volgende technologieën gebruikt:

| Technologie | Doel |
|------------|------|
| PostgreSQL | relationele database |
| Docker | containerisatie database |
| pgAdmin | database beheerinterface |
| Node.js | backend API |
| Express.js | REST routing |
| HTML | eenvoudige frontend visualisatie |

---

## 4. Database ontwerp

De database is ontworpen volgens relationele modellering principes. Hierbij is gebruik gemaakt van:

- primary keys (PK)
- foreign keys (FK)
- normalisatie
- crow’s foot ERD notatie

De structuur ondersteunt logging en monitoring van infrastructuurcomponenten binnen de stad.

De volgende tabellen zijn geïmplementeerd:

- device
- infrastructure
- traffic_light
- bridge
- railway_crossing
- parking_spot
- event
- users
- control_command

Deze tabellen vormen samen de kern van het smart city backend systeem.

---

## 5. Docker database setup

De PostgreSQL database draait binnen een Docker container zodat:

- installatie lokaal niet nodig is
- configuratie reproduceerbaar blijft
- deployment eenvoudiger wordt
- meerdere ontwikkelaars dezelfde omgeving gebruiken

De container is gestart met:

```
docker run --name pg-tutorial \
-e POSTGRES_PASSWORD=denzel \
-p 5432:5432 \
-d postgres
 Hiermee draait PostgreSQL op:

localhost:5432
```

# 6. Verbinding met pgAdmin

Binnen dit project is pgAdmin gebruikt als grafische beheeromgeving voor de PostgreSQL database die draait binnen een Docker container. Deze interface maakte het mogelijk om tabellen te inspecteren, queries uit te voeren en testdata toe te voegen zonder direct via de terminal te hoeven werken.

De verbinding met de database is gerealiseerd met de volgende instellingen:

```
host: localhost
port: 5432
user: postgres
password: denzel
database: smartheaven
```

Door gebruik te maken van deze configuratie kon pgAdmin succesvol verbinden met de PostgreSQL instantie die in Docker draaide. Vervolgens konden tabellen worden aangemaakt en aangepast en kon testdata worden ingevoerd om de werking van de backend te controleren. Daarnaast was het mogelijk om SQL-queries uit te voeren om te verifiëren of de structuur van de database correct overeenkwam met het eerder ontworpen ERD-model.


# 7. Node.js backend koppeling

De backend van het systeem is gerealiseerd met behulp van Node.js en het Express framework. Voor de communicatie met PostgreSQL is gebruikgemaakt van de `pg` library, waarmee SQL-queries vanuit de server kunnen worden uitgevoerd.

De verbinding met de database wordt opgezet via een connection pool, zoals weergegeven in onderstaande configuratie:

```javascript
const { Pool } = require("pg");

const pool = new Pool({
  user: "postgres",
  host: "localhost",
  database: "smartheaven",
  password: "denzel",
  port: 5432,
});
```

## 7.1 # Explanation of the server.js Backend Implementation

This section explains how the backend server works and how it connects the PostgreSQL database to the frontend interface. The backend was developed using Node.js with the Express framework. Its main purpose is to create a connection with the database and provide data through API routes that can be used by the dashboard.

###  7.2 Importing Required Libraries

At the beginning of the file, several libraries are imported. These libraries make it possible to create a server, allow communication between systems, and connect to the database.

```javascript
const express = require("express");
const cors = require("cors");
const path = require("path");
const { Pool } = require("pg");
```

The Express library is used to create the backend server. The cors library allows communication between the frontend and backend when they run on different environments. The path library helps the server locate files inside the project folder. The Pool object from the pg library creates a connection to the PostgreSQL database.

Creating the Express Application

After importing the libraries, a new Express application is created.
```js 
const app = express();
``` 
This application is responsible for handling incoming requests from the browser and sending responses back.

The following middleware is then activated:
```js 
app.use(express.json());
app.use(cors());
app.use(express.static("public"));
```
The express.json() middleware allows the server to receive JSON data from requests. The cors() middleware makes it possible for the frontend to communicate with the backend. The express.static("public") middleware allows the server to load HTML files from the public folder.

Because of this configuration, the browser can open index.html automatically when visiting the server.

Creating the Database Connection

The backend connects to the PostgreSQL database using a connection pool.
```js 
const pool = new Pool({
  user: "postgres",
  host: "localhost",
  database: "smartheaven",
  password: "denzel",
  port: 5432,
});
```
This configuration tells the server how to connect to the Docker PostgreSQL database. The connection uses the default PostgreSQL port and the smartheaven database that was created earlier in the project.

The connection pool allows multiple database queries to run efficiently at the same time.

Creating a Test Route for the Database Connection

To verify that the database connection works correctly, a test endpoint was created.




### 7.3 Creating the Overview Data Endpoint

Another important endpoint retrieves data from the device table.

```js 
app.get("/overview-data", async (req, res) => {
  try {

    const result = await pool.query(
      "SELECT * FROM public.device ORDER BY device_id ASC"
    );

    res.json(result.rows);

  } catch (err) {

    console.error("DATABASE ERROR:", err);

    res.send("Database error");

  }
});
```
This route sends a request to the database and retrieves all rows from the device table. The results are returned in JSON format so they can be displayed on the frontend page.

This endpoint is used by the overview.html page to show infrastructure device information.

Creating a Debug Route to Check the Active Database




### 7.4 Starting the Server

At the end of the file, the server is started on port 3000.

```js
app.listen(3000, () => {
  console.log("Server running on http://localhost:3000");
});
```
Once the server starts, the frontend can be accessed through the browser. The API routes also become available for retrieving infrastructure data.

# 8.API endpoints
Binnen de backend zijn meerdere API endpoints geïmplementeerd om de databaseverbinding te testen en data beschikbaar te stellen aan de frontend.
Het eerste endpoint controleert of de database bereikbaar is:
```
/overview-data
```

Binnen dit endpoint wordt de volgende query uitgevoerd:

SELECT * FROM public.device;

De resultaten van deze query worden als JSON-object teruggestuurd naar de frontend, zodat deze informatie zichtbaar kan worden gemaakt in het dashboard.

Verder is een extra endpoint toegevoegd voor debuggingdoeleinden:

# 9. Frontend koppeling

Voor het testen van de backend is een eenvoudige frontend gerealiseerd met behulp van HTML. Deze frontend bestaat uit twee pagina’s: een startpagina en een overzichtspagina.
De startpagina (index.html) bevat een knop waarmee de gebruiker kan navigeren naar het databaseoverzicht:

``` html
<!DOCTYPE html>
<html>
<head>
    <title>Smart Heaven Dashboard</title>
</head>
<body>

<h1>Smart Heaven Backend</h1>

<button onclick="goToOverview()">Ga naar Database Overzicht</button>

<script>
function goToOverview() {
    window.location.href = "overview.html";
}
</script>

</body>
</html>
```
Wanneer op deze knop wordt geklikt, wordt de gebruiker doorgestuurd naar de overzichtspagina.
De overzichtspagina (overview.html) haalt vervolgens data op via een fetch-request naar de backend API:

``` html
<!DOCTYPE html>
<html>
<head>
    <title>Database Overview</title>
</head>
<body>

<h1>Database Overzicht</h1>

<button onclick="loadData()">Load Data</button>

<pre id="output"></pre>

<script>
async function loadData() {

    try {

        const response = await fetch("/overview-data");
        const data = await response.json();

        document.getElementById("output").textContent =
            JSON.stringify(data, null, 2);

    } catch (error) {

        document.getElementById("output").textContent =
            "Error loading data";

        console.error(error);
    }
}
</script>

</body>
</html>
```

# 10. Problemen en oplossingen tijdens de implementatie

Tijdens de realisatie van de backend zijn meerdere technische problemen opgelost die betrekking hadden op databaseverbindingen en Docker configuraties.

Een belangrijk probleem was dat Node.js in eerste instantie verbonden was met een andere PostgreSQL instantie dan pgAdmin. Dit werd opgelost door de actieve database te controleren met de volgende query:

SELECT current_database();

Daarnaast werd een extra debugging endpoint toegevoegd:


Een tweede probleem ontstond doordat Docker IP-adressen dynamisch veranderen. Aanvankelijk werd geprobeerd verbinding te maken via interne container-IP adressen zoals:

172.17.x.x

Dit leidde tot instabiele verbindingen. Daarom is gekozen om altijd verbinding te maken via:

localhost

Een derde probleem trad op wanneer Docker na het herstarten van de computer niet automatisch opnieuw werd gestart. Hierdoor was de database tijdelijk niet bereikbaar. Dit probleem kon worden opgelost met het commando:

```
docker start pg-tutorial
```

Een vierde probleem ontstond doordat de frontend HTML ontving in plaats van JSON-data. Dit werd veroorzaakt doordat het verkeerde endpoint werd aangeroepen. Door het fetch-request aan te passen naar:

/overview-data

werd dit probleem opgelost.



# 11. Resultaat van de implementatie

Na afronding van de implementatie functioneert het systeem zoals bedoeld. De PostgreSQL database draait binnen een Docker container en kan worden beheerd via pgAdmin. De Node.js backend maakt succesvol verbinding met deze database en stelt data beschikbaar via REST endpoints. Vervolgens kan deze data worden opgehaald en weergegeven in de frontend.

Hiermee is een werkende basis gerealiseerd voor verdere uitbreiding van het Smart Heaven backend systeem.

# 12. Mogelijke uitbreidingen

In een volgende ontwikkelfase kan het systeem verder worden uitgebreid met aanvullende functionaliteiten. Denk hierbij aan het implementeren van authenticatie voor operators, het registreren van infrastructuur events in logbestanden, het toevoegen van realtime statusupdates en het ontwikkelen van geavanceerde dashboard visualisaties.

Daarnaast kan automatische monitoring van devices worden toegevoegd en kunnen REST-gebaseerde control commands worden geïmplementeerd waarmee infrastructuurcomponenten op afstand kunnen worden aangestuurd. Deze uitbreidingen maken het mogelijk om het systeem verder te ontwikkelen tot een volledig smart city beheerplatform

# 13 sources
1. PostgreSQL: documentation. (z.d.). The PostgreSQL Global Development Group. https://www.postgresql.org/docs/

2. GitHub. (z.d.). https://node-postgres.com/ 

3. Eslam. (2023, 9 juli). How to Connect a Postgres Database to Express: A Step-by-Step Guide. DEV Community. https://dev.to/pyies/how-to-connect-a-postgres-database-to-express-a-step-by-step-guide-4hm3

4. Rascia, T. (2026, 27 maart). CRUD REST API with Node.js, Express, and PostgreSQL - LogRocket Blog. LogRocket Blog. https://blog.logrocket.com/crud-rest-api-node-js-express-postgresql/'

4. Inc, D. (2025, 3 december). Develop your app. Docker Documentation. https://docs.docker.com/guides/nodejs/develop/

5. Smoljames. (2023, 8 maart). Build a CRUD API with Docker Node.JS Express.JS & PostgreSQL [Video]. YouTube. https://www.youtube.com/watch?v=sDPw2Yp4JwE