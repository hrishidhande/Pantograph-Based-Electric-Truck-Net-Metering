#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_INA219.h>
#include <LiquidCrystal_I2C.h>

// 🔹 WiFi
#define WIFI_SSID "OnePlus Nord CE 2 Lite 5G"
#define WIFI_PASSWORD "alok yerpude 2004"

// 🔹 Firebase
String firebaseHost = "https://pantograph-web-a4e67-default-rtdb.asia-southeast1.firebasedatabase.app/";

// 🔹 INA219 + LCD
Adafruit_INA219 ina219;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// 🔹 Pantograph Control Pin
#define PANTO_PIN 25

// 🔹 Time tracking
unsigned long lastUpdate = 0;
unsigned long lastLCD = 0;
unsigned long lastUpload = 0;
unsigned long lastReset = 0;
unsigned long lastControlCheck = 0;

// 🔹 Energy
double total_Wh = 0;
double energy_1min_Wh = 0;

void setup() {

  Serial.begin(115200);
  Wire.begin(21, 22);

  pinMode(PANTO_PIN, OUTPUT);
  digitalWrite(PANTO_PIN, LOW); // Default OFF

  // INA219
  ina219.begin();
  ina219.setCalibration_32V_1A();

  // LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();

  // WiFi connect
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println("\nWiFi Connected");

  lastUpdate = millis();
  lastReset = millis();
}

void loop() {

  // 🔹 Read sensor
  float busV = ina219.getBusVoltage_V();
  float shuntV = ina219.getShuntVoltage_mV() / 1000.0;
  float voltage = busV + shuntV;

  float current_A = ina219.getCurrent_mA() / 1000.0;
  if (current_A < 0) current_A = 0;

  // 🔹 Time delta
  unsigned long now = millis();
  double dt = (now - lastUpdate) / 1000.0;
  lastUpdate = now;

  // 🔹 Power & Energy
  double power_W = voltage * current_A;
  double energy_Wh = power_W * (dt / 3600.0);

  total_Wh += energy_Wh;
  energy_1min_Wh += energy_Wh;

  // 🔹 Reset 1 min 
  if (now - lastReset >= 60000) {
    energy_1min_Wh = 0;
    lastReset = now;
  }

  // 🔹 LCD update
  if (now - lastLCD >= 1000) {
    lastLCD = now;

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("V:");
    lcd.print(voltage, 2);
    lcd.print(" I:");
    lcd.print(current_A, 2);

    lcd.setCursor(0, 1);
    lcd.print("T:");
    lcd.print(total_Wh, 2);
    lcd.print(" 1m:");
    lcd.print(energy_1min_Wh, 2);
  }

  // 🔥 Firebase Upload (every 5 sec)
  if (WiFi.status() == WL_CONNECTED && (now - lastUpload >= 5000)) {

    lastUpload = now;

    HTTPClient http;

    String url = firebaseHost + "/data.json";

    http.begin(url);
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{";
    jsonData += "\"voltage\":" + String(voltage, 2) + ",";
    jsonData += "\"current\":" + String(current_A, 2) + ",";
    jsonData += "\"total_Wh\":" + String(total_Wh, 2);
    jsonData += "}";

    int response = http.PUT(jsonData);

    Serial.println("---- Firebase Upload ----");
    Serial.println(jsonData);
    Serial.print("Response: ");
    Serial.println(response);

    http.end();
  }

  // 🔥 Firebase Access Control (every 1 sec)
  if (WiFi.status() == WL_CONNECTED && (now - lastControlCheck >= 1000)) {

    lastControlCheck = now;

    HTTPClient httpGet;

    String getUrl = firebaseHost + "/control/access.json";

    httpGet.begin(getUrl);

    int httpCode = httpGet.GET();

    if (httpCode > 0) {

      String payload = httpGet.getString();
      payload.trim();  // important

      Serial.print("Access: ");
      Serial.println(payload);

      if (payload == "1") {
        digitalWrite(PANTO_PIN, HIGH);  // ON
        Serial.println("PANTOGRAPH ON");
      } else {
        digitalWrite(PANTO_PIN, LOW);   // OFF
        Serial.println("ACCESS DENIED");
      }
    }

    httpGet.end();
  }

  // 🔹 Serial monitor
  Serial.print("V: "); Serial.print(voltage);
  Serial.print(" I: "); Serial.print(current_A);
  Serial.print(" Total Wh: "); Serial.print(total_Wh);
  Serial.print(" 1min Wh: "); Serial.println(energy_1min_Wh);

  delay(200);
}


