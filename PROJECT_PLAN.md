# MORPH-X software starter plan

## Proposed project layout

```text
MORPHX_Software/
  firmware/
    morphx_firmware.ino
    morphx_config.h
  desktop/
    morphx_raylib_gui.cpp
    serial_comm.cpp
    serial_comm.h
    CMakeLists.txt
  vision/
    camera_viewer.py
    defect_detector.py
    requirements.txt
  docs/
    serial_protocol.md
```

## Responsibilities

- **Firmware** reads safe, bounded commands from the PC; drives two DC motors
  through the selected motor driver and one servo; and reports status/faults.
- **Raylib desktop GUI** shows the four MORPH-X modes, offers operator movement
  and stop controls, and communicates over a selected serial port.
- **Camera viewer** opens a USB camera or other selected camera source and can
  save a still frame or short recording.
- **Defect detector** processes camera frames and overlays detections. Its
  behavior must be chosen for a specific defect class and camera view; it
  should not claim inspection-grade results without suitable examples and
  validation.

## Proposed command format

Use simple newline-terminated ASCII commands so firmware and desktop code can
be debugged with a serial monitor:

```text
PING
MODE COMPACT
MODE SNAKE
MODE WIDE
MODE MANIPULATION
DRIVE <left -255..255> <right -255..255>
SERVO <angle 0..180>
STOP
STATUS
```

Responses begin with `OK`, `STATUS`, or `ERR`. The firmware should stop both
motors on startup, serial disconnect, malformed commands, and an explicit
`STOP`. Servo angles and motor polarity require calibration on the physical
robot before use.

## Decisions needed before hardware-specific code

1. Exact microcontroller board and motor-driver model, with motor-driver pin
   labels or a wiring photo.
2. Camera type and how it connects to the laptop/robot.
3. Defect to detect (for example cracks, corrosion, or blockage) and a few
   representative images or videos. If no defect/data is chosen yet, implement
   the viewer and frame capture first, leaving detection as a clearly marked
   placeholder.

These decisions affect pin assignments, serial-port handling, camera capture,
and what a meaningful detector can recognize. Dimensions and hardware shown in
the MORPH-X concept images are not treated as electrical specifications.
