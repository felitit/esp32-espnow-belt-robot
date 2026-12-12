# ESP32 ESP-NOW Belt-Drive Robot

> A single-motor robot with a belt and crank drive, controlled over ESP-NOW by a handheld ESP32 remote or by two PIR sensors.

![Robot assembly](docs/assets/robot.png)

## Overview

The project has two ESP32 boards. The remote reads five push buttons and sends one-character commands over ESP-NOW. The robot receives them and drives a DC motor through a BTS7960 H-bridge. The motor moves the mechanism through GT2 belts, pulleys and crank arms mounted between two side stands.

In automatic mode the robot picks a direction from two HC-SR501 PIR sensors, one at the front and one at the back.

## Features

- Point-to-point ESP-NOW link, no router or access point needed
- Forward, reverse and stop from the remote
- Automatic mode that moves away from whichever side detects motion
- SolidWorks design exported as STEP, with STL files for the custom parts

## Hardware

| Component | Model | Quantity | Notes |
| :--- | :--- | :---: | :--- |
| Microcontroller | ESP32 DevKit, 30 pin (CH340) | 2 | One in the robot, one in the remote |
| Motor driver | BTS7960 H-bridge module | 1 | 43 A module |
| Motor | DC motor | 1 | Drives the belts |
| Motion sensor | HC-SR501 PIR | 2 | Front and back |
| Battery | LiFePO4 cells | - | |
| Transmission | GT2 belts (250 mm, 400 mm), 40-tooth pulleys | - | |
| Bearings | KFAL10 flange bearings | - | |
| Push buttons | 12x12 mm tactile | 5 | Remote |

## Wiring

Robot:

| ESP32 pin | Connected to |
| :---: | :--- |
| 25 | BTS7960 RPWM (forward) |
| 26 | BTS7960 LPWM (reverse) |
| 27 | BTS7960 R_EN |
| 14 | BTS7960 L_EN |
| 2 | Front PIR output |
| 4 | Rear PIR output |

Remote (each button connects the pin to GND, internal pull-ups are used):

| ESP32 pin | Command |
| :---: | :--- |
| 12 | `I` forward |
| 14 | `G` reverse |
| 13 | `D` stop |
| 27 | `A` automatic mode |
| 26 | `M` manual mode |

![Remote enclosure](docs/assets/remote.png)

## Getting Started

### Prerequisites

- Arduino IDE or `arduino-cli`
- Arduino-ESP32 core 3.x. The send callback in the remote sketch uses the signature from before core 3.3, so use 3.0 to 3.2 or update that function.
- Two ESP32 boards

### Setup

1. Clone the repository:

   ```bash
   git clone https://github.com/felitit/esp32-espnow-belt-robot.git
   cd esp32-espnow-belt-robot
   ```

2. Find the station MAC address of the robot board, for example with `Serial.println(WiFi.macAddress());`.
3. Create the secrets file for the remote and put that address in it:

   ```bash
   cp firmware/controller/secrets.example.h firmware/controller/secrets.h
   ```

4. Flash `firmware/robot/robot.ino` to the robot board and `firmware/controller/controller.ino` to the remote board.

## Usage

Power both boards. Press `M` for manual mode and use forward, reverse and stop. Press `A` for automatic mode:

| Front PIR | Rear PIR | Motor |
| :---: | :---: | :--- |
| motion | - | reverse |
| - | motion | forward |
| motion | motion | stop |
| - | - | forward |

The serial monitor (115200 baud) on the robot also accepts `A` and `M` to switch modes. Motor speed is set by the `HIZ` constant (0-255) in the robot sketch.

## Repository Layout

```text
firmware/robot/        Robot sketch
firmware/controller/   Remote sketch
cad/step/              Robot and remote assemblies
cad/stl/               Custom parts
docs/assets/           Images
```

## Known Limitations

- `I`, `G` and `D` received over ESP-NOW are applied in any mode. In automatic mode the sensor logic overrides them on the next loop iteration.
- `I`, `G` and `D` typed into the serial monitor are normally consumed by the mode check and ignored.
- The ESP-NOW link is not encrypted.
- There is no timeout. The motor keeps running until another command arrives.

## License

The firmware and the original CAD parts are released under the MIT License, see [LICENSE](LICENSE). The assemblies also contain third-party component models (electronics boards, sensor, bearings and other off-the-shelf parts) that remain the property of their authors and are not covered by this license.
