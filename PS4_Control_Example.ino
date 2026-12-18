#include <PS4Controller.h>

// Replace with your ESP32 Bluetooth MAC address
#define CONTROLLER_MAC "ec:e3:34:19:b2:3c"

const unsigned long printInterval = 100;       // ms between Serial telemetry logs
const unsigned long failsafeTimeout = 500;     // ms before enforcing safe stop on disconnect
unsigned long lastPrintTime = 0;
unsigned long lastConnectedTime = 0;
bool wasConnected = false;

void stopOutputs() {
  // Failsafe: reset motor speeds / actuators to safe idle state here
}

void setup() {
  Serial.begin(115200);
  PS4.begin(CONTROLLER_MAC);
  lastConnectedTime = millis();
  stopOutputs();
  Serial.println("Ready. Press the PS button to connect...");
}

void loop() {
  const unsigned long now = millis();

  if (PS4.isConnected()) {
    lastConnectedTime = now;
    if (!wasConnected) {
      wasConnected = true;
      Serial.println("Controller connected.");
    }

    if (now - lastPrintTime >= printInterval) {
      lastPrintTime = now;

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
  } else {
    if (wasConnected) {
      wasConnected = false;
      Serial.println("Warning: Controller Disconnected! Stopping outputs...");
      stopOutputs();
    } else if (now - lastConnectedTime >= failsafeTimeout) {
      stopOutputs();
    }
  }
}
