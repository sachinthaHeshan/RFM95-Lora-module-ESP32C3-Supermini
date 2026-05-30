#include <Arduino.h>
#include <SPI.h>
#include <LoRa.h>

// ESP32-C3 SuperMini <-> RFM95 wiring
// RFM95 VCC  -> 3.3V
// RFM95 GND  -> GND
// RFM95 SCK  -> GPIO 2
// RFM95 MOSI -> GPIO 3
// RFM95 MISO -> GPIO 4
// RFM95 NSS  -> GPIO 5
// RFM95 RST  -> GPIO 6
// RFM95 DIO0 -> GPIO 7
//
// Built-in LED on ESP32-C3 SuperMini is GPIO 8 (active LOW)

#define LORA_SCK   2
#define LORA_MOSI  3
#define LORA_MISO  4
#define LORA_SS    5
#define LORA_RST   6
#define LORA_DIO0  7

#define LORA_FREQ  915E6

#define LED_PIN    8
#define LED_ON     LOW
#define LED_OFF    HIGH

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 2000);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LED_OFF);

  Serial.println("LoRa Receiver starting...");

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("LoRa init failed. Check wiring.");
    while (true) {
      delay(1000);
    }
  }

  LoRa.setSyncWord(0xA5);
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);

  Serial.println("LoRa Receiver ready.");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize == 0) return;

  while (LoRa.available()) {
    uint8_t value = LoRa.read();

    Serial.print("Received: ");
    Serial.print(value);
    Serial.print("  RSSI: ");
    Serial.println(LoRa.packetRssi());

    if (value == 1) {
      digitalWrite(LED_PIN, LED_ON);
    } else if (value == 0) {
      digitalWrite(LED_PIN, LED_OFF);
    }
  }
}
