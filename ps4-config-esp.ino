#include <PS4Controller.h>

bool wasConnected = false;

void setup() {
  Serial.begin(115200);
  // Replace with your ESP32 Bluetooth MAC address
  PS4.begin("ec:e3:34:19:b2:3c");
  Serial.println("Ready. Press the PS button to connect...");
}

void loop() {
  bool connected = PS4.isConnected();

  if (connected && !wasConnected) {
    wasConnected = true;
    Serial.println("Success: Controller Paired!");
    PS4.setLed(0, 255, 0); // Green LED on connect
    PS4.send();
  } else if (!connected && wasConnected) {
    wasConnected = false;
    Serial.println("Warning: Controller Disconnected!");
    // Failsafe: add motor stop logic here if used in a robot
  }
}
