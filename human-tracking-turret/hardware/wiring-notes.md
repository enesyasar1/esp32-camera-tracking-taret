# Wiring notes

Only add a row after the connection has been checked on the real circuit.

| From | To | Verified |
|---|---|---|
| ESP32 GPIO 18 | MG996R signal | Yes |
| ESP32 GND, servo supply GND | Common ground | Yes |
| NEMA 17 coils | DRV8825 (4 wires) | In progress |
| ESP32 STEP / DIR pins | DRV8825 | In progress |

## Reminders

- Set the DRV8825 current limit (Vref) for the 0.8 A motor before running it.
- Connect a capacitor across the motor supply of the DRV8825.
- Do not connect or disconnect the motor while the driver is powered.
