# Troubleshooting

## Blynk does not connect

- Confirm `Secrets.h` exists.
- Confirm WiFi SSID/password are correct.
- Confirm Blynk token, template ID, and template name match your Blynk project.
- Check Serial Monitor at `115200` baud.

## Code compiles but dashboard values do not update

- Check virtual pin mapping in Blynk.
- Confirm the ESP32 has internet access.
- Confirm Blynk library version is installed correctly.

## Servo does not move

- Check PCA9685 power and I2C wiring.
- Check SDA/SCL pins in `Config.h`.
- Confirm servo power supply can provide enough current.
- Confirm common ground between servo supply and ESP32.

## ESP32 resets when motors start

- Use a separate motor/servo power supply.
- Add decoupling capacitors near motor/servo supply rails.
- Confirm grounds are connected.
- Avoid powering motors from the ESP32 board.

## Curtain motor never stops

- Check ultrasonic TRIG/ECHO wiring.
- Validate distance thresholds in `DeviceControl.cpp`.
- Confirm `THOI_GIAN_CHAY_TOI_DA` timeout is suitable.

## Relay logic is inverted

Some relay modules are active LOW. If your module is active LOW, invert the `digitalWrite()` logic or adapt relay wiring.
