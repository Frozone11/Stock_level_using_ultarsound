#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>        // for fabs()
#include <avr/pgmspace.h>  // for PROGMEM

// ----- OLED setup -----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C        // I2C address

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ----- HC-SR04 pins -----
const int trigA = 9;   // bottom sensor
const int echoA = 8;

const int trigB = 7;   // top sensor
const int echoB = 6;

// ----- Calibration: bottom (0..20 parts) in PROGMEM -----
const int NUM_BOTTOM_LEVELS = 21;

const float bottomLevelDist[NUM_BOTTOM_LEVELS] PROGMEM = {
  28.369, // 0
  27.875, // 1
  27.664, // 2
  26.730, // 3
  25.581, // 4
  24.215, // 5
  23.028, // 6
  21.722, // 7
  20.966, // 8
  19.773, // 9
  18.422, // 10
  17.057, // 11
  16.003, // 12
  13.995, // 13
  12.743, // 14
  12.283, // 15
  10.179, // 16
   8.921, // 17
   7.196, // 18
   5.998, // 19
   5.138  // 20
};

// ----- Calibration: top (0..20 parts) in PROGMEM -----
const int NUM_TOP_LEVELS = 21;

const float topLevelDist[NUM_TOP_LEVELS] PROGMEM = {
  18.044, // 0
  18.045, // 1
  18.049, // 2
  18.224, // 3
  18.045, // 4
  18.061, // 5
  18.108, // 6
  18.087, // 7
  18.044, // 8
  18.132, // 9
  18.239, // 10
  18.085, // 11
  18.043, // 12
  18.778, // 13
  18.826, // 14
  16.731, // 15
  15.999, // 16
  14.883, // 17
  13.737, // 18
  12.976, // 19
  11.777  // 20
};

// Helpers to read from PROGMEM
float getBottomLevelDist(uint8_t idx) {
  return pgm_read_float(&bottomLevelDist[idx]);
}

float getTopLevelDist(uint8_t idx) {
  return pgm_read_float(&topLevelDist[idx]);
}

// ----- Print interval -----
const unsigned long PRINT_INTERVAL = 1000; // ms
unsigned long lastPrintMillis = 0;

// ----- Ultrasonic distance -----
float readDistanceCm(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) return -1.0;

  return (duration * 0.0343f) / 2.0f;
}

// ----- Use nearest calibration value -----
int estimateBottomCount(float dCm) {
  if (dCm < 0) return -1;

  int bestIndex = 0;
  float bestError = 1e9;

  for (uint8_t i = 0; i < NUM_BOTTOM_LEVELS; i++) {
    float ref = getBottomLevelDist(i);
    float err = fabs(dCm - ref);
    if (err < bestError) {
      bestError = err;
      bestIndex = i;
    }
  }

  return bestIndex;
}

int estimateTopCount(float dCm) {
  if (dCm < 0) return -1;

  int bestIndex = 0;
  float bestError = 1e9;

  for (uint8_t i = 0; i < NUM_TOP_LEVELS; i++) {
    float ref = getTopLevelDist(i);
    float err = fabs(dCm - ref);
    if (err < bestError) {
      bestError = err;
      bestIndex = i;
    }
  }

  return bestIndex;
}

// ----- Draw OLED (no distances shown) -----
void drawScreen(int countBottom, int countTop)
{
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println(F("Stock Monitor"));

  // Bottom line
  display.setCursor(0, 16);
  display.print(F("Bottom: "));
  if (countBottom < 0) {
    display.println(F("ERR"));
  } else {
    display.print(countBottom);
    display.println(F(" pcs"));
  }

  // Top line with <15 logic
  display.setCursor(0, 32);
  display.print(F("Top   : "));
  if (countTop < 0) {
    display.println(F("ERR"));
  } else if (countTop < 15) {
    display.println(F("<15 pcs"));
  } else {
    display.print(countTop);
    display.println(F(" pcs"));
  }

  display.display();
}

// ----- Setup -----
void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(trigA, OUTPUT);
  pinMode(echoA, INPUT);
  pinMode(trigB, OUTPUT);
  pinMode(echoB, INPUT);

  Wire.begin();
  delay(200);

  Serial.println(F("Trying to init OLED..."));
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("OLED init FAILED"));
    while (true) {}
  }
  Serial.println(F("OLED init OK"));

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(F("Stock Monitor"));
  display.display();

  Serial.println(F("System started."));
}

// ----- Loop -----
void loop() {
  if (millis() - lastPrintMillis >= PRINT_INTERVAL) {
    lastPrintMillis = millis();

    // Read sensors
    float distBottom = readDistanceCm(trigA, echoA);
    delay(50);
    float distTop    = readDistanceCm(trigB, echoB);

    // Compute counts
    int countBottom = estimateBottomCount(distBottom);
    int countTop    = estimateTopCount(distTop);

    // ---- SERIAL: only stock numbers ----
    Serial.print(F("BOTTOM: "));
    if (countBottom < 0) {
      Serial.println(F("ERR"));
    } else {
      Serial.println(countBottom);
    }

    Serial.print(F("TOP   : "));
    if (countTop < 0) {
      Serial.println(F("ERR"));
    } else if (countTop < 15) {
      Serial.println(F("<15"));
    } else {
      Serial.println(countTop);
    }

    // ---- OLED output ----
    drawScreen(countBottom, countTop);
  }
}
