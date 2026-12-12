#include "esp_bt_device.h"
#include "esp_bt_main.h"

void setup() {
  Serial.begin(115200);
  if (!btStart() || esp_bluedroid_init() != ESP_OK || esp_bluedroid_enable() != ESP_OK) {
    Serial.println("Error: Failed to initialize Bluetooth!");
    return;
  }

  const uint8_t* addr = esp_bt_dev_get_address();
  if (addr == nullptr) {
    Serial.println("Error: Could not read Bluetooth MAC address!");
    return;
  }

  Serial.print("ESP32 Bluetooth MAC Address: ");
  for (int i = 0; i < 6; i++) {
    Serial.printf("%02x", addr[i]);
    if (i < 5) Serial.print(":");
  }
  Serial.println();
}

void loop() {}
