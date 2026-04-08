const express = require("express");
const cors = require("cors");
const path = require("path");

const app = express();

app.use(cors());
app.use(express.json());
app.use(express.static("public"));

// homepage
app.get("/", (req, res) => {
  res.sendFile(path.join(__dirname, "public", "index.html"));
});

// dummy overview route
app.get("/overview", (req, res) => {

  console.log("Overview route reached");

  res.json([
    {
      device_id: 1,
      location: "Intersection A",
      device_type: "traffic_light"
    },
    {
      device_id: 2,
      location: "Bridge North",
      device_type: "bridge"
    }
  ]);

});

app.listen(3000, () => {
  console.log("Server running on http://localhost:3000");
});