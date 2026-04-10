#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <WebSocketsClient.h>

const char* ssid     = "Messi.10";
const char* password = "12345678";

// Network Configuration
IPAddress local_IP(10, 109, 180, 20); 
IPAddress gateway (10, 109, 180, 248); 
IPAddress subnet  (255, 255, 255, 0);

// Sender Server Info
const char* server_ip   = "10.109.180.10"; 
const uint16_t server_port = 81;

WebSocketsClient webSocket;
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

// Constants
#define FLEX_THRESHOLD       400
#define FLEX_STOP_THRESHOLD  350
#define SERVO_MIN_US        1000
#define SERVO_MAX_US        2500
#define SERVO5_MIN           500
#define SERVO5_MID          1450
#define SERVO5_MAX          2400

// Prototypes
bool parseData(String input, int &f1, int &ax, int &ay, int &fa, int &fb, int &fs);
void controlServos(int flexVal, int ax, int ay);
void controlServo5(int flexA, int flexB);

void onWebSocketEvent(WStype_t type, uint8_t* payload, size_t length) {
  switch(type) {
    case WStype_DISCONNECTED:
      Serial.println("[WS] Disconnected!");
      break;
    case WStype_CONNECTED:
      Serial.println("[WS] Connected to Sender!");
      break;
    case WStype_TEXT:
      String msg = String((char*)payload);
      int flex1, ax, ay, flexA, flexB, flexStop;

      if (parseData(msg, flex1, ax, ay, flexA, flexB, flexStop)) {
        if (flexStop < FLEX_STOP_THRESHOLD) {
          controlServos(flex1, ax, ay);
        }
        controlServo5(flexA, flexB);

        static unsigned long lastP = 0;
        if(millis() - lastP > 500) {
          Serial.printf("Parsed: F1:%d AX:%d AY:%d FS:%d\n", flex1, ax, ay, flexStop);
          lastP = millis();
        }
      }
      break;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- RECEIVER CLIENT STARTING ---");

  Wire.begin(21, 22);
  pwm.begin();
  pwm.setPWMFreq(60);

  WiFi.config(local_IP, gateway, subnet);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected. Receiver IP: 10.109.180.20");
  webSocket.begin(server_ip, server_port, "/");
  webSocket.onEvent(onWebSocketEvent);
  webSocket.setReconnectInterval(3000);
}

void loop() {
  webSocket.loop();
}

bool parseData(String input, int &f1, int &ax, int &ay, int &fa, int &fb, int &fs) {
  int p1 = input.indexOf(',');
  int p2 = input.indexOf(',', p1 + 1);
  int p3 = input.indexOf(',', p2 + 1);
  int p4 = input.indexOf(',', p3 + 1);
  int p5 = input.indexOf(',', p4 + 1);
  
  if (p1 == -1 || p2 == -1 || p3 == -1 || p4 == -1 || p5 == -1) return false;

  f1 = input.substring(0, p1).toInt();
  ax = input.substring(p1 + 1, p2).toInt();
  ay = input.substring(p2 + 1, p3).toInt();
  fa = input.substring(p3 + 1, p4).toInt();
  fb = input.substring(p4 + 1, p5).toInt();
  fs = input.substring(p5 + 1).toInt();
  return true;
}

void controlServos(int flexVal, int ax, int ay) {
  ax = constrain(ax, -16000, 16000);
  ay = constrain(ay, -16000, 16000);

  int posAX     = map(ax, -16000, 16000, SERVO_MIN_US, SERVO_MAX_US);
  int posAX_inv = map(ax, -16000, 16000, SERVO_MAX_US, SERVO_MIN_US);
  int posAY     = map(ay, -16000, 16000, SERVO_MIN_US, SERVO_MAX_US);

  if (flexVal > FLEX_THRESHOLD) {
    pwm.writeMicroseconds(2, posAX);
    pwm.writeMicroseconds(4, posAY);
  } else {
    pwm.writeMicroseconds(0, posAX_inv);
    pwm.writeMicroseconds(1, posAX);
    pwm.writeMicroseconds(6, posAY);
  }
}

void controlServo5(int flexA, int flexB) {
  if (flexA > 600)      pwm.writeMicroseconds(5, SERVO5_MAX);
  else if (flexB > 350) pwm.writeMicroseconds(5, SERVO5_MIN);
  else                  pwm.writeMicroseconds(5, SERVO5_MID);
}