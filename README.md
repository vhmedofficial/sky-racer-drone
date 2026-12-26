# Sky-Racer ESP32 Micro-Quadcopter Firmware

Custom firmware and hardware documentation for my **Sky-Racer Micro-Quadcopter** built with a **Seeed Studio XIAO ESP32-S3** (flight controller), an **ESP32-C3 Super Mini** (handheld transmitter), a custom **KiCad PCB** with a 5V boost converter, and a trimmed 3D-printed chassis (reduced from 109g to 98g).

- **Live Interactive 3D Chassis Viewer:** [vhmedofficial.github.io](https://vhmedofficial.github.io/) *(open the **3D Drone Chassis** tab in the Lab Playground)*

## Build Gallery

| CAD Design to 3D Print | Assembled Quadcopter & ESP-NOW Controller |
| :---: | :---: |
| <img src="./images/cad-to-print.jpg" width="400" alt="3D-printed chassis in front of CAD and slicer" /> | <img src="./images/drone-controller.jpg" width="400" alt="Assembled ESP32-S3 drone and ESP32-C3 controller" /> |
| **Betaflight PID Tuning & Prop Guards** | **UTM Sky-Racer Top Tokens Award** |
| <img src="./images/betaflight-tuning.jpg" width="400" alt="Betaflight Configurator and drone with prop guards" /> | <img src="./images/top-tokens-award.jpg" width="400" alt="UTM Certificate of Appreciation, medal, and completed build" /> |

## Repository Structure

```text
sky-racer-drone/
├── Controller/
│   ├── Controller.ino      # Main ESP32-C3 transmitter entry point
│   ├── Common.h            # Shared constants, pin mappings, and types
│   ├── Protocol.h          # ESP-NOW telemetry and control packet definitions
│   ├── Transmitter.cpp/.h  # Joystick/input sampling and control mapping
│   └── WifiEspNow.cpp/.h   # Low-latency ESP-NOW wireless communication layer
├── images/
│   ├── cad-to-print.jpg
│   ├── drone-controller.jpg
│   ├── betaflight-tuning.jpg
│   └── top-tokens-award.jpg
├── LICENSE
└── README.md
```

## Hardware Stack
- **Drone MCU:** Seeed Studio XIAO ESP32-S3
- **Controller MCU:** ESP32-C3 Super Mini
- **Wireless Link:** ESP-NOW (peer-to-peer 2.4 GHz low-latency protocol)
- **Power & PCB:** Custom KiCad PCB with 5V boost converter supplying MCU and IMU sensor
- **Airframe:** 3D-printed micro-quadcopter chassis manually trimmed from 109g to 98g
- **Flight Tuning:** PID flight loop tuning in Betaflight

## Getting Started (Arduino IDE)
1. Install the **ESP32** board package by Espressif Systems in Arduino IDE.
2. Open `Controller/Controller.ino` (keep all `.h` and `.cpp` files in the same `Controller/` directory).
3. Select **ESP32C3 Dev Module**, choose the connected COM port, and click **Upload**.
