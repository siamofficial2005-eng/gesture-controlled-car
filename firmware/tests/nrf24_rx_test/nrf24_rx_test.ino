// Radio link test - RECEIVER side. CE=9, CSN=10
#include <SPI.h>
#include <RF24.h>
RF24 radio(9, 10);
const byte address[6] = "SIAM1";
void setup() {
  Serial.begin(9600);
  if (!radio.begin()) { Serial.println("NRF24L01 not found!"); while (true); }
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MIN);
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(100);
  radio.startListening();
}
void loop() {
  if (radio.available()) {
    uint8_t msg = 0;
    radio.read(&msg, sizeof(msg));
    Serial.print("Received: "); Serial.println(msg);
  }
}
