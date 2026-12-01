# Hardware components

| Component | Model | Purpose |
|---|---|---|
| Microcontroller | ESP32-S, 30 pin, Micro USB | Receives `dx,dy` and drives the motors |
| Camera | Logitech C260 | Image capture, connected to the PC |
| Stepper motor | NEMA 17, 34 mm body, 0.8 A rated | Rotation (x axis), driven through a gear |
| Stepper driver | DRV8825 | Controls the stepper motor |
| Servo motor | MG996R, 180° | Tilt (y axis) |
| Regulator | LM2596, 5 V 3 A | Steps the supply voltage down to 5 V for the servo |

The electronics are placed inside a box on top of the turret. Inner size: 118 x 90 mm, inner height 33 mm.
