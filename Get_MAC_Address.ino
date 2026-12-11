#include "esp_bt_device.h"
#include "esp_bt_main.h"

void setup() {
  Serial.begin(115200);
  btStart();
  esp_bluedroid_init();
  esp_bluedroid_enable();

  const uint8_t* addr = esp_bt_dev_get_address();
  Serial.print("ESP32 Bluetooth MAC Address: ");
  for (int i = 0; i < 6; i++) {
    Serial.printf("%02x", addr[i]);
    if (i < 5) Serial.print(":");
  }
  Serial.println();
}

void loop() {}
