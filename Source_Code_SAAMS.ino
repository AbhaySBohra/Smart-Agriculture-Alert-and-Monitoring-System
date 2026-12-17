//Source Code for SAAMS: Smart Agriculture Alert and Management System
//Written by Abhay Shankar Bohra (23UECE7003) [IV Year, ECE, MBM University, Jodhpur]
//For any queries contact @ bohraabhay04@gmail.com

#define BLYNK_TEMPLATE_ID   "TMPL3Y7oQdjHL"
#define BLYNK_TEMPLATE_NAME "SAAMS"
#define BLYNK_AUTH_TOKEN    "jWOBFy0hhQ6bE6Y3Dc7TGbGhZ86uMHdi"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Wire.h>

char ssid[] = "Abhay";
char pass[] = "00000000";

// ── Pins ─────────────────────────────
#define DHTPIN      4
#define SOIL_PIN    34
#define PIR_PIN     5
#define RELAY_PIN   18
#define BUTTON_PIN  23

// ── Relay (Active LOW) ───────────────
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

// ── Soil Calibration ────────────────
#define SOIL_DRY  2800
#define SOIL_WET  1100

// ── Virtual Pins ────────────────────
#define VPIN_TEMP       V0
#define VPIN_HUM        V1
#define VPIN_SOIL       V3
#define VPIN_PIR_STATUS V5
#define VPIN_PIR_TOGGLE V6
#define VPIN_RELAY      V12

// ── Objects ─────────────────────────
DHT dht(DHTPIN, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);
BlynkTimer timer;

// ── Global Variables ────────────────
float temp = 0;
float hum  = 0;

bool pirEnabled = false;
bool relayState = RELAY_OFF;
bool lastBtnState = HIGH;
bool lastPIRState = LOW;

// ── Blynk Callbacks ─────────────────
BLYNK_CONNECTED() {
  Blynk.syncVirtual(VPIN_RELAY);
  Blynk.syncVirtual(VPIN_PIR_TOGGLE);
}

BLYNK_WRITE(VPIN_RELAY) {
  relayState = param.asInt() ? RELAY_ON : RELAY_OFF;
  digitalWrite(RELAY_PIN, relayState);
}

BLYNK_WRITE(VPIN_PIR_TOGGLE) {
  pirEnabled = param.asInt();
  if (!pirEnabled) {
    Blynk.virtualWrite(VPIN_PIR_STATUS, 0);
  }
}

// ── Sensor Functions ────────────────
void readDHT() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t) && !isnan(h)) {
    temp = t;
    hum  = h;

    Blynk.virtualWrite(VPIN_TEMP, temp);
    Blynk.virtualWrite(VPIN_HUM, hum);

    Serial.printf("[DHT] T:%.1fC  H:%.0f%%\n", temp, hum);
  } else {
    Serial.println("[DHT] Read failed!");
  }
}

void readSoil() {
  int raw = analogRead(SOIL_PIN);
  int moisture = constrain(map(raw, SOIL_DRY, SOIL_WET, 0, 100), 0, 100);

  Blynk.virtualWrite(VPIN_SOIL, moisture);
  Serial.printf("[Soil] %d%%\n", moisture);
}

void checkPIR() {
  if (!pirEnabled) return;

  bool current = digitalRead(PIR_PIN);

  // Detect only rising edge (no spam)
  if (current == HIGH && lastPIRState == LOW) {
    Blynk.logEvent("pirmotion", "Motion Detected!");
    Serial.println("[PIR] Motion detected!");
  }

  Blynk.virtualWrite(VPIN_PIR_STATUS, current ? 255 : 0);
  lastPIRState = current;
}

void checkButton() {
  bool current = digitalRead(BUTTON_PIN);

  if (current == LOW && lastBtnState == HIGH) {
    relayState = (relayState == RELAY_ON) ? RELAY_OFF : RELAY_ON;
    digitalWrite(RELAY_PIN, relayState);

    Blynk.virtualWrite(VPIN_RELAY, relayState == RELAY_ON ? 1 : 0);
    Serial.println("[BTN] Relay toggled");
  }

  lastBtnState = current;
}

// ── LCD Update ──────────────────────
void updateLCD() {
  int raw = analogRead(SOIL_PIN);
  int moisture = constrain(map(raw, SOIL_DRY, SOIL_WET, 0, 100), 0, 100);

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp, 1);
  lcd.print("C ");

  lcd.setCursor(9, 0);
  lcd.print("H:");
  lcd.print((int)hum);
  lcd.print("% ");

  lcd.setCursor(0, 1);
  lcd.print("S:");
  lcd.print(moisture);
  lcd.print("% ");

  lcd.setCursor(6, 1);
  lcd.print(pirEnabled ? "M:ON " : "M:OFF");

  lcd.setCursor(11, 1);
  lcd.print(relayState == RELAY_ON ? "W:ON " : "W:OFF");
}

// ── Setup ───────────────────────────
void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);  // Pump OFF

  Serial.begin(115200);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SAAMS Starting");

  pinMode(PIR_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  dht.begin();

  // WiFi + Blynk
  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected");
    lcd.setCursor(0, 1);
    lcd.print("WiFi OK");
  } else {
    Serial.println("\nWiFi Failed");
    lcd.setCursor(0, 1);
    lcd.print("No WiFi");
  }

  delay(1500);
  lcd.clear();

  // Timers
  timer.setInterval(2000L, readDHT);
  timer.setInterval(1000L, readSoil);
  timer.setInterval(500L,  checkPIR);
  timer.setInterval(100L,  checkButton);
  timer.setInterval(1000L, updateLCD);
}

// ── Loop ────────────────────────────
void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    Blynk.run();
  }
  timer.run();
}