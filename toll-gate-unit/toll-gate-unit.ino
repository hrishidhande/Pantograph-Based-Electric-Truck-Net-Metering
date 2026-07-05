#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

Servo servoStart;
Servo servoEnd;

#define SERVO_START_PIN  13
#define SERVO_END_PIN    12

// WiFi
#define WIFI_SSID "YOUR_WIFI"
#define WIFI_PASSWORD "YOUR_PASSWORD"

// Firebase
String host = "https://pantograph-web-a4e67-default-rtdb.asia-southeast1.firebasedatabase.app/";

// RFID pins
#define SS_1 5
#define SS_2 15
#define RST_PIN 4

MFRC522 rfid1(SS_1, RST_PIN); // START
MFRC522 rfid2(SS_2, RST_PIN); // END

LiquidCrystal_I2C lcd(0x27, 16, 2);  // address 0x27

void setup() {
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SYSTEM READY");

  // START SERVO SETUP
  servoStart.setPeriodHertz(50);                 
  servoStart.attach(SERVO_START_PIN, 500, 2400); 
  delay(500);                                    
  servoStart.write(90);   // initial position
  delay(1000);

  // END SERVO SETUP (same as above)
  servoEnd.setPeriodHertz(50);                 
  servoEnd.attach(SERVO_END_PIN, 500, 2400); 
  delay(500);                                    
  servoEnd.write(90);   // initial position
  delay(1000);

  SPI.begin();
  rfid1.PCD_Init();
  rfid2.PCD_Init();

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");
}

void openStartGate() {
  Serial.println("START GATE OPEN 🚪");

  servoStart.write(0);   // open
  delay(10000);           // vehicle passing time
  servoStart.write(90);    // close

  Serial.println("START GATE CLOSE ❌");
}

void openEndGate() {
  Serial.println("END GATE OPEN 🚪");

  servoEnd.write(0);   // open
  delay(10000);         // vehicle passing time
  servoEnd.write(90);    // close

  Serial.println("END GATE CLOSE ❌");
}

String getUID(MFRC522 &rfid) {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  return uid;
}

// Firebase GET
String firebaseGET(String path) {
  HTTPClient http;
  http.begin(host + path + ".json");
  http.GET();
  String payload = http.getString();
  http.end();
  payload.trim();
  return payload;
}

// Firebase PUT
void firebasePUT(String path, String data) {
  HTTPClient http;
  http.begin(host + path + ".json");
  http.addHeader("Content-Type", "application/json");
  http.PUT(data);
  http.end();
}

void loop() {

  // ================= START GATE =================
  if (rfid1.PICC_IsNewCardPresent() && rfid1.PICC_ReadCardSerial()) {

    String uid = getUID(rfid1);
    Serial.println("START: " + uid);

    // Check user exist or not
    String data = firebaseGET("/vehicles/" + uid);

    if (data == "null" || data.length() < 5) {

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("UNKNOWN USER");
      delay(300);
      lcd.setCursor(0, 1);
      lcd.print("ENTRY DENIED");

      Serial.println("UNKNOWN USER ❌");
      return;
    }

    // Get vehicle number
    String vehicleNo = firebaseGET("/vehicles/" + uid + "/vehicleNo");
    vehicleNo.replace("\"", "");

    float balance = firebaseGET("/vehicles/" + uid + "/balance").toFloat();
    float session = firebaseGET("/vehicles/" + uid + "/session").toFloat();

    if (balance > 0 && session == 0) {

    // ✅ Valid Entry
      firebasePUT("/vehicles/" + uid + "/session", "1");
      firebasePUT("/control/access", "1");

      openStartGate();

      // 📟 LCD display
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Veh: " + vehicleNo);
      delay(300);
      lcd.setCursor(0, 1);
      lcd.print("ENTRY ALLOWED");

      Serial.println("ENTRY ALLOWED ✅");

    } 
    else if (session == 1) {

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Veh: " + vehicleNo);
      delay(300);
      lcd.setCursor(0, 1);
      lcd.print("ALREADY INSIDE");
      // ⚠️ Already inside → DO NOTHING with access
      Serial.println("ALREADY INSIDE ❌");

    } 
    else {

      // ❌ Low balance → deny entry
      firebasePUT("/control/access", "0");

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Veh: " + vehicleNo);
      delay(300);
      lcd.setCursor(0, 1);
      lcd.print("LOW BALANCE");

      Serial.println("LOW BALANCE ❌");
    }

    rfid1.PICC_HaltA();   // stop multiple reads
    delay(1500);
  }

  // ================= END GATE =================
  if (rfid2.PICC_IsNewCardPresent() && rfid2.PICC_ReadCardSerial()) {

    String uid = getUID(rfid2);
    Serial.println("END: " + uid);

    // Check user exist or not
    String data = firebaseGET("/vehicles/" + uid);

    if (data == "null" || data.length() < 5) {

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("UNKNOWN USER");
      delay(300);
      lcd.setCursor(0, 1);
      lcd.print("ENTRY DENIED");

      Serial.println("UNKNOWN USER ❌");
      return;
    }

    // Get vehicle number
    String vehicleNo = firebaseGET("/vehicles/" + uid + "/vehicleNo");
    vehicleNo.replace("\"", "");

    float balance = firebaseGET("/vehicles/" + uid + "/balance").toFloat();
    float session = firebaseGET("/vehicles/" + uid + "/session").toFloat();

    if (session == 1) {

      firebasePUT("/vehicles/" + uid + "/session", "0");
      firebasePUT("/control/access", "0");

      openEndGate();  

      // 📟 LCD display
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Veh: " + vehicleNo);
      delay(300);
      lcd.setCursor(0, 1);
      lcd.print("EXIT DONE");

      Serial.println("EXIT DONE ✅");

    } else {

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Veh: " + vehicleNo);
      delay(300);
      lcd.setCursor(0, 1);
      lcd.print("NOT ENTERED ");

      Serial.println("NOT ENTERED ❌");
    }

    rfid2.PICC_HaltA();   // stop multiple reads
    delay(1500);
  }
}