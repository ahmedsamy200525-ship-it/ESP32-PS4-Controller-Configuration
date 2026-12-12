#include <PS4Controller.h>

// Replace with your ESP32 Bluetooth MAC address
#define CONTROLLER_MAC "ec:e3:34:19:b2:3c"

unsigned long lastPrintTime = 0;
const unsigned long printInterval = 100; // ms
bool wasConnected = false;

void setup() {
  Serial.begin(115200);
  PS4.begin(CONTROLLER_MAC);
  Serial.println("Ready. Press the PS button to connect...");
}

void loop() {
  if (PS4.isConnected()) {
    wasConnected = true;

    if (millis() - lastPrintTime >= printInterval) {
      lastPrintTime = millis();

      if (PS4.Cross()) Serial.println("Cross Button");
      if (PS4.Circle()) Serial.println("Circle Button");
      if (PS4.Square()) Serial.println("Square Button");
      if (PS4.Triangle()) Serial.println("Triangle Button");
      if (PS4.L1()) Serial.println("L1 Button");
      if (PS4.R1()) Serial.println("R1 Button");

      Serial.printf("LStick X: %d, Y: %d | RStick X: %d, Y: %d | L2: %d, R2: %d\n",
                    PS4.LStickX(), PS4.LStickY(),
                    PS4.RStickX(), PS4.RStickY(),
                    PS4.L2Value(), PS4.R2Value());
    }
  } else if (wasConnected) {
    wasConnected = false;
    Serial.println("Warning: Controller Disconnected! Stopping outputs...");
    // Failsafe: reset motor speeds / actuators here
  }
}
