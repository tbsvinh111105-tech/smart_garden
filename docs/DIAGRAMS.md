# Diagrams

## Firmware data flow

```mermaid
flowchart TD
    A[Sensors] --> B[Global state]
    C[Blynk dashboard] --> B
    B --> D[Control logic]
    E[ACS712 current sensors] --> F[Protection logic]
    F --> D
    D --> G[Relays]
    D --> H[PCA9685 servos]
    D --> I[L298N curtain motor]
    B --> J[Blynk telemetry]
```

## Main runtime loop

```mermaid
sequenceDiagram
    participant ESP32
    participant Blynk
    participant Sensors
    participant Protection
    participant Actuators

    loop forever
        ESP32->>Blynk: Blynk.run()
        ESP32->>Sensors: timer.run() sensor updates
        ESP32->>Protection: check ACS712 currents
        ESP32->>Actuators: update roof/fan/pump/light/curtain
        ESP32->>ESP32: print debug status periodically
    end
```
