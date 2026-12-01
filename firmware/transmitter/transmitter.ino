// ============================================================
// TRANSMITTER — Glove Arduino Uno  (FIXED init order)
// NRF24L01 initialized BEFORE MPU6050 calibration
//
// NRF24L01:  VCC→3.3V, GND→GND, CE→9, CSN→10,
//            SCK→13, MISO→12, MOSI→11
// MPU6050:   VCC→5V, GND→GND, SDA→A4, SCL→A5, AD0→GND
// ============================================================

#include <SPI.h>
#include <RF24.h>
#include <Wire.h>
#include <MPU6050_light.h>
#include <avr/wdt.h>

RF24 radio(9, 10);
const byte address[6] = "SIAM1";

MPU6050 mpu(Wire);

const float T_FWD  = -15.0;
const float T_BWD  =  15.0;
const float T_LEFT = -15.0;
const float T_RGT  =  15.0;

#define CMD_STOP     0
#define CMD_FORWARD  1
#define CMD_BACKWARD 2
#define CMD_LEFT     3
#define CMD_RIGHT    4

void setup() {
  wdt_disable();
  Serial.begin(9600);
  delay(100);

  // ── STEP 1: NRF24L01 FIRST ──────────────────────────────
  if (!radio.begin()) {
    Serial.println("NRF24L01 not found! Check wiring.");
    while (true) delay(1000);
  }
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(100);
  radio.setRetries(15, 15);
  radio.stopListening();
  Serial.println("NRF24L01 ready.");
  delay(100);

  // ── STEP 2: MPU6050 SECOND ──────────────────────────────
  Wire.begin();
  Wire.setWireTimeout(3000, true);

  byte status = 255;
  for (int i = 0; i < 5 && status != 0; i++) {
    status = mpu.begin();
    delay(300);
  }
  if (status != 0) {
    Serial.println("MPU6050 not found! Check SDA->A4, SCL->A5");
    while (true) delay(1000);
  }
  Serial.println("MPU6050 found. Calibrating - keep FLAT and STILL...");
  delay(500);

  // ── STEP 3: CALIBRATE LAST (takes ~1-2s) ────────────────
  mpu.calcOffsets();
  Serial.println("Done! Tilt to drive.");

  wdt_enable(WDTO_2S);
}

void loop() {
  wdt_reset();

  // I2C hang guard
  if (Wire.getWireTimeoutFlag()) {
    Wire.clearWireTimeoutFlag();
    uint8_t cmd = CMD_STOP;
    radio.write(&cmd, sizeof(cmd));
    return;
  }

  // MPU hang guard
  unsigned long t = millis();
  mpu.update();
  if (millis() - t > 200) {
    uint8_t cmd = CMD_STOP;
    radio.write(&cmd, sizeof(cmd));
    return;
  }

  float pitch = mpu.getAngleX();
  float roll  = mpu.getAngleY();

  uint8_t cmd = CMD_STOP;
  const char* label = "STOP";

  if      (pitch < T_FWD)  { cmd = CMD_FORWARD;  label = "FORWARD";  }
  else if (pitch > T_BWD)  { cmd = CMD_BACKWARD; label = "BACKWARD"; }
  else if (roll  < T_LEFT) { cmd = CMD_LEFT;      label = "LEFT";     }
  else if (roll  > T_RGT)  { cmd = CMD_RIGHT;     label = "RIGHT";    }

  bool sent = radio.write(&cmd, sizeof(cmd));

  Serial.print("Pitch: "); Serial.print(pitch, 1);
  Serial.print("  Roll: "); Serial.print(roll, 1);
  Serial.print("  CMD: "); Serial.print(label);
  Serial.println(sent ? "  [OK]" : "  [FAIL]");

  delay(50);
}
