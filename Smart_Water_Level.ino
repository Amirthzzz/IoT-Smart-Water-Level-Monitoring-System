#define BLYNK_TEMPLATE_ID "TMPL3-f5Jg9Yf"
#define BLYNK_TEMPLATE_NAME "Water Level"
#define BLYNK_AUTH_TOKEN "OuBNEjamiudEdCTXVlAB_BxEGagDwbjv"


#include <Adafruit_GFX.h>
#include <Adafruit_GrayOLED.h>
#include <Adafruit_SPITFT.h>
#include <Adafruit_SPITFT_Macros.h>
#include <gfxfont.h>

#include <Adafruit_SSD1306.h>



#include <Adafruit_GFX.h>
#include <Adafruit_GrayOLED.h>
#include <Adafruit_SPITFT.h>
#include <Adafruit_SPITFT_Macros.h> 
#include <gfxfont.h>

#include <Adafruit_SSD1306.h>




#include <Adafruit_SSD1306.h>
#include <Adafruit_SSD1306.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SPITFT.h>
#include <Adafruit_SPITFT_Macros.h>
#include <gfxfont.h>

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BlynkSimpleEsp32.h>

// WiFi credentials
char ssid[] = "Heavenly";
char pass[] = "hanuman210";

// Ultrasonic sensor pins
#define TRIG_PIN 5
#define ECHO_PIN 18

// OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// Tank calibration
const float EMPTY_DISTANCE_CM = 100.0;
const float FULL_DISTANCE_CM = 10.0;

// Blynk timer
BlynkTimer timer;

// Variables
float distanceCM = -1;
float waterLevel = 0;

String tankStatus = "STARTING";

bool highLevelNotified = false;

// Read ultrasonic sensor
float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2;

  if (distance < 2 || distance > 400) {
    return -1;
  }

  return distance;
}

// Calculate water level
float calculateWaterLevel(float distance) {

  float level =
    (EMPTY_DISTANCE_CM - distance) /
    (EMPTY_DISTANCE_CM - FULL_DISTANCE_CM);

  level = level * 100;

  return constrain(level, 0.0, 100.0);
}

// Determine tank status
String getTankStatus(float level) {

  if (level <= 20) {
    return "LOW";
  }
  else if (level <= 70) {
    return "MEDIUM";
  }
  else {
    return "HIGH";
  }
}

// OLED display
void displayData() {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("WATER LEVEL MONITOR");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  if (distanceCM < 0) {

    display.setCursor(0, 28);
    display.println("Sensor Error");

  }
  else {

    display.setCursor(0, 18);
    display.print("Distance: ");
    display.print(distanceCM, 1);
    display.println(" cm");

    display.setCursor(0, 32);
    display.print("Water Level: ");
    display.print(waterLevel, 0);
    display.println("%");

    display.setCursor(0, 46);
    display.print("Status: ");
    display.println(tankStatus);

  }

  display.display();
}

// Send data to Blynk
void sendToBlynk() {

  if (Blynk.connected()) {

    if (distanceCM >= 0) {

      Blynk.virtualWrite(V0, distanceCM);
      Blynk.virtualWrite(V1, waterLevel);
      Blynk.virtualWrite(V2, tankStatus);

    }
    else {

      Blynk.virtualWrite(V2, "SENSOR ERROR");

    }

  }
}

// Main water-level monitoring function
void updateWaterLevel() {

  distanceCM = readDistance();

  if (distanceCM >= 0) {

    waterLevel = calculateWaterLevel(distanceCM);

    tankStatus = getTankStatus(waterLevel);

    // High-level notification
    if (waterLevel >= 80 && !highLevelNotified) {

      if (Blynk.connected()) {

        Blynk.logEvent(
          "water_high",
          "Warning! Water level reached 80%. Overflow risk!"
        );

        highLevelNotified = true;
      }

    }

    // Reset notification
    if (waterLevel <= 70) {
      highLevelNotified = false;
    }

  }
  else {

    tankStatus = "SENSOR ERROR";

  }

  displayData();

  sendToBlynk();

  Serial.print("Distance: ");
  Serial.print(distanceCM);

  Serial.print(" cm | Level: ");
  Serial.print(waterLevel);

  Serial.print("% | Status: ");
  Serial.println(tankStatus);
}

// Setup
void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // Initialize I2C
  Wire.begin(21, 22);

  // Initialize OLED
  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C
      )) {

    Serial.println("OLED not found!");

    while (true) {
      delay(100);
    }

  }

  // Starting screen
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 20);
  display.println("Water Level System");

  display.setCursor(0, 35);
  display.println("Starting...");

  display.display();

  // Connect to Blynk and WiFi
  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  // Monitor every 2 seconds
  timer.setInterval(
    2000L,
    updateWaterLevel
  );

  Serial.println("System Started!");

}

// Main loop
void loop() {

  Blynk.run();

  timer.run();

}
