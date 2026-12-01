# Human Tracking Turret

A two-axis turret that detects a person with a webcam and rotates toward them. Image processing runs on a PC (YOLOv8-nano), and an ESP32 drives the motors.

Built as a university course project by a team of four.

<!-- Add a demo gif or video link here -->

## How it works

1. A webcam connected to the PC captures video.
2. YOLOv8-nano (Ultralytics) detects people in each frame (`classes=[0]`).
3. If there are several people, the largest bounding box (closest person) is selected.
4. The target point is placed in the upper part of the box (head region, `HEAD_RATIO = 0.10`).
5. The offset between the target point and the image center is calculated as `dx, dy`.
6. The PC sends `dx,dy` to the ESP32 over serial, roughly 3–5 times per second.
7. The ESP32 rotates the base (x axis) with a stepper motor and tilts the camera mount (y axis) with a servo.

```
Webcam -> PC (Python, YOLOv8-nano) -> USB serial -> ESP32 -> DRV8825 -> NEMA 17 (x axis)
                                                         \-> MG996R servo (y axis)
```

## Hardware

| Part | Purpose |
|---|---|
| ESP32-S (30 pin) | Motor controller |
| Logitech C260 webcam | Image capture (connected to PC) |
| NEMA 17 stepper (34 mm body, 0.8 A) | Horizontal rotation (x axis) |
| DRV8825 | Stepper driver |
| MG996R servo (180°) | Vertical movement (y axis) |
| LM2596 5 V 3 A regulator | 5 V supply for the servo |

The mechanical parts (base, rotating base, rotating table, lid, small gear, hinge, motor holder) were designed by the team and 3D printed. STL files are in [`cad/stl/`](cad/stl/).

More details: [`hardware/components.md`](hardware/components.md), [`hardware/wiring-notes.md`](hardware/wiring-notes.md).

## Repository structure

```
pc/          Python code (detection, target selection, serial communication)
firmware/    ESP32 code
hardware/    Component list and wiring notes
cad/stl/     3D printed parts
images/      Photos and screenshots
docs/        Project notes, tests, communication protocol
```

## Setup

### PC

```bash
cd pc
pip install -r requirements.txt
python main.py
```

The YOLOv8-nano weights are downloaded automatically by Ultralytics on the first run.

### ESP32

1. Open the code in `firmware/` with Arduino IDE.
2. Install the `ESP32Servo` library.
3. Select the ESP32 board and the correct port, then upload.

## Communication protocol

Plain text over serial, one message per line:

```
dx,dy
```

`dx` and `dy` are the pixel offsets of the target from the image center. Messages are sent every 3rd frame. See [`docs/project-notes.md`](docs/project-notes.md).

## Status

- Human detection, target selection and `dx,dy` calculation: working (tested with the laptop camera).
- Sending `dx,dy` to the ESP32 (mock test): working.
- Y axis (servo): working. Limits are `ANGLE_UP = 20°` and `ANGLE_DOWN = 120°`.
- X axis (NEMA 17 + DRV8825): wiring and testing in progress.
- Full-system test with the webcam: not done yet.

## Team

| Name | Part |
|---|---|
| TODO | Introduction, related work, development |
| TODO | Hardware components |
| TODO | Hardware-software synchronization |
| TODO | Software |

## Safety

This is a prototype for classroom demonstration. Disconnect power before changing the wiring and keep hands away from moving parts while it is running.
