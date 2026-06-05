# Blynk Dashboard

## Virtual pin map

See [`hardware/blynk_virtual_pins.csv`](../hardware/blynk_virtual_pins.csv).

## Suggested widgets

| Virtual pin | Suggested widget | Notes |
|---|---|---|
| V0 | Switch | Roof auto/manual mode |
| V1 | Switch/Button | Roof open/close target in manual mode |
| V2 | Switch | Fan auto/manual mode |
| V3 | Switch | Fan manual target |
| V4 | Gauge/Value Display | Fan current |
| V5 | Switch | Water pump auto/manual mode |
| V6 | Switch/LED | Water pump state/manual target |
| V7 | Switch | Fertilizer pump |
| V8 | Value Display | Temperature or pump message; see known issues |
| V10 | Label/Value Display | Weather state |
| V12 | Gauge/Value Display | Humidity |
| V13 | Switch/LED | Light/heating state |
| V14 | LED/Value Display | Soil moisture state |
| V15 | Switch | Curtain auto/manual mode |
| V16 | Switch/Button | Curtain target |
| V17 | Gauge/Value Display | Left servo current |
| V18 | Gauge/Value Display | Right servo current |

## Recommended dashboard grouping

1. Environment: temperature, humidity, rain state, soil moisture.
2. Garden controls: roof, fan, water pump, fertilizer pump, light/heating.
3. Curtain controls: mode, target, light sensor feedback.
4. Protection telemetry: ACS712 current values and warning states.
