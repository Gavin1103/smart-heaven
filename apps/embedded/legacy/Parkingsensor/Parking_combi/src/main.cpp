#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


// --- Config --- 
// Sign
const int SDA_PIN = 8;
const int SCL_PIN = 9;
const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 64;
const int SCREEN_ADDRESS = 0x3C;

// LED 1
const int redpin1 = 38; 
const int greenpin1 = 36; 

// LED 2 
const int redpin2 = 35; 
const int greenpin2 = 37; 

// Acoustic sensor 1
const int trigPin1 = 5;
const int echoPin1 = 4;
const int sensitivity1 = 15; 

// Acoustic sensor 2 
const int trigPin2 = 6;
const int echoPin2 = 7;
const int sensitivity2 = 15;

// Parking tracking
const int TOTAL_SPOTS = 2;
bool spot1Occupied = false;
bool spot2Occupied = false;

void renderParkingStatus(int count);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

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

void initSign() {
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) { 
    Serial.println(F("SSD1306 allocation failed! Check wiring or address."));
    for(;;); 
  }
  Serial.println("Display initialized successfully!");
  display.clearDisplay();
  display.display(); 
}

void setup() {
  Serial.begin(115200);
  delay(1000); 
  Serial.println("--- System Initializing ---");

  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.println("I2C Bus Started.");

  initLED1();
  initLED2();
  initAcousticSensor1();
  initAcousticSensor2();
  initSign();
  Serial.println("--- Initialization Complete ---\n");
}

// Helper function to read distance from an ultrasonic sensor
float getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW); 
  
  long duration = pulseIn(echoPin, HIGH, 30000); 
  if (duration == 0) return 999; 
  return duration * 0.034 / 2;
}

void loop() {
  Serial.println("=====================================");
  
  // 1. Read Sensor 1 & Update LED 1
  float distance1 = getDistance(trigPin1, echoPin1);
  Serial.print("Spot 1 Distance: ");
  Serial.print(distance1);
  Serial.println(" cm");

  if (distance1 < sensitivity1) {
    digitalWrite(redpin1, HIGH);   
    digitalWrite(greenpin1, LOW);  
    spot1Occupied = true;
    Serial.println("Spot 1 Status: [ OCCUPIED ] -> LEDs: RED = HIGH, GREEN = LOW");
  } else {
    digitalWrite(redpin1, LOW);    
    digitalWrite(greenpin1, HIGH); 
    spot1Occupied = false;
    Serial.println("Spot 1 Status: [ EMPTY ]    -> LEDs: RED = LOW,  GREEN = HIGH");
  }

  Serial.println("-------------------------------------");

  // 2. Read Sensor 2 & Update LED 2
  float distance2 = getDistance(trigPin2, echoPin2);
  Serial.print("Spot 2 Distance: ");
  Serial.print(distance2);
  Serial.println(" cm");

  if (distance2 < sensitivity2) {
    digitalWrite(redpin2, HIGH);   
    digitalWrite(greenpin2, LOW);  
    spot2Occupied = true;
    Serial.println("Spot 2 Status: [ OCCUPIED ] -> LEDs: RED = HIGH, GREEN = LOW");
  } else {
    digitalWrite(redpin2, LOW);    
    digitalWrite(greenpin2, HIGH); 
    spot2Occupied = false;
    Serial.println("Spot 2 Status: [ EMPTY ]    -> LEDs: RED = LOW,  GREEN = HIGH");
  }

  Serial.println("-------------------------------------");

  // 3. Calculate and update display
  int occupiedCount = (spot1Occupied ? 1 : 0) + (spot2Occupied ? 1 : 0);
  int freeParkingSpots = TOTAL_SPOTS - occupiedCount;

  Serial.print("Total Free Spots Remaining: ");
  Serial.println(freeParkingSpots);
  renderParkingStatus(freeParkingSpots);

  Serial.println("=====================================\n");
  
  delay(1000); // Increased to 1 second so the Serial Monitor remains easy to read
}

void renderParkingStatus(int count) {
  display.clearDisplay(); 
  
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("FREE PARKING:");
  
  display.setTextSize(4);
  display.setCursor(50, 20); 
  display.print(count);
  
  display.display(); 
}