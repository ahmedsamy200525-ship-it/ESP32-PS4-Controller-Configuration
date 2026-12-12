# ESP32 PS4 Controller Configuration

Bluetooth pairing setup and example sketches for connecting a Sony PlayStation 4 (DualShock 4) controller to an ESP32 board. Used to control the **Ball Collector** robot that won **2nd place** at the **IEEE.MNU** university competition.

## Overview

To pair a PS4 controller reliably with an ESP32 over Bluetooth, the **Master MAC Address** stored inside the controller must match the Bluetooth MAC address passed to `PS4.begin("...")` in your ESP32 code.

## Requirements

### Hardware
- ESP32 development board
- Sony PS4 (DualShock 4) controller
- USB data cable (to connect the controller to your PC)
- `470µF` electrolytic capacitor (for power rail stabilization)

### Software & Libraries
- **Arduino IDE:** [Download Arduino IDE](https://www.arduino.cc/en/software)
- **ESP32 Board Package (`arduino-esp32` v2.0.17):** [GitHub Repository](https://github.com/espressif/arduino-esp32)
  - Boards Manager URL: `https://espressif.github.io/arduino-esp32/package_esp32_index.json` *(tested with **v2.0.17**)*
- **PS4 Controller Library (`PS4_Controller_Host`):** [GitHub Repository](https://github.com/pablomarquez76/PS4_Controller_Host) *(based on [PS4-esp32](https://github.com/aed3/PS4-esp32))*
- **SixaxisPairTool (Windows):** [Download SixaxisPairTool](https://sixaxispairtool.en.lo4d.com/windows)

## Files in This Repository

- `Get_MAC_Address.ino`: Reads and prints the ESP32 board's Bluetooth MAC address to the Serial Monitor (`115200` baud).
- `ps4-config-esp.ino`: Non-blocking pairing test sketch that turns the controller's LED bar **green** upon connection and logs disconnections for failsafe handling.
- `PS4_Control_Example.ino`: Full example reading buttons, joysticks (`LStick`, `RStick`), and triggers (`L2`, `R2`).

## Setup & Configuration Steps

### 1. Install ESP32 (`v2.0.17`) & PS4 Library in Arduino IDE
1. Open **File -> Preferences** and paste the Boards Manager URL above into **Additional Boards Manager URLs**.
2. Go to **Tools -> Board -> Boards Manager**, search for `esp32` by Espressif Systems, select version **2.0.17**, and click **Install**.
3. Download [PS4_Controller_Host](https://github.com/pablomarquez76/PS4_Controller_Host) as a `.zip` file (**Code -> Download ZIP**), then install it via **Sketch -> Include Library -> Add .ZIP Library**.

### 2. Get Your ESP32 Bluetooth MAC Address
1. Open `Get_MAC_Address.ino` and upload it to your ESP32.
2. Open the Serial Monitor at `115200` baud (press the `EN` button on the board if needed).
3. Copy the printed MAC address (e.g., `ec:e3:34:19:b2:3c`).

### 3. Write the MAC Address to the PS4 Controller
1. Install and open **SixaxisPairTool** on your PC.
2. Connect the PS4 controller to your PC using a **USB data cable** (not a charge-only cable).
3. Paste your ESP32 MAC address into the **Change Master** field and click **Update**.
4. Verify **Current Master** updated to the new address, then disconnect the USB cable.

### 4. Upload Code & Pair
1. Open `ps4-config-esp.ino` (or `PS4_Control_Example.ino`).
2. Replace the address inside `PS4.begin("ec:e3:34:19:b2:3c")` with your MAC address.
3. Upload the sketch to the ESP32 and open the Serial Monitor (`115200` baud).
4. Press the **PS** button on the controller. Once paired, the LED bar turns **green** and the Serial Monitor prints `"Success: Controller Paired!"`.

## Troubleshooting

- **ESP32 keeps resetting or disconnecting (Voltage Drop / Brownout):** Bluetooth initialization and motor current spikes can cause sudden voltage drops on the power rail. Connect a **`470µF` electrolytic capacitor** **in parallel** with the ESP32 power supply as close to the board pins as possible:
  - **Positive (`+`) leg (longer leg)** → `VIN` / `5V` (or `3.3V` rail, depending on your power input)
  - **Negative (`-`) leg (striped side)** → `GND`
- **SixaxisPairTool doesn't detect the controller:** Make sure you are using a **USB data cable**, not a charge-only cable.
- **Compilation errors in Arduino IDE:** Ensure you installed `arduino-esp32` version **2.0.17** (versions `3.x` break compatibility with `PS4_Controller_Host`).
- **Third-party (clone) PS4 controllers won't pair:** Many aftermarket controllers reject Master MAC changes; consider using the [Bluepad32](https://github.com/ricardoquesada/bluepad32) library instead.

