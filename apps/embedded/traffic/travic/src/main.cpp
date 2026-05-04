#include <esp32-hal.h>
#include <Arduino.h>


const int triggerPin = 10;
const int echoPinT1 = 11;
const int echoPinT2 = 12;
const int echoPinT3 = 23;

// SN74HC595N setup
const int dataPin = 5;  // DS (Pin 14 on 74HC595)
const int latchPin = 6;  // ST_CP (Pin 12 on 74HC595)
const int clockPin = 7; // SH_CP (Pin 11 on 74HC595)

//buzzer
const int tonePin  = 15;
// trafic light 
const int redTraffic = 18;
const int orangeTraffic = 17;
const int greenTraffic = 16;
// setting up waits for traffic light
const int delayGreenToYellow = 3000;
const int delayYellowToRed = 1000;
const int redCleantime = 700;
unsigned long padDuration = 6000;
bool measure(int trafficNumber);
void traffic1();
void traffic2();
void traffic3();
void playMelody();
void padTone();
void pad();
void wachtMillis(unsigned long tijd);
bool detectVehicle;
byte led = 0;

void setup() {
  pinMode(dataPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(tonePin, OUTPUT);
  pinMode(greenTraffic,OUTPUT);
  pinMode(orangeTraffic, OUTPUT);
  pinMode(redTraffic, OUTPUT);
  pinMode(triggerPin, OUTPUT);
  pinMode(echoPinT1, INPUT);
  pinMode(echoPinT2, INPUT);
  pinMode(echoPinT3, INPUT);
  digitalWrite(redTraffic, HIGH);
  Serial.begin(115200);

}