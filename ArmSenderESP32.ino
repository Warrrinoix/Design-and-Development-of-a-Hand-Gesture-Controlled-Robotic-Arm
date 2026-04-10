#include <WiFi.h>
#include <Wire.h>
#include <MPU6050.h>
#include <WebSocketsServer.h>

// WiFi Credentials
const char* ssid     = "Messi.10";
const char* password = "12345678";

// Network Configuration
IPAddress local_IP(10, 109, 180, 10);  
IPAddress gateway (10, 109, 180, 248); 
IPAddress subnet  (255, 255, 255, 0);

WebSocketsServer webSocket(81);
MPU6050 mpu;

// Pin Definitions
const int flex1Pin    = 35;
const int flexAPin    = 34;
const int flexBPin    = 32;
const int flexStopPin = 33;

void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  if (type == WStype_CONNECTED) {
    Serial.printf("[%u] Client connected\n", num);
  } else if (type == WStype_DISCONNECTED) {
    Serial.printf("[%u] Client disconnected\n", num);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- SENDER SERVER STARTING ---");

  Wire.begin(21, 22);
  mpu.initialize();
  if (!mpu.testConnection()) {
    Serial.println("MPU6050 fail! Check wiring.");
  }

  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("Static IP Failed to configure");
  }

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected. Server IP: 10.109.180.10");
  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
}

void loop() {
  webSocket.loop();

  static unsigned long lastSend = 0;
  if (millis() - lastSend > 50) { // 20Hz Update Rate
    // Read all sensors
    int flex1    = analogRead(flex1Pin);
    int flexA    = analogRead(flexAPin);
    int flexB    = analogRead(flexBPin);
    int flexStop = analogRead(flexStopPin);
    
    int16_t ax, ay, az;
    mpu.getAcceleration(&ax, &ay, &az);

    // Build the 6-value string
    String msg = String(flex1)    + "," + 
                 String(ax)       + "," + 
                 String(ay)       + "," + 
                 String(flexA)    + "," + 
                 String(flexB)    + "," + 
                 String(flexStop);

    webSocket.broadcastTXT(msg);
    lastSend = millis();
  }

  static unsigned long lastHb = 0;
  if (millis() - lastHb > 2000) {
    Serial.println("Server heartbeat: Waiting/Sending...");
    lastHb = millis();
  }
}