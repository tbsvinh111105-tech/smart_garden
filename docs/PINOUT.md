# Pinout

The main pin map is maintained in [`hardware/pinout.csv`](../hardware/pinout.csv).

## Notes

- GPIO 34, 35, 36, and 39 are input-only pins on ESP32, which is suitable for analog sensor inputs.
- Motors, pumps, and relays should be powered from appropriate external supplies.
- Always connect common ground between ESP32 and external modules.
- Validate relay active HIGH/LOW behavior before connecting real loads.
