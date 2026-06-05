# Setup Guide

## 1. Clone repository

```bash
git clone <your-repo-url>
cd VuonThongMinh
```

## 2. Configure secrets

```bash
cp Secrets.example.h Secrets.h
```

Edit `Secrets.h`:

```cpp
#define BLYNK_TEMPLATE_ID "..."
#define BLYNK_TEMPLATE_NAME "..."
#define BLYNK_AUTH_TOKEN "..."
#define WIFI_SSID "..."
#define WIFI_PASS "..."
```

Never commit `Secrets.h`.

## 3. Arduino IDE setup

Install board support and libraries:

- ESP32 board package
- Blynk
- Adafruit PWM Servo Driver Library
- DHT sensor library
- ACS712

Open `VuonThongMinh.ino`, choose your ESP32 board, select the correct COM port, then upload.

## 4. PlatformIO setup

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```

## 5. First-run checklist

- Serial Monitor prints `He thong san sang.`
- Blynk app connects successfully.
- Sensor values update.
- Relays start in OFF state.
- Servo movement direction is correct.
- Curtain motor stops at distance threshold or timeout.
