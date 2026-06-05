# Security Policy

## Secrets

Never commit real values for:

- WiFi SSID/password
- Blynk auth token
- Private dashboard URLs
- Personal network information

Use `Secrets.h` locally. The repository includes only `Secrets.example.h`.

## Reporting issues

For this prototype project, open a GitHub issue describing the problem and the affected module.

## Hardware safety

This project controls motors, pumps, relays, and servos. Test with current-limited power supplies and verify wiring before connecting real loads.
