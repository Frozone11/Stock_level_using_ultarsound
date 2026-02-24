# Ultrasound – Dual HC-SR04 Raw Reader with OLED
The Cod for the arduino is Ultrasound2.ino
This project reads **two HC-SR04 ultrasonic distance sensors** (top and bottom) and displays their **raw echo pulse durations** on both:

- the **Serial Monitor** (over USB)
- a **128×64 I²C OLED display** using the Adafruit SSD1306 library

It’s intended for quick debugging and data collection of ultrasonic sensor readings, without any distance (cm) conversion or extra logic.

---

## Hardware

- Arduino (e.g. Uno, Nano, etc.)
- 2 × HC-SR04 ultrasonic sensors
- 1 × 128×64 I²C OLED display (SSD1306, address `0x3C`)
- Jumper wires

### Pin connections

#### Bottom sensor (HC-SR04)
- `trigBottom` → **D9**
- `echoBottom` → **D8**

#### Top sensor (HC-SR04)
- `trigTop` → **D7**
- `echoTop` → **D6**

#### OLED (I²C)
- `VCC` → 5V (or 3.3V depending on module)
- `GND` → GND
- `SCL` → Arduino **A5** (I²C clock)
- `SDA` → Arduino **A4** (I²C data)

*(On some boards, SDA/SCL are also broken out as separate pins.)*

---

## Software & Libraries

Required libraries (install via Arduino Library Manager):

- **Adafruit GFX Library**
- **Adafruit SSD1306**
- **Wire** (built-in)

Main sketch file:

- `Ultrasound2/Ultrasound2.ino`

---

## How it works

In the main loop:

1. Each HC-SR04 is triggered and the **raw echo time in microseconds** is measured using `pulseIn()`.
2. The raw values are printed to the **Serial Monitor** in this format:

   ```text
   Bottom_raw: 13244 | Top_raw: 7812
