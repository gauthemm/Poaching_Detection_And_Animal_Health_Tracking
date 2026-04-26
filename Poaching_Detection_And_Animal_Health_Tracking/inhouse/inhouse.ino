#include <Wire.h>
#include <SPI.h>
#include <LoRa.h>
#include "MAX30105.h"
#include <OneWire.h>
#include <DallasTemperature.h>

// DS18B20 Setup
#define ONE_WIRE_BUS 0  // GPIO0 (D3)
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);

// MAX30102 Setup
MAX30105 particleSensor;
#define FINGER_THRESHOLD 10000

// LoRa Pins for ESP8266 (NodeMCU)
#define SS 15    // D8
#define RST 16   // D0
#define DIO0 2   // D4

void setup() {
  Serial.begin(115200);
  
  // Start DS18B20
  tempSensor.begin();

  // Start MAX30102
  Wire.begin(4, 5);  // SDA = D2 (GPIO4), SCL = D1 (GPIO5)
  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD)) {
    Serial.println("MAX30102 Not Found. Check wiring!");
    while (1);
  }
  particleSensor.setup();
  particleSensor.setPulseAmplitudeRed(0x0A);
  particleSensor.setPulseAmplitudeIR(0x0A);

  // Start LoRa
  LoRa.setPins(SS, RST, DIO0);
  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa init failed. Check wiring.");
    while (1);
  }
  Serial.println("LoRa Sender Ready");
}

void loop() {
  long irValue = particleSensor.getIR();
  long redValue = particleSensor.getRed();
  tempSensor.requestTemperatures();
  float temperature = tempSensor.getTempCByIndex(0);

  // Only send if finger is detected
  if (irValue > FINGER_THRESHOLD) {
    String dataPacket = "IR:" + String(irValue) + ",RED:" + String(redValue) + ",Temp:" + String(temperature);
    Serial.println("Sending: " + dataPacket);

    LoRa.beginPacket();
    LoRa.print(dataPacket);
    LoRa.endPacket();
  } else {
    Serial.println("No Finger Detected");
  }

  delay(2000);  // Send every 2 seconds
}
