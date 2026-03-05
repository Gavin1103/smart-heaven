#include <Arduino.h>
long duration;
float distance;

int greenPin = 4;
int orangePin = 5;
int redPin = 6;
int trigPin = 47;
int echoPin = 48;                                                                                                             
// put function declarations here:
float multrasoon();
void ped(float a);

void setup() {
  // put your setup code here, to run once:
  pinMode(greenPin, OUTPUT);
  pinMode(orangePin, OUTPUT);
  pinMode(redPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(greenPin, HIGH);
  int meting = multrasoon();
  Serial.print("meting:");
  Serial.println(meting);
  ped(meting);
}

float multrasoon() {

  // Zorg dat trigger laag is
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Stuur 10 microseconden puls
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Lees echo tijd
  duration = pulseIn(echoPin, HIGH);

  // Bereken afstand in cm
  distance = duration * 0.034 / 2;

  // Print afstand
  Serial.print("Afstand: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(500);
  return distance;

}


void ped(float a){
  Serial.print(a);
  if(a<20){
    
  digitalWrite(greenPin, LOW);
  digitalWrite(orangePin, HIGH);
  delay(1000); // Wait for 1000 millisecond(s)
  digitalWrite(orangePin, LOW);
  digitalWrite(redPin, HIGH);
  delay(4000); // Wait for 1000 millisecond(s)
  digitalWrite(redPin, LOW);
  
 
  }
}