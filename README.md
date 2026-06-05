# ESP32 Smart Garden & Smart Curtain System

A modular IoT firmware project for an **ESP32-based smart garden and smart curtain prototype**. The system monitors environment conditions, controls garden actuators, protects motors from over-current situations, and exposes manual/automatic controls through a Blynk mobile dashboard.

> Recruiter note: this repository is structured to demonstrate embedded C++ organization, IoT integration, sensor/actuator control, modular design, and basic safety handling.

## Highlights

- **ESP32 + Blynk IoT dashboard** for remote monitoring and control.
- **Smart garden automation** using rain, soil moisture, temperature, and humidity data.
- **Servo roof/awning control** through PCA9685 with gradual angle stepping.
- **Fan, water pump, fertilizer pump, and heating/light relay control** with manual and automatic modes.
- **Smart curtain module** using a light sensor, ultrasonic distance sensing, relay, and L298N motor driver.
- **Current protection** using ACS712 sensors and moving-average filtering.
- **Credential-safe GitHub setup** using `Secrets.example.h` and ignored `Secrets.h`.

## System overview

```text
ESP32
├── Sensors
│   ├── Rain sensor
│   ├── Soil moisture sensor
│   ├── DHT11 temperature/humidity sensor
│   ├── Light sensor
│   └── Ultrasonic distance sensor
├── Actuators
│   ├── PCA9685 + two servo motors for roof/awning
│   ├── Fan relay
│   ├── Water pump relay
│   ├── Fertilizer pump relay
│   ├── Heating/light relay
│   └── L298N DC motor curtain driver
├── Protection
│   └── ACS712 current sensors + moving average filter
└── Blynk dashboard
    ├── Sensor telemetry
    ├── Manual controls
    └── Auto/manual mode selection
```

## Repository structure

```text
.
├── VuonThongMinh.ino          # Main Arduino sketch: setup() and loop()
├── Config.h                   # Pins, thresholds, timing, safe credential fallbacks
├── Secrets.example.h          # Copy to Secrets.h and fill credentials locally
├── Globals.h/.cpp             # Global objects and runtime states
├── Sensors.h/.cpp             # Sensor update functions
├── DeviceControl.h/.cpp       # Roof, pump, fan, light, curtain control logic
├── CurrentProtection.h/.cpp   # ACS712 current checks and fault handling
├── BlynkHandlers.h/.cpp       # Blynk telemetry and virtual pin callbacks
├── Utils.h/.cpp               # Servo conversion and moving-average utilities
├── Debug.h/.cpp               # Serial debug output
├── hardware/                  # Pin map, BOM, and Blynk virtual pin map
├── docs/                      # Architecture, setup, troubleshooting, review notes
├── scripts/                   # Repository validation helper
└── platformio.ini             # Optional PlatformIO build configuration
```

## Quick start with Arduino IDE

1. Install **Arduino IDE**.
2. Add ESP32 board support in Arduino IDE.
3. Install required libraries:
   - Blynk
   - Adafruit PWM Servo Driver Library
   - ACS712
   - DHT sensor library
4. Copy `Secrets.example.h` to `Secrets.h`.
5. Fill your WiFi and Blynk credentials in `Secrets.h`.
6. Open `VuonThongMinh.ino`.
7. Select your ESP32 board and upload.
8. Open Serial Monitor at `115200` baud.

## Quick start with PlatformIO

```bash
cp Secrets.example.h Secrets.h
# edit Secrets.h with your real values
pio run
pio run --target upload
pio device monitor --baud 115200
```

## Configuration

Most hardware settings are in `Config.h`:

- GPIO pin assignments
- Rain thresholds
- Temperature/humidity thresholds
- ACS712 current thresholds
- Curtain timeout and sensor timing
- Servo pulse limits

Credentials are not stored in `Config.h`. Use `Secrets.h` locally.

## Documentation

- [Project summary](docs/PROJECT_SUMMARY.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Hardware and wiring](docs/HARDWARE.md)
- [Blynk virtual pins](docs/BLYNK_DASHBOARD.md)
- [Setup guide](docs/SETUP.md)
- [Test plan](docs/TEST_PLAN.md)
- [Troubleshooting](docs/TROUBLESHOOTING.md)
- [Known issues and improvement ideas](docs/KNOWN_ISSUES.md)
- [Interview notes](docs/INTERVIEW_NOTES.md)

## Security note

Do not commit real WiFi passwords or Blynk tokens. This repo intentionally ignores `Secrets.h`.

## Project status

Prototype / academic IoT project. The code is organized for readability and demonstration, and the documentation lists practical improvements for production use.

## License

MIT License. See [LICENSE](LICENSE).
