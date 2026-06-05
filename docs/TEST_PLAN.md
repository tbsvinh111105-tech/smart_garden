# Test Plan

## Static checks

- Run `bash scripts/check_repo.sh`.
- Confirm no `Secrets.h` or real credentials are committed.
- Confirm all required source files are present.

## Firmware startup

| Test | Expected result |
|---|---|
| Boot ESP32 | Serial Monitor shows startup messages. |
| Blynk connection | Dashboard sync is triggered after connection. |
| Relay default state | Relays start OFF/LOW. |
| PCA9685 init | Servos move to initial roof angle. |

## Sensor tests

| Sensor | Method | Expected result |
|---|---|---|
| Rain sensor | Wet/dry simulation | `trang_thai_troi` changes. |
| Soil sensor | Dry/wet soil | `dat_am` changes. |
| DHT11 | Room temperature | Temperature/humidity update. |
| Light sensor | Cover/uncover sensor | Cached light value changes. |
| Ultrasonic | Move obstacle | Curtain distance changes. |
| ACS712 | Apply load | Current telemetry changes. |

## Control tests

- Roof manual open/close.
- Roof automatic close during heavy rain.
- Fan automatic ON above threshold and OFF below threshold.
- Water pump automatic ON when weather is clear and soil is dry.
- Fertilizer pump manual ON/OFF.
- Light/heating automatic ON below threshold.
- Curtain opens/closes in manual mode.
- Curtain auto mode responds to light threshold.

## Safety tests

- Simulate or measure over-current to confirm fan/servo protection behavior.
- Confirm curtain motor stops on ultrasonic threshold.
- Confirm curtain motor stops on timeout if distance sensor fails.
