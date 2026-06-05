# Hardware and Wiring

## Core controller

- ESP32 development board
- External power supply sized for relays, pumps, motors, and servos
- Common ground between ESP32 and external driver circuits

## Sensors

| Sensor | Purpose | Pin |
|---|---:|---:|
| Rain sensor | Rain intensity / weather state | GPIO 34 |
| Soil moisture sensor | Soil wet/dry state | GPIO 33 |
| DHT11 | Temperature and humidity | GPIO 27 |
| Light sensor | Curtain automation | GPIO 36 |
| Ultrasonic TRIG | Curtain position measurement | GPIO 14 |
| Ultrasonic ECHO | Curtain position measurement | GPIO 23 |
| ACS712 left servo | Current protection | GPIO 32 |
| ACS712 right servo | Current monitoring | GPIO 35 |
| ACS712 fan | Fan current protection | GPIO 39 |

## Actuators

| Actuator | Driver | Pin/channel |
|---|---|---:|
| Roof servo left | PCA9685 | Channel 1 |
| Roof servo right | PCA9685 | Channel 2 |
| Fan | Relay | GPIO 16 |
| Water pump | Relay | GPIO 26 |
| Fertilizer pump | Relay | GPIO 5 |
| Light/heating relay | Relay | GPIO 12 |
| Curtain power relay | Relay | GPIO 13 |
| Curtain motor IN1 | L298N | GPIO 19 |
| Curtain motor IN2 | L298N | GPIO 15 |
| Curtain motor ENA | L298N/PWM | GPIO 25 |

## PCA9685

| Signal | ESP32 pin |
|---|---:|
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| Frequency | 50 Hz |

## Power notes

- Do not power motors or pumps directly from the ESP32 3.3 V pin.
- Use flyback protection for relay-driven inductive loads if the relay module does not already include it.
- Keep servo/motor supply stable to avoid ESP32 resets.
- Tie all grounds together when using external power supplies.
