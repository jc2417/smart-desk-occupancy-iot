#include "thingProperties.h"
#include <Wire.h>
#include <Adafruit_VEML7700.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SparkFun_Qwiic_Buzzer_Arduino_Library.h>

#define PIR_PIN D2
#define SDA_PIN D4
#define SCL_PIN D5

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_VEML7700 veml = Adafruit_VEML7700();
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
QwiicBuzzer buzzer;

const int windowSize = 10;
float luxWindow[windowSize];
int luxIndex = 0;

unsigned long lastMotionTime = 0;
unsigned long sessionStartTime = 0;
unsigned long lastUpdate = 0;

unsigned long sessionSeconds = 0;
unsigned long remainingSeconds = 0;

bool buzzerAlertPlayed = false;

const unsigned long occupancyTimeout = 60000; // 1 minute
const unsigned long breakTime = 45UL * 60UL * 1000UL; // 45 mins

float movingAverage(float newValue) {
  luxWindow[luxIndex] = newValue;
  luxIndex = (luxIndex + 1) % windowSize;

  float total = 0;

  for (int i = 0; i < windowSize; i++) {
    total += luxWindow[i];
  }

  return total / windowSize;
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT_PULLDOWN);

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!veml.begin()) {
    Serial.println("VEML7700 not found");
    while (1);
  }

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (1);
  }

  if (buzzer.begin() == false) {
    Serial.println("Qwiic Buzzer not found");
  } else {
    Serial.println("Qwiic Buzzer found");
  }


  float firstLux = veml.readLux();

  for (int i = 0; i < windowSize; i++) {
    luxWindow[i] = firstLux;
  }

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();

  occupied = false;
  breakReminder = false;
  sessionMinutes = 0;
  luxLevel = firstLux;
  lightStatus = "Starting";

  Serial.println("Smart Desk Monitor started");
}

void loop() {
  ArduinoCloud.update();

  int pirState = digitalRead(PIR_PIN);

  if (pirState == HIGH) {
    lastMotionTime = millis();

    if (!occupied) {
      occupied = true;
      sessionStartTime = millis();
      breakReminder = false;
      buzzerAlertPlayed = false;
    }
  }

  if (occupied && millis() - lastMotionTime > occupancyTimeout) {
    occupied = false;
    sessionStartTime = 0;
    breakReminder = false;
    sessionSeconds = 0;
    sessionMinutes = 0;
    remainingSeconds = 0;
    buzzerAlertPlayed = false;
  }

  luxLevel = movingAverage(veml.readLux());

  if (occupied) {
  sessionSeconds = (millis() - sessionStartTime) / 1000;
  sessionMinutes = sessionSeconds / 60;
  remainingSeconds = sessionSeconds % 60;

  if ((millis() - sessionStartTime) > breakTime) {
    breakReminder = true;
  }
} else {
    sessionSeconds = 0;
    sessionMinutes = 0;
    remainingSeconds = 0;
  }


  if (luxLevel < 20) {
    lightStatus = "Too dark";
  } else if (luxLevel < 40) {
    lightStatus = "Acceptable";
  } else {
    lightStatus = "Good";
  }

  if (breakReminder && !buzzerAlertPlayed) {
  Serial.println("BREAK REMINDER - BUZZER TRIGGERED");

  buzzer.configureBuzzer(1000, 0, SFE_QWIIC_BUZZER_VOLUME_MAX);
  buzzer.on();
  delay(1000);
  buzzer.off();

  buzzerAlertPlayed = true;
}

  if (millis() - lastUpdate > 1000) {
    lastUpdate = millis();

    Serial.print("Occupied: ");
    Serial.print(occupied);
    Serial.print(" | Lux: ");
    Serial.print(luxLevel);
    Serial.print(" | Light: ");
    Serial.print(lightStatus);
    Serial.print(" | Session: ");
    Serial.print(sessionMinutes);
    Serial.print("m ");
    Serial.print(remainingSeconds);
    Serial.print("s");
    Serial.print(" | Break: ");
    Serial.println(breakReminder);

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("Smart Desk Monitor");

    display.setCursor(0, 15);
    display.print("Status: ");
    display.println(occupied ? "Occupied" : "Empty");

    display.setCursor(0, 30);
    display.print("Lux: ");
    display.println(luxLevel, 0);

    display.setCursor(0, 45);
    display.print("Light: ");
    display.println(lightStatus);

    display.setCursor(0, 55);
    display.print("Session: ");
    display.print(sessionMinutes);
    display.print("m ");
    display.print(remainingSeconds);
    display.println("s");

    display.display();
  }
}