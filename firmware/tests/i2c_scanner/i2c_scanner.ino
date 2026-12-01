// I2C scanner: the MPU6050 should appear at 0x68
#include <Wire.h>
void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("Scanning I2C...");
  for (byte a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) { Serial.print("Device at 0x"); Serial.println(a, HEX); }
  }
  Serial.println("Done.");
}
void loop() {}
