// Code for when pressing the button, the lights turns on

// int buttonPin = 38;
// int ledPin = 2;

// void setup() {
//   pinMode(buttonPin, INPUT_PULLUP);
//   pinMode(ledPin, OUTPUT);
//   Serial.begin(115200);
// }

// void loop() {
//   int buttonState = digitalRead(buttonPin);

//   if (buttonState == LOW) {
//     Serial.println("INGEDRUKT");
//     digitalWrite(ledPin, HIGH);
//   } else {
//     Serial.println("NIET ingedrukt");
//     digitalWrite(ledPin, LOW);
//   }

//   delay(100);
// }


int buttonPin = 38;
int ledPin = 2;

bool ledState = false;
bool lastButtonState = HIGH;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);

  digitalWrite(ledPin, LOW);
}

void loop() {
  bool currentButtonState = digitalRead(buttonPin);

  // knop net ingedrukt
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    ledState = !ledState; // toggle

    if (ledState) {
      digitalWrite(ledPin, HIGH);
      Serial.println("LED AAN");
    } else {
      digitalWrite(ledPin, LOW);
      Serial.println("LED UIT");
    }

    delay(200); // simpele debounce
  }

  lastButtonState = currentButtonState;
}