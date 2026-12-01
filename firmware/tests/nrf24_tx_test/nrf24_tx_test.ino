// Radio link test - TRANSMITTER side. CE=9, CSN=10
#include <SPI.h>
#include <RF24.h>
RF24 radio(9, 10);
const byte address[6] = "SIAM1";
void setup() {
  Serial.begin(9600);
  if (!radio.begin()) { Serial.println("NRF24L01 not found!"); while (true); }
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(100);
  radio.stopListening();
}
void loop() {
  uint8_t msg = 42;
  Serial.println(radio.write(&msg, sizeof(msg)) ? "Send OK" : "Send FAIL");
  delay(500);
}
