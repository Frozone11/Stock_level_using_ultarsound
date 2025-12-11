#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ----- OLED setup -----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ----- HC-SR04 pins -----
const int trigBottom = 9;
const int echoBottom = 8;

const int trigTop    = 7;
const int echoTop    = 6;

// ----- Print interval -----
const unsigned long PRINT_INTERVAL = 200;
unsigned long lastPrintMillis = 0;

// ----- RAW ultrasonic read -----
long readRawUS(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // raw pulse duration in microseconds (no cm conversion)
  long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) return -1;  // timeout
  return duration;
}

// ----- Draw OLED with raw data -----
void drawScreen(long rawBottom, long rawTop)
{
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println(F("Raw Sensor Monitor"));

  // Bottom
  display.setCursor(0, 16);
  display.print(F("Bottom: "));
  if (rawBottom < 0) {
    display.println(F("ERR"));
  } else {
    display.println(rawBottom);
  }

  // Top
  display.setCursor(0, 32);
  display.print(F("Top   : "));
  if (rawTop < 0) {
    display.println(F("ERR"));
  } else {
    display.println(rawTop);
  }

  display.display();
}

// ----- Setup -----
void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(trigBottom, OUTPUT);
  pinMode(echoBottom, INPUT);
  pinMode(trigTop, OUTPUT);
  pinMode(echoTop, INPUT);

  Wire.begin();
  delay(200);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("OLED init FAILED"));
    while (true) {}
  }

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(F("Raw Sensor Monitor"));
  display.display();

  Serial.println(F("System started."));
}

// ----- Loop -----
void loop() {
  // Raw pulse values
  long rawBottom = readRawUS(trigBottom, echoBottom);
  long rawTop    = readRawUS(trigTop, echoTop);

  // ---- SERIAL PRINT RAW ----
  Serial.print(F("Bottom_raw: "));
  Serial.print(rawBottom);
  Serial.print(F(" | Top_raw: "));
  Serial.println(rawTop);

  // ---- OLED ----
  drawScreen(rawBottom, rawTop);
}

