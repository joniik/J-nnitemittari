
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <INA226.h>

// OLED SH1106 128x64
Adafruit_SH1106G display(128, 64, &Wire, -1);

// INA226
INA226 ina226(0x40);

// Minimum voltage tracking
float minVoltage = 1000.0;

unsigned long lastReset = 0;
const unsigned long resetInterval = 15000;

// Startup animation
void startupAnimation() {

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  // Centered logo
  display.setTextSize(2);

  const char* logo = "BASS AUDI";

  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(logo, 0, 0, &x1, &y1, &w, &h);

  display.setCursor((128 - w) / 2, 12);
  display.print(logo);

  // Loading text
  display.setTextSize(1);
  display.setCursor(29, 38);
  display.print("INITIALIZING...");

  // Loading bar outline
  display.drawRect(14, 49, 100, 9, SH110X_WHITE);

  display.display();

  // Animate loading bar
  for (int progress = 0; progress <= 96; progress += 1.5) {

    display.fillRect(16, 51, progress, 5, SH110X_WHITE);

    display.display();

    delay(35);
  }

  delay(300);
}

void setup() {
  Serial.begin(115200);

  Wire.begin();

  if (!display.begin(0x3C, true)) {
    while (1) delay(10);
  }

  // Startup animation
  startupAnimation();

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 20);
  display.println("Starting INA226...");
  display.display();

  if (!ina226.begin()) {
    display.clearDisplay();
    display.setCursor(0, 20);
    display.println("INA226 NOT FOUND!");
    display.display();

    while (1) delay(10);
  }

  lastReset = millis();
}

void loop() {

  float voltage = ina226.getBusVoltage();

  // Update minimum voltage
  if (voltage < minVoltage) {
    minVoltage = voltage;
  }

  // Reset minimum every 15 seconds
  if (millis() - lastReset >= resetInterval) {
    minVoltage = voltage;
    lastReset = millis();
  }

  // Serial monitor
  Serial.print("Voltage: ");
  Serial.print(voltage, 3);
  Serial.print(" V | Min 15s: ");
  Serial.println(minVoltage, 3);

  // OLED
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  // LOGO
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("BASS AUDI");

  // Large centered voltage
  display.setTextSize(3);

  char voltageText[16];
  snprintf(voltageText, sizeof(voltageText), "%.2fV", voltage);

  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(voltageText, 0, 0, &x1, &y1, &w, &h);

  int x = (128 - w) / 2;
  int y = 19;

  display.setCursor(x, y);
  display.print(voltageText);

  // Minimum voltage in lower right corner
  display.setTextSize(1);

  display.drawLine(0, 48, 127, 48, SH110X_WHITE);
  display.drawLine(0, 12, 127, 12, SH110X_WHITE);

  char minText[20];
  snprintf(minText, sizeof(minText), "MIN %.2fV", minVoltage);

  display.getTextBounds(minText, 0, 0, &x1, &y1, &w, &h);

  display.setCursor(128 - w - 2, 55);
  display.print(minText);

  display.display();

  delay(25);
}
