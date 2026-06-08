#include <esp32-hal.h>
#include <Arduino.h>
#include <WiFi.h>
#include "traffic_config.h"
#include "TelemetryManager.h"

// Shared trigger pin for all ultrasonic sensors
const int triggerPin = 10;
// Echo pins for the three traffic directions
const int echoPinT1 = 13;
const int echoPinT2 = 11;
const int echoPinT3 = 12;

// 74HC595 shift register pins
const int dataPin = 5;  // DS (Pin 14 on 74HC595)
const int latchPin = 6;  // ST_CP (Pin 12 on 74HC595)
const int clockPin = 7; // SH_CP (Pin 11 on 74HC595)

// Buzzer output pin
const int BuzzerPin  = 15;

// Traffic light LEDs for traffic direction 3
const int redTraffic = 18;
const int orangeTraffic = 17;
const int greenTraffic = 16;

// Traffic light timing values in milliseconds
const int delayGreenToYellow = 3000;
const int delayYellowToRed = 1000;
const int redCleantime = 700;
// Duration of the pedestrian crossing signal in milliseconds
unsigned long pedestrianCrossingDuration = 6000;


bool measure(int trafficNumber);
void traffic1();// Controls traffic light 1
void traffic2();// Controls traffic light 2
void traffic3();// Controls traffic light 3
void pedestrianCrossingTone();// Plays the pedestrian crossing sound signal
void pedestrianLight();// Controls the pedestrian crossing light pattern
void wachtMillis(unsigned long tijd);// Non-blocking style wait function using millis()
bool detectVehicle;
byte led = 0;

// ── WiFi ──────────────────────────────────────────────────────────────────────
static void connectWiFi() {
    Serial.printf("[WiFi] Connecting to \"%s\"\n", TRAFFIC_WIFI_SSID);
    WiFi.setAutoReconnect(true);
    WiFi.begin(TRAFFIC_WIFI_SSID, TRAFFIC_WIFI_PASSWORD);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED &&
           millis() - start < TRAFFIC_WIFI_TIMEOUT_MS) {
        vTaskDelay(pdMS_TO_TICKS(500));
        Serial.print(".");
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("[WiFi] Connected — IP: %s\n",
                      WiFi.localIP().toString().c_str());
    } else {
        Serial.println("[WiFi] WARN: connection failed — telemetry will be offline");
    }
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void setup() {
  pinMode(dataPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(BuzzerPin, OUTPUT);
  pinMode(greenTraffic,OUTPUT);
  pinMode(orangeTraffic, OUTPUT);
  pinMode(redTraffic, OUTPUT);
  pinMode(triggerPin, OUTPUT);
  pinMode(echoPinT1, INPUT);
  pinMode(echoPinT2, INPUT);
  pinMode(echoPinT3, INPUT);
  digitalWrite(redTraffic, HIGH);
  Serial.begin(115200);

}// Configure all pins and initialise serial communication

// ── Loop ──────────────────────────────────────────────────────────────────────
void loop() {

   traffic1();
   traffic2();
  //  pedestrianLight();
   traffic3();

}

void pedestrianLight() {
  led = (1 << 0) | (1 << 3) | (1 << 6);   // sets all traffic lights on red except for the pedestrian light
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, led);
  digitalWrite(latchPin, HIGH);
  pedestrianCrossingTone();
  led =   (1 << 3) | (1 << 6)|(1 << 7);   // sets all traffic lights on red
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, led);
  digitalWrite(latchPin, HIGH);
  }


  void traffic1() {
    if(measure(1)){ // If a vehicle is detected at traffic 1
      Serial.println("Vehicle detected at traffic 1");
   for (int i = 1; i <= 3; i++) {
    led = (1 << i) | ( 1 << 6 ) | (1 << 7); // sets the lights for traffic 1, while keeping the other traffic lights red
     digitalWrite(redTraffic, HIGH);
    digitalWrite(latchPin, LOW); // Prepare to send data
    shiftOut(dataPin, clockPin, MSBFIRST, led); // Send the byte to the shift register
    digitalWrite(latchPin, HIGH); // Latch the data to the output pins
    if (i == 1){
      wachtMillis(delayGreenToYellow);
    } else if (i == 2){
      wachtMillis(delayYellowToRed);
    } else {
      wachtMillis(redCleantime);
    }
  }
    } else { // If no vehicle is detected at traffic 1
      Serial.println("No vehicle detected at traffic 1");
    }
}
void traffic2() {
  if(measure(2)){// If a vehicle is detected at traffic 2
      Serial.println("Vehicle detected at traffic 2");
    for (int i = 4; i <= 6; i++) {

      led = (1 << i) | (1 << 3) | (1 << 7);   // sets the lights for traffic 2, while keeping the other traffic lights red
        digitalWrite(redTraffic, HIGH);
        digitalWrite(latchPin, LOW);
        shiftOut(dataPin, clockPin, MSBFIRST, led);
        digitalWrite(latchPin, HIGH);

        for (int i = 1; i <= 3; i++) {
            if (i == 1) {
                digitalWrite(redTraffic, LOW);
                digitalWrite(greenTraffic, HIGH);
                gTelemetry.enqueue({
                    traffic::Event::PhaseGreen, traffic::State::Green,
                    traffic::Level::Info, "Traffic 3 — green phase", 3, 0
                });
                wachtMillis(delayGreenToYellow);
            } else if (i == 2) {
                digitalWrite(greenTraffic, LOW);
                digitalWrite(orangeTraffic, HIGH);
                gTelemetry.enqueue({
                    traffic::Event::PhaseYellow, traffic::State::Yellow,
                    traffic::Level::Info, "Traffic 3 — yellow phase", 3, 0
                });
                wachtMillis(delayYellowToRed);
            } else if (i == 3) {
                digitalWrite(orangeTraffic, LOW);
                digitalWrite(redTraffic, HIGH);
                gTelemetry.enqueue({
                    traffic::Event::PhaseRed, traffic::State::Red,
                    traffic::Level::Info, "Traffic 3 — red phase", 3, 0
                });
                wachtMillis(redCleantime);
            }
            Serial.println("red");
        }
        else if (i == 5){
          wachtMillis(delayYellowToRed);
        } else {
          wachtMillis(redCleantime);
        }
      }
  } else { // If no vehicle is detected at traffic 2
      Serial.println("No vehicle detected at traffic 2");
  } 
}

