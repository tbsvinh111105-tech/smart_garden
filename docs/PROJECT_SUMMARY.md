# Project Summary

## One-line pitch

An ESP32-based IoT automation prototype for smart garden and smart curtain control, integrating sensors, relay outputs, servo control, current protection, and a Blynk mobile dashboard.

## Problem

Manual garden watering, roof/awning control, fan/heating control, and curtain control can be inconvenient and inconsistent. This project automates those tasks using real-time sensor data while still allowing manual override from a mobile dashboard.

## Solution

The firmware reads rain, soil moisture, temperature, humidity, light, ultrasonic distance, and current sensors. It then controls roof servos, relays, and a curtain motor according to user-selected automatic or manual modes.

## Technical contribution

- Modular embedded C++ structure instead of a single long sketch.
- Non-blocking timing with `millis()` and Blynk timers for periodic tasks.
- Servo smoothing through incremental angle stepping.
- Basic safety logic for over-current detection.
- Remote telemetry and control using Blynk virtual pins.
- Documentation and GitHub hygiene suitable for recruiter review.

## Suggested demo flow

1. Show Blynk dashboard values updating.
2. Toggle auto/manual mode for roof, fan, pump, and curtain.
3. Simulate rain or dry soil and show automatic actuator response.
4. Show Serial Monitor debug output.
5. Explain current protection and fail-safe behavior.
