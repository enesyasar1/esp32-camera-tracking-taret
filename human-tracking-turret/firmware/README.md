# ESP32 firmware

Put the ESP32 code here (for example `turret_esp32/turret_esp32.ino`).

- Board: ESP32-S, 30 pin
- Servo (y axis): GPIO 18, `ESP32Servo` library, limits 20° (up) to 120° (down)
- Stepper (x axis): DRV8825, STEP and DIR pins will be added after testing
- Input: `dx,dy` lines over serial

All grounds (ESP32, DRV8825, servo supply) must be connected together.
