#include <SPI.h>
#include <LoRa.h>

// LoRa Pins for ESP8266 (NodeMCU)
#define SS 15    // D8
#define RST 16   // D0
#define DIO0 2   // D4

void setup() {
  Serial.begin(115200);

  LoRa.setPins(SS, RST, DIO0);
  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa init failed. Check wiring.");
    while (1);
  }
  Serial.println("LoRa Receiver Ready");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String received = "";
    while (LoRa.available()) {
      received += (char)LoRa.read();
    }
    Serial.println("Received: " + received);
  }
}
