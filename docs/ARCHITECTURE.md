# Architecture

## Main loop

`VuonThongMinh.ino` initializes hardware, Blynk, PCA9685, DHT, ACS712, moving-average buffers, and timer intervals. The runtime loop performs:

1. `Blynk.run()` and timer execution.
2. Current measurement/protection.
3. Control updates for roof, fan, light, pumps, and curtain.
4. Serial debug output.
5. A short delay to avoid CPU saturation.

## Module responsibilities

| Module | Responsibility |
|---|---|
| `Config.h` | Hardware pins, thresholds, intervals, and credential fallbacks. |
| `Globals.h/.cpp` | Shared objects and runtime state variables. |
| `Sensors.h/.cpp` | Periodic sensor reads and cached sensor values. |
| `DeviceControl.h/.cpp` | Actuator decision logic and motor/relay outputs. |
| `CurrentProtection.h/.cpp` | ACS712 current sampling, moving average, and fault handling. |
| `BlynkHandlers.h/.cpp` | Blynk telemetry writes and dashboard callbacks. |
| `Utils.h/.cpp` | Utility functions for PCA9685 servo ticks and averaging. |
| `Debug.h/.cpp` | Serial Monitor status output. |

## Data flow

```text
Sensors -> Global state -> Control logic -> Actuators
                         -> Blynk telemetry
Blynk commands -> Global mode/target state -> Control logic -> Actuators
ACS712 sensors -> Moving average -> Protection flags -> Control logic
```

## Control modes

Several devices support manual/automatic operation:

- Roof/awning: manual open/close or automatic weather-based response.
- Fan: manual on/off or automatic based on temperature/humidity.
- Water pump: manual on/off or automatic based on weather and soil moisture.
- Light/heating relay: manual on/off or automatic based on temperature.
- Curtain: manual open/close or automatic based on light level.

## Safety behavior

- Servo control stops when a roof current warning is active.
- Fan is disabled when over-current is detected.
- Curtain motor stops when distance thresholds are reached or timeout occurs.
- Manual intervention can clear some warning states.
