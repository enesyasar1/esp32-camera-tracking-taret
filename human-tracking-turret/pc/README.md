# PC-side software

Python code that detects people, selects a target and sends `dx,dy` to the ESP32.

## Files

Put the final source files here (for example `main.py`).

## Run

```bash
pip install -r requirements.txt
python main.py
```

## Settings to check before running

- Camera index (0 is usually the default camera)
- Serial port (for example `COM3` on Windows) and baud rate
- `HEAD_RATIO` (target height inside the box, currently 0.10)
