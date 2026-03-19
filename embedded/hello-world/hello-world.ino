#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);

  // OLED starten
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (true);
  }

  display.clearDisplay();
}

void loop() {
  // Simulated data (later vervang je dit met backend data)
  String line = "Bus 42";
  String destination = "Centrum";
  int minutes_left = 7;

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(WHITE);

  // Bus info
  display.setCursor(0, 0);
  display.println(line);

  display.setCursor(0, 10);
  display.println(destination);

  // Tijd info
  display.setCursor(0, 30);
  display.print("Arrives in ");
  display.print(minutes_left);
  display.println(" min");

  display.display();

  delay(2000);
}