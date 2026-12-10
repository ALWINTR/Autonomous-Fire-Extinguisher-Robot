# Autonomous Fire-Extinguishing Mobile Robot

[![Platform: Arduino Uno](https://img.shields.io/badge/Platform-Arduino_Uno-00979D?style=flat-square&logo=arduino&logoColor=white)](https://github.com/ALWINTR/Autonomous-Fire-Extinguisher-Robot)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](LICENSE)

Event-driven autonomous fire-fighting rover built on **Arduino Uno** and an **L298N H-bridge chassis**. Remains stationary until an **IR flame sensor** (`D2`) detects ignition, then advances toward the fire, energizes a relay-switched **DC water pump** (`D12`), and executes a non-blocking **0°–180° servo nozzle sweep** (`D11`) with a 2-second extinguish hold timer.

## Hardware Pinout

| Subsystem | Arduino Pins | Notes |
| :--- | :--- | :--- |
| L298N Motor Driver | `ENA=5`, `ENB=6`, `IN1..IN4=7..10` | Active forward pursuit speed (`200 PWM`) |
| Flame Sensor (`D0`) | `D2` | Active-LOW digital flame trigger |
| Pump Relay & Nozzle Servo | `D12` (Relay), `D11` (Servo) | Active-LOW relay + non-blocking 15 ms step sweep |

Includes full HTML project report (`report.html`) and wiring schematic guide (`schematic_doc.html`).
