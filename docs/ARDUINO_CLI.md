# Arduino CLI Notes

This project can be built with Arduino CLI after installing ESP32 board support and required libraries.

Example commands:

```bash
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli lib install "Blynk"
arduino-cli lib install "Adafruit PWM Servo Driver Library"
arduino-cli lib install "DHT sensor library"
# Install an ACS712 library compatible with the code if it is not available through Library Manager.
arduino-cli compile --fqbn esp32:esp32:esp32 VuonThongMinh.ino
arduino-cli upload -p <PORT> --fqbn esp32:esp32:esp32 VuonThongMinh.ino
```

Library names may vary depending on your Arduino Library Manager source. If compilation fails, check the exact ACS712 library API and adjust `Globals.cpp` if needed.
