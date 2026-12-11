# ESP32 PS4 Controller Configuration

Bluetooth pairing setup and example sketches for connecting a Sony PlayStation 4 (DualShock 4) controller to an ESP32 board. Used to control the **Ball Collector** robot that won **2nd place** at the **IEEE.MNU** university competition.

## Overview

To pair a PS4 controller reliably with an ESP32 over Bluetooth, the **Master MAC Address** stored inside the controller must match the Bluetooth MAC address used by `PS4.begin("...")` on the ESP32.

## Requirements

### Hardware
- ESP32 development board
- Sony PS4 (DualShock 4) controller
- USB data cable (for connecting the controller to PC)

### Software & Libraries
- [Arduino IDE](https://www.arduino.cc/en/software)
- **SixaxisPairTool** (Windows utility to update the controller's Master MAC Address)
- **arduino-esp32** board package (v2.x recommended for compatibility)
- **PS4_Controller_Host** (`PS4Controller.h`) library

## Files in This Repository

- `Get_MAC_Address.ino`: Reads and prints the ESP32 board's Bluetooth MAC address to the Serial Monitor (`115200` baud).
- `ps4-config-esp.ino`: Minimal pairing test sketch that turns the controller's LED bar **green** upon a successful connection.
- `PS4_Control_Example.ino`: Full example reading face buttons, shoulder buttons, joysticks (`LStick`, `RStick`), and triggers (`L2`, `R2`).

## Setup & Usage

1. **Get the MAC Address:**
   Upload `Get_MAC_Address.ino` to your ESP32, open the Serial Monitor at `115200` baud, and copy the printed Bluetooth MAC address (e.g., `ec:e3:34:19:b2:3c`).
2. **Configure the PS4 Controller:**
   Connect the PS4 controller to your PC using a USB data cable, open **SixaxisPairTool**, paste the MAC address into **Change Master**, and click **Update**. Disconnect the cable afterward.
3. **Test Pairing:**
   Open `ps4-config-esp.ino` (or `PS4_Control_Example.ino`), make sure `PS4.begin("...")` has the exact same MAC address, and upload it to your ESP32.
4. **Connect:**
   Open the Serial Monitor (`115200` baud), press the **PS** button on the controller, and wait a couple of seconds. When paired, the light bar turns green and inputs appear in the Serial Monitor.
