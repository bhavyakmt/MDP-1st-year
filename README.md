# MORPH-X software starter

This is the initial software foundation for the MORPH-X concept: Arduino-style
firmware, a Windows Raylib desktop control GUI, serial communication, a phone
or USB camera viewer, and a deliberately inactive defect-detector placeholder.

## What's included

- `firmware/morphx_firmware.ino` — line-based serial protocol and safe output
  hooks for two DC motors and a servo.
- `firmware/morphx_config.h` — pin map and calibration settings. Hardware is
  disabled by default because the board and driver are not yet known.
- `desktop/morphx_raylib_gui.cpp` — four mode buttons, COM connection, keyboard
  drive control, and a stop button.
- `desktop/serial_comm.cpp` / `.h` — Windows COM port transport.
- `desktop/morphx_config.h` / `CMakeLists.txt` — desktop settings and build.
- `vision/camera_viewer.py` — live view, still capture, and recording.
- `vision/defect_detector.py` — clear placeholder until an inspection target
  and example data are selected.
- `docs/serial_protocol.md` — shared command definitions.

## First run

1. Install Raylib and CMake, then build the desktop app from `desktop/` with
   CMake. Start `morphx_gui.exe COM3` (replace COM3 with the board's port).
2. Install Python and run `python -m pip install -r vision/requirements.txt`.
3. For a phone camera, start a phone camera-stream app and pass its stream URL:
   `python vision/camera_viewer.py --source "http://PHONE_STREAM_URL"`.
4. Upload the firmware to the board after confirming the exact hardware. It
   answers PING and MODE commands now; drive and servo commands return
   `ERR HW_NOT_CONFIGURED`.

## Hardware gate

The actual microcontroller, motor driver, motor/battery ratings, and wiring are
unknown. Keep `MORPHX_HARDWARE_CONFIGURED` set to `0` until those are identified.
Do not set it to `1` or wire the placeholder pins based on this starter alone.
Servo travel limits also need to be measured on the actual linkage.

Phone camera streaming depends on the app and phone platform. The viewer accepts
a camera index or a network stream URL. Defect detection is not active because
no defect class or labeled examples have been chosen.
