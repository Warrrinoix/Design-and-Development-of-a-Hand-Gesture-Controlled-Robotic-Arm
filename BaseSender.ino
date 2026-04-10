#include "Wire.h" 
#include <SoftwareSerial.h>
 
const int MPU_ADDR = 0x68; 
SoftwareSerial BTSerial(10, 11); // RX, TX
 
int16_t accelerometer_x, accelerometer_y, accelerometer_z; 
int16_t gyro_x, gyro_y, gyro_z; 
int16_t temperature; 
 
void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600); // Normal operating baud rate

  Wire.begin();
  Wire.beginTransmission(MPU_ADDR); 
  Wire.write(0x6B); // Wake up the MPU6050
  Wire.write(0);    
  Wire.endTransmission(true);

  Serial.println("Sender Ready. Reading Gyroscope...");
}
 
void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); 
  Wire.endTransmission(false); 
  Wire.requestFrom(MPU_ADDR, 7*2, true); 
  
  accelerometer_x = Wire.read()<<8 | Wire.read(); 
  accelerometer_y = Wire.read()<<8 | Wire.read(); 
  accelerometer_z = Wire.read()<<8 | Wire.read(); 
  temperature = Wire.read()<<8 | Wire.read(); 
  gyro_x = Wire.read()<<8 | Wire.read(); 
  gyro_y = Wire.read()<<8 | Wire.read(); 
  gyro_z = Wire.read()<<8 | Wire.read(); 
  
  // Send the Z-axis rotation to the Receiver
  BTSerial.println(gyro_z);
 
  // Print to PC for debugging
  Serial.print("Sending gZ: "); 
  Serial.println(gyro_z);
  
  delay(50); // Small delay to prevent flooding the Bluetooth buffer
}
