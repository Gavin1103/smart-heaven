#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>

// --- Config --- 
// Sign
const int SDA_PIN = 8;
const int SCL_PIN = 9;
const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 64;
const int SCREEN_ADDRESS = 0x3C;

// Acoustic sensor 1
const int trigPin1 = 5;
const int echoPin1 = 4;
const int sensitivity1 = 5;
// LED 1
const int redpin1 = 38; 
const int greenpin1 = 36; 

// Acoustic sensor 2
const int trigPin2 = 99;
const int echoPin2 = 99;
const int sensitivity2 = 99;
// LED 2
const int redpin2 = 99; 
const int greenpin2 = 99; 

// WiFi
const char* WIFI_SSID = "iotroam";
const char* WIFI_PASS = "x";



// Parking counter
int parkingcount;
// necessary for the LED's
int val;
// measured distance from sensor
float duration, distance;
// todo
void renderParkingStatus(int count);
// todo
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void initwebsocket() {

}


void initLED1() {
  pinMode(redpin1, OUTPUT);
  pinMode(greenpin1, OUTPUT);
}

void initLED2() {
  pinMode(redpin2, OUTPUT);
  pinMode(greenpin2, OUTPUT);
}

void initAcousticSensor1() {
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
}

void initAcousticSensor2() {
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
}

void initparkingcount() {
  parkingcount = 2;
}


void initSign() {
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) { 
    Serial.println(F("SSD1306 allocation failed! Check wiring or address."));
    for(;;); 
  }
  Serial.println("Display initialized successfully!");
  display.clearDisplay();
  display.display(); 
}

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  delay(1000); 
  Serial.println("System Initializing...");

  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.println("I2C Bus Started.");

  initLED1();
  initAcousticSensor1();
  initSign();
  initWiFi();

}

void loop() {
  // updates the display TODO connect with websocket to db
  int freeParkingSpots = 12; 



  Serial.print("Updating display with: ");
  Serial.println(freeParkingSpots);
  renderParkingStatus(freeParkingSpots);

  // pulse for the acoustic sensor
  digitalWrite(trigPin1, LOW);
  delayMicroseconds(2); // no magic numbers todo
  digitalWrite(trigPin1, HIGH);
  delayMicroseconds(10); // no magic numbers todo
  digitalWrite(trigPin1, LOW); 

  // calculates distance based on time delay in the pulse
  duration = pulseIn(echoPin1, HIGH);
  distance = duration * 0.034 / 2; // no magic numbers todo
  Serial.print("Distance: ");
  Serial.println(distance); 

  // occupied and free light
  if (distance < sensitivity1) {
  	analogWrite(redpin1, 255 - val); 
    analogWrite(greenpin1, val); 
    Serial.print("Vehicle in parkingspot");
  }
  else {
    analogWrite(redpin1, val); 
  	analogWrite(greenpin1, 255 - val); 
    Serial.print("Parkingspot empty");
    
  }
}

// handles what text and where it should be displayed.
void renderParkingStatus(int count) {
  display.clearDisplay(); 
  
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("FREE PARKING:");
  
  display.setTextSize(4);
  display.setCursor(35, 20);
  display.print(count);
  
  display.display(); 
}