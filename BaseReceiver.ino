#include <SoftwareSerial.h>

SoftwareSerial BTSerial(10, 11); 

const int dirPin = 2;
const int stepPin = 3;

int gyroZ = 0;
const int deadband = 2000; 

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);

  pinMode(dirPin, OUTPUT);
  pinMode(stepPin, OUTPUT);
  
  Serial.println("Receiver Ready. Waiting for gesture data...");
}

void loop() {
  if (BTSerial.available() > 0) {
    String incomingData = BTSerial.readStringUntil('\n');
    gyroZ = incomingData.toInt();
    
    Serial.print("Received Z: ");
    Serial.println(gyroZ);
  }

  if (gyroZ > deadband) {
    digitalWrite(dirPin, HIGH); 
    stepMotor(gyroZ);
  }
  else if (gyroZ < -deadband) {
    digitalWrite(dirPin, LOW); 
    stepMotor(abs(gyroZ));     
  }
}

void stepMotor(int rawSpeed) {
  int stepDelay = map(rawSpeed, deadband, 16000, 4000, 500);
  stepDelay = constrain(stepDelay, 500, 4000);

  digitalWrite(stepPin, HIGH);
  delayMicroseconds(stepDelay);
  digitalWrite(stepPin, LOW);
  delayMicroseconds(stepDelay);
}
