#include <esp32-hal.h>
#include <Arduino.h>


const int triggerPin = 10;
const int echoPinT1 = 13;
const int echoPinT2 = 11;
const int echoPinT3 = 12;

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

void loop() {
  // Example: Display a pattern on the 8 LEDs connected to the shift register
  //  measure(1);
   traffic1();
  //  measure(2);
   traffic2();
   pad();
   //measure (3);
    traffic3();

}

void pad() {

  led = (1 << 0) | (1 << 3) | (1 << 6);   // alle LEDs aan
  

  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, led);
  digitalWrite(latchPin, HIGH);
  
  padTone();
  led =   (1 << 3) | (1 << 6)|(1 << 7);   // alle LEDs aan
  

  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, led);
  digitalWrite(latchPin, HIGH);

  

  }


  void traffic1() {
    if(measure(1)){
      Serial.println("Vehicle detected at traffic 1");
   for (int i = 1; i <= 3; i++) {
    led = (1 << i) | ( 1 << 6 ) | (1 << 7); // Create a pattern with one LED on at a time
     digitalWrite(redTraffic, HIGH);
    digitalWrite(latchPin, LOW); // Prepare to send data
    shiftOut(dataPin, clockPin, MSBFIRST, led); // Send the byte to the shift register
    digitalWrite(latchPin, HIGH); // Latch the data to the output pins
    if (i == 1){
      wachtMillis(delayGreenToYellow);
    } else if (i == 2){
      wachtMillis(delayYellowToRed);
    } else if (i == 3){
      wachtMillis(redCleantime);
    }
  }
    } else {
      Serial.println("No vehicle detected at traffic 1");
    }
}
void traffic2() {
  if(measure(2)){
      Serial.println("Vehicle detected at traffic 2");
    for (int i = 4; i <= 6; i++) {

      led = (1 << i) | (1 << 3) | (1 << 7);   // zet steeds volgende LED aan
        digitalWrite(redTraffic, HIGH);
        digitalWrite(latchPin, LOW);
        shiftOut(dataPin, clockPin, MSBFIRST, led);
        digitalWrite(latchPin, HIGH);
        if(i == 4){
          wachtMillis(delayGreenToYellow);
        }
        else if (i == 5){
          wachtMillis(delayYellowToRed);
        } else if (i == 6){
          wachtMillis(redCleantime);
        }
      }
  } else {
      Serial.println("No vehicle detected at traffic 2");
  } 
}

void traffic3(){
  if(measure(3)){
      Serial.println("Vehicle detected at traffic 3");
  led = (1 << 3) | (1 << 6)| (1 << 7) ;
   digitalWrite(redTraffic, HIGH);
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, led);
  for (int i = 1; i <= 3; i++ ){
  
    if (i == 1){
      digitalWrite(redTraffic, LOW);
      digitalWrite(greenTraffic, HIGH);
        wachtMillis(delayGreenToYellow);
      } else if (i == 2){
        digitalWrite(greenTraffic, LOW);
        digitalWrite(orangeTraffic, HIGH);
        wachtMillis(delayYellowToRed);
        
      }else if (i == 3){
        digitalWrite(orangeTraffic, LOW);
        digitalWrite(redTraffic, HIGH);
        wachtMillis(redCleantime);
      }
      Serial.println("red");
    }
  } else {
      Serial.println("No vehicle detected at traffic 3");
  }
}

void padTone(){
  unsigned long start = millis();
  while (millis() - start < padDuration)
  {
    if (millis() - start < (padDuration* 0.74)){
      tone(tonePin, 440); 
    wachtMillis(70);
    noTone(tonePin);
    } else{
    tone(tonePin, 440); 
    wachtMillis(710);
    noTone(tonePin);
    }
  wachtMillis(10);
  }
  
}
void wachtMillis(unsigned long tijd) {
    unsigned long start = millis();
    while (millis() - start < tijd) {
        // Wachten tot de tijd verstreken is
    }
}
bool measure(int trafficNumber){
   int echoPin;

  // Kies de juiste echo pin op basis van het verkeersnummer
  switch(trafficNumber) {
    case 1:
      echoPin = echoPinT1;
      break;
    case 2:
      echoPin = echoPinT2;
      break;
    case 3:
      echoPin = echoPinT3;
      break;
    default:
      return false; // Ongeldig verkeersnummer
  }

 // Zorg dat trig LOW is
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);

  // Stuur een pulse van 10 microseconden
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);

  // Meet tijd van echo
   int duration = pulseIn(echoPin, HIGH);

  // Bereken afstand (cm)
   int distance = duration * 0.034 / 2;
   wachtMillis(500);
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  if (distance < 5) { // Als er een object binnen 5 cm is
    return true; // Er is een voertuig gedetecteerd
  } else {
    return false; // Geen voertuig gedetecteerd
  }
  
}
bool measureAll(){
  for (int i = 1; i <= 3; i++){
    if(measure(i)){
      Serial.print("Vehicle detected at traffic ");
      return true;
    } else {
      return false;
    }
  }
}