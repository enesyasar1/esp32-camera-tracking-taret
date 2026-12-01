# Project notes

## Target selection

- Only the "person" class is used.
- The largest box is chosen as the closest person.
- The target point is `HEAD_RATIO = 0.10` from the top of the box (head area). This value may change after testing with the real camera.

## Communication

- Format: `dx,dy` per line over serial.
- Sent every 3rd frame, about 3–5 messages per second. The mock test showed this is enough.

## Tests

| Test | Result |
|---|---|
| Person detection (laptop camera) | Works well |
| Target selection and dx/dy | Correct |
| Mock sending to ESP32 | Enough speed |
| Servo (y axis) with serial angle commands | Works, limits set |
| Stepper (x axis) | In progress |
| Full system with webcam | Not done yet |

## Known limitations

- Detection speed depends on the PC.
- The servo currently takes power from the ESP32 board during tests.
