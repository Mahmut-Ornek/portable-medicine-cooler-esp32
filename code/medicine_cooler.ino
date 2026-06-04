#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pin Definitions
#define ONE_WIRE_BUS   4    // DS18B20 data pin
#define MOSFET_PIN     25   // Peltier PWM
#define FAN_PIN        26   // Fan relay / transistor
#define BUZZER_PIN     27   // Buzzer
#define RED_LED_PIN    32   // Alert LED
#define GREEN_LED_PIN  33   // OK LED

// OLED
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define OLED_RESET     -1
#define OLED_ADDRESS   0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Temperature Sensor
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// PWM Settings
#define LEDC_FREQ        5000   // 5 kHz PWM frequency
#define LEDC_RESOLUTION  8      // 8-bit resolution, duty 0-255

// Temperature Thresholds
const float TEMP_TARGET   = 5.0;
const float TEMP_MAX_OK   = 8.0;
const float TEMP_ALERT    = 10.0;
const float TEMP_MIN_OK   = 2.0;

// Buzzer Beep Settings
#define BEEP_DURATION_MS  300
#define BEEP_INTERVAL_MS  2000

// Global State
float currentTemp       = 0.0;
bool  alertActive       = false;
unsigned long lastBeep  = 0;
unsigned long lastRead  = 0;

#define READ_INTERVAL_MS 1000

// Calculate Peltier PWM duty cycle
uint8_t calculatePeltierDuty(float temp) {
  if (temp <= TEMP_TARGET) {
    return 80;
  }

  if (temp >= TEMP_ALERT) {
    return 255;
  }

  float ratio = (temp - TEMP_TARGET) / (TEMP_ALERT - TEMP_TARGET);
  return (uint8_t)(80 + ratio * (255 - 80));
}

// OLED Display
void updateDisplay(float temp, uint8_t duty, bool alert) {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 0);
  display.print("MEDICINE COOLER");

  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 16);
  display.print("T: ");

  if (temp == DEVICE_DISCONNECTED_C) {
    display.print("--");
  } else {
    display.print(temp, 1);
    display.print("C");
  }

  display.setTextSize(1);
  display.setCursor(0, 38);
  display.print("Target: ");
  display.print(TEMP_TARGET, 0);
  display.print("C");

  display.setCursor(0, 48);
  display.print("Peltier: ");
  display.print(map(duty, 0, 255, 0, 100));
  display.print("%");

  display.setCursor(0, 58);
  if (alert) {
    display.print("!! TEMP ALERT !!");
  } else {
    display.print("Status: OK");
  }

  display.display();
}

// Alert: LEDs + Buzzer
void handleAlert(bool alert) {
  if (alert) {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);

    unsigned long now = millis();

    if (now - lastBeep >= BEEP_INTERVAL_MS) {
      lastBeep = now;

      ledcWriteTone(BUZZER_PIN, 1000);
      delay(BEEP_DURATION_MS);
      ledcWriteTone(BUZZER_PIN, 0);
    }

  } else {
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);

    ledcWriteTone(BUZZER_PIN, 0);
  }
}

// Setup
void setup() {
  Serial.begin(115200);
  Serial.println("Portable Medicine Cooler starting...");

  pinMode(FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  // Fans always on when system is running
  digitalWrite(FAN_PIN, HIGH);

  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);

  // New ESP32 Core 3.x LEDC API
  // Attach PWM directly to the MOSFET pin
  ledcAttach(MOSFET_PIN, LEDC_FREQ, LEDC_RESOLUTION);
  ledcWrite(MOSFET_PIN, 0);

  // Attach buzzer pin for tone generation
  ledcAttach(BUZZER_PIN, 2000, 8);
  ledcWriteTone(BUZZER_PIN, 0);

  // OLED setup
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED not found! Check wiring.");
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(20, 25);
    display.print("Initializing...");
    display.display();
  }

  // Temperature sensor setup
  sensors.begin();

  Serial.print("DS18B20 devices found: ");
  Serial.println(sensors.getDeviceCount());

  delay(1500);
  Serial.println("System ready.");
}

// Loop
void loop() {
  unsigned long now = millis();

  if (now - lastRead >= READ_INTERVAL_MS) {
    lastRead = now;

    sensors.requestTemperatures();
    currentTemp = sensors.getTempCByIndex(0);

    alertActive = (currentTemp == DEVICE_DISCONNECTED_C) ||
                  (currentTemp > TEMP_ALERT) ||
                  (currentTemp < TEMP_MIN_OK);

    uint8_t duty = 0;

    if (currentTemp != DEVICE_DISCONNECTED_C) {
      duty = calculatePeltierDuty(currentTemp);
    } else {
      duty = 255;
      Serial.println("WARNING: Sensor disconnected!");
    }

    // New ESP32 Core 3.x API: use pin, not channel
    ledcWrite(MOSFET_PIN, duty);

    updateDisplay(currentTemp, duty, alertActive);

    Serial.print("Temp: ");
    Serial.print(currentTemp);
    Serial.print(" C | Peltier: ");
    Serial.print(map(duty, 0, 255, 0, 100));
    Serial.print("% | Alert: ");
    Serial.println(alertActive ? "YES" : "NO");
  }

  handleAlert(alertActive);
}
