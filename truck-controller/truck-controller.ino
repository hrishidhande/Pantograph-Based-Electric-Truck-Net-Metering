#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

// Motor pins (Drive Motor via L298N) 
int in1 = D5; 
int in2 = D6; 
int in3 = D7; 
int in4 = D8;

// Steering Servo pin
const int servoPin = D4;    

// 🔥 Additional Servo pin (pantograph)
const int servoPin2 = D3;

// 🔥 LED PIN
const int ledPin = D2;

// 🔥 Permission pin (ESP32 se aayega)
#define PERMISSION_PIN D0

Servo steering;
Servo extraServo;

int STRAIGHT = 87;
int LEFT_TURN = 125;
int RIGHT_TURN = 52;

String command, lastCommand = "";
int SPEED = 400;
bool servoState = 0;

ESP8266WebServer server(80);

// ================= MOTOR =================
void Forward() {
  analogWrite(in1, SPEED);
  digitalWrite(in2, 0);
  analogWrite(in3, SPEED);
  digitalWrite(in4, 0);
}

void Backward() {
  digitalWrite(in1, 0);
  analogWrite(in2, SPEED);
  digitalWrite(in3, 0);
  analogWrite(in4, SPEED);
}

void StopMotor() {
  digitalWrite(in1, 0);
  digitalWrite(in2, 0);
  digitalWrite(in3, 0);
  digitalWrite(in4, 0);
}

// ============== Steering Servo =============
void TurnLeft() {
  steering.write(LEFT_TURN);
}

void TurnRight() {
  steering.write(RIGHT_TURN);
}

void Straight() {
  steering.write(STRAIGHT);
}

// 🔥 Extra Servo toggle (pantograph)
void ServoToggle() {
  if (!servoState) {
    extraServo.write(180);
    servoState = 1;
  } else {
    extraServo.write(0);
    servoState = 0;
  }
}

// ================= HTTP ====================
void HTTP_handleRoot() {
  server.send(200, "text/html", "RC CAR CONNECTED");
}

void handleNotFound() {
  server.send(404, "text/plain", "404 ERROR");
}

// ================= SETUP ===================
void setup() {
  Serial.begin(115200);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  pinMode(PERMISSION_PIN, INPUT);   // 🔥 added

  StopMotor();

  steering.attach(servoPin);
  Straight();

  extraServo.attach(servoPin2);
  extraServo.write(1);

  WiFi.mode(WIFI_AP);
  WiFi.softAP("RC_CAR");

  server.on("/", HTTP_handleRoot);
  server.onNotFound(handleNotFound);
  server.begin();
}

// ================= LOOP ====================
void loop() {
  server.handleClient();

  // 🔥 Permission check (sirf extra servo ke liye)
  int permission = digitalRead(PERMISSION_PIN);

  if (!server.hasArg("State")) return;

  command = server.arg("State");

  if (command != lastCommand) {
    lastCommand = command;

    if (command == "F") Forward();
    else if (command == "B") Backward();
    else if (command == "S") {
      StopMotor();
      Straight();
    }
    else if (command == "L") TurnLeft();
    else if (command == "R") TurnRight();
    else if (command == "C") Straight();

    // 🔥 EXTRA SERVO CONTROL (WITH PERMISSION)
    else if (command == "V") {
      if (permission == HIGH) {
        ServoToggle();   // ✅ allow
      }
      // ❌ else ignore (kuch nahi karega)
    }

    // 🔥 LED control
    else if (command == "W") digitalWrite(ledPin, HIGH);
    else if (command == "w") digitalWrite(ledPin, LOW);

    // Speed control
    else if (command == "0") SPEED = 60;
    else if (command == "1") SPEED = 70;
    else if (command == "2") SPEED = 81;
    else if (command == "3") SPEED = 95;
    else if (command == "4") SPEED = 105;
    else if (command == "5") SPEED = 122;
    else if (command == "6") SPEED = 150;
    else if (command == "7") SPEED = 196;
    else if (command == "8") SPEED = 272;
    else if (command == "9") SPEED = 400;
    else if (command == "q") SPEED = 1023;
  }
} 