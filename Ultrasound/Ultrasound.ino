// Two HC-SR04 sensors on Arduino Uno
// Sensor A: bottom covers
// Sensor B: top covers

const int trigA = 9;
const int echoA = 8;

const int trigB = 7;
const int echoB = 6;

// ---- Calibration (in cm) ----
// Measure these with a ruler and adjust:
float bottom_empty_cm = 40.0;  // distance when bottom-covers bin is EMPTY
float bottom_full_cm  = 10.0;  // distance when bin is FULL

float top_empty_cm    = 40.0;  // distance when top-covers bin is EMPTY
float top_full_cm     = 10.0;  // distance when bin is FULL

// ---- Print interval (1 second) ----
const unsigned long PRINT_INTERVAL = 1000; // ms
unsigned long lastPrintMillis = 0;

// ---- Helper: measure distance for one HC-SR04 ----
float readDistanceCm(int trigPin, int echoPin) {
  // Ensure trigger is LOW
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // 10 µs trigger pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read echo time (with timeout: 30 ms ~ 5m)
  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) {
    // No valid echo -> return negative to indicate error
    return -1.0;
  }

  // Speed of sound ≈ 343 m/s => 0.0343 cm/µs
  // Distance is (time * speed) / 2 (there and back)
  float distance = (duration * 0.0343f) / 2.0f;
  return distance;
}

// Map distance to percent level (0–100)
float distanceToLevel(float distance, float emptyDist, float fullDist) {
  if (distance < 0) {
    return -1.0;  // invalid
  }

  float range = emptyDist - fullDist;
  if (range == 0) {
    return -1.0;
  }

  float level = (emptyDist - distance) * 100.0f / range;

  // Clamp to 0–100
  if (level < 0)   level = 0;
  if (level > 100) level = 100;

  return level;
}

void setup() {
  Serial.begin(115200);

  pinMode(trigA, OUTPUT);
  pinMode(echoA, INPUT);

  pinMode(trigB, OUTPUT);
  pinMode(echoB, INPUT);

  Serial.println("Stock level monitor started");
}

void loop() {
  unsigned long now = millis();

  // Only read + print once per second
  if (now - lastPrintMillis >= PRINT_INTERVAL) {
    lastPrintMillis = now;

    // ---- Read bottom covers sensor ----
    float distBottom = readDistanceCm(trigA, echoA);
    delay(50);  // small delay to avoid cross-talk between sensors

    // ---- Read top covers sensor ----
    float distTop = readDistanceCm(trigB, echoB);

    float levelBottom = distanceToLevel(distBottom, bottom_empty_cm, bottom_full_cm);
    float levelTop    = distanceToLevel(distTop,    top_empty_cm,    top_full_cm);

    Serial.println("-----");

    Serial.print("Bottom station - distance: ");
    if (distBottom < 0) {
      Serial.println("no echo");
    } else {
      Serial.print(distBottom);
      Serial.print(" cm, stock level: ");
      if (levelBottom < 0) {
        Serial.println("N/A");
      } else {
        Serial.print(levelBottom, 1);
        Serial.println(" %");
      }
    }

    Serial.print("Top station    - distance: ");
    if (distTop < 0) {
      Serial.println("no echo");
    } else {
      Serial.print(distTop);
      Serial.print(" cm, stock level: ");
      if (levelTop < 0) {
        Serial.println("N/A");
      } else {
        Serial.print(levelTop, 1);
        Serial.println(" %");
      }
    }
  }

  // no big delay here; loop just spins until the next 1s mark
}
