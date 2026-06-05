# Interview Notes

## How to explain this project in 30 seconds

“I built an ESP32 IoT smart garden and smart curtain prototype. It reads rain, soil moisture, DHT11, light, ultrasonic, and ACS712 current sensors, then controls roof servos, relays, pumps, fan, light/heating, and a curtain motor. I organized the firmware into modules, added Blynk remote control, and included basic current protection and safety timeouts.”

## Technical topics to discuss

- Why the code is split into modules instead of a single `.ino` file.
- How Blynk virtual pins map to device modes and sensor telemetry.
- Why relays and motors require separate power considerations.
- How `millis()`-based timing avoids blocking periodic sensor reads.
- How moving average filtering reduces noisy ACS712 readings.
- Why secrets must be excluded from GitHub.
- What you would improve for production reliability.

## Strong points

- Embedded C++ organization.
- IoT dashboard integration.
- Sensor fusion for automation decisions.
- Manual and automatic mode handling.
- Safety awareness through over-current protection and motor timeout.
- GitHub-ready documentation.

## Honest limitations to mention

- It is a prototype, not a certified product.
- Some thresholds require real-world calibration.
- Hardware testing and protection circuits should be improved before deployment.
- Virtual pin mapping should be cleaned up further for production.
