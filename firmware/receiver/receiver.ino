// ============================================================
// RECEIVER — Car Arduino Uno
// NRF24L01 + L298N
//
// NRF24L01:  VCC→3.3V, GND→GND, CE→9, CSN→10,
//            SCK→13, MISO→12, MOSI→11
// 100µF capacitor across NRF24L01 VCC and GND
//
// L298N:     ENA→3(PWM), IN1→4, IN2→5,
//            IN3→6, IN4→7, ENB→8(PWM)
//            GND→GND, VMS→External 7-12V battery
//
// ⚠️ ENA moved to Pin 3, ENB moved to Pin 8
//    because Pin 9 and 10 are used by NRF24L01
// ============================================================

#include <SPI.h>
#include <RF24.h>

RF24 radio(9, 10);                    // CE=9, CSN=10
const byte address[6] = "SIAM1";     // must match transmitter

// --- L298N pins (ENA/ENB moved to 3 and 8) ---
const int ENA = 3;
const int IN1 = 4;
const int IN2 = 5;
const int IN3 = 6;
const int IN4 = 7;
const int ENB = 8;

const int MOTOR_SPEED = 180;
const int TURN_SPEED  = 150;

#define CMD_STOP     0
#define CMD_FORWARD  1
#define CMD_BACKWARD 2
#define CMD_LEFT     3
#define CMD_RIGHT    4

unsigned long lastReceiveTime = 0;
const unsigned long SIGNAL_TIMEOUT = 300;

void moveForward() {
  analogWrite(ENA, MOTOR_SPEED); analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}
void moveBackward() {
  analogWrite(ENA, MOTOR_SPEED); analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}
void turnLeft() {
  analogWrite(ENA, TURN_SPEED); analogWrite(ENB, TURN_SPEED);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}
void turnRight() {
  analogWrite(ENA, TURN_SPEED); analogWrite(ENB, TURN_SPEED);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}
void stopMotors() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT); pinMode(ENB, OUTPUT);
  stopMotors();

  if (!radio.begin()) {
    Serial.println("NRF24L01 not found! Check wiring and 3.3V.");
    while (true) delay(1000);
  }
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);    // must match transmitter
  radio.setChannel(100);              // must match transmitter
  radio.startListening();             // receiver mode

  Serial.println("Receiver ready. Waiting for signal...");
  lastReceiveTime = millis();
}

void loop() {

  // Failsafe: stop motors if no signal for 300ms
  if (millis() - lastReceiveTime > SIGNAL_TIMEOUT) {
    stopMotors();
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 1000) {
      Serial.println("No signal - motors stopped.");
      lastPrint = millis();
    }
  }

  if (radio.available()) {
    uint8_t cmd = CMD_STOP;
    radio.read(&cmd, sizeof(cmd));
    lastReceiveTime = millis();

    switch (cmd) {
      case CMD_FORWARD:  Serial.println("FORWARD");    moveForward();  break;
      case CMD_BACKWARD: Serial.println("BACKWARD");   moveBackward(); break;
      case CMD_LEFT:     Serial.println("TURN LEFT");  turnLeft();     break;
      case CMD_RIGHT:    Serial.println("TURN RIGHT"); turnRight();    break;
      default:           Serial.println("STOP");       stopMotors();   break;
    }
  }
}