void traffic3(){
  if(measure(3)){// If a vehicle is detected at traffic 3
      Serial.println("Vehicle detected at traffic 3");
  led = (1 << 3) | (1 << 6)| (1 << 7) ; // sets all the traffic lights on red except for traffic 3
   digitalWrite(redTraffic, HIGH);
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, led);
  for (int i = 1; i <= 3; i++ ){ // sets traffic 3 to green, then orange, then red, while keeping the other traffic lights red
  
    if (i == 1){
      digitalWrite(redTraffic, LOW);
      digitalWrite(greenTraffic, HIGH);
        wachtMillis(delayGreenToYellow);
      } else if (i == 2){
        digitalWrite(greenTraffic, LOW);
        digitalWrite(orangeTraffic, HIGH);
        wachtMillis(delayYellowToRed);
        
      }else{
        digitalWrite(orangeTraffic, LOW);
        digitalWrite(redTraffic, HIGH);
        wachtMillis(redCleantime);
      }
      Serial.println("red");
    }
  } else {// If no vehicle is detected at traffic 3
      Serial.println("No vehicle detected at traffic 3");
  }
}

void pedestrianCrossingTone(){
  unsigned long start = millis();
  while (millis() - start < pedestrianCrossingDuration) // While the pedestrian crossing signal is active and lower than the pedestrian crossing duration
  {
    if (millis() - start < (pedestrianCrossingDuration* 0.74)){ // For the first 74% of the pedestrian crossing duration, play a short beep every 800 milliseconds
      tone(BuzzerPin, 440); 
    wachtMillis(70);
    noTone(BuzzerPin);
    } else{ // For the last 26% of the pedestrian crossing duration, play a short beep every 710 milliseconds
    tone(BuzzerPin, 440); 
    wachtMillis(710);
    noTone(BuzzerPin);
    }
}

void wachtMillis(unsigned long tijd) {
    vTaskDelay(pdMS_TO_TICKS(tijd));
}
bool measure(int trafficNumber){ // Measures the distance for a given traffic direction using the corresponding ultrasonic sensor
   int echoPin;

bool measure(int trafficNumber) {
    int echoPin;
    switch (trafficNumber) {
        case 1: echoPin = echoPinT1; break;
        case 2: echoPin = echoPinT2; break;
        case 3: echoPin = echoPinT3; break;
        default: return false;
    }

    digitalWrite(triggerPin, LOW);
    delayMicroseconds(2);
    digitalWrite(triggerPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(triggerPin, LOW);

    int duration = pulseIn(echoPin, HIGH);
    int distance = duration * 0.034 / 2;
    lastDistance = distance;

    wachtMillis(500);
    Serial.printf("Distance T%d: %d cm\n", trafficNumber, distance);

    return distance > 0 && distance < 5;
}
