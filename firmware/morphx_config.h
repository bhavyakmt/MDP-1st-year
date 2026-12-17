#pragma once

// Hardware is intentionally DISABLED until the exact board, motor driver,
// motor voltage/current, and wiring are confirmed.
#define MORPHX_HARDWARE_CONFIGURED 0

// Example pin map for an Arduino Uno with a generic dual H-bridge.
// These are placeholders only. Do not enable hardware until the actual driver
// datasheet and wiring have been checked.
#define MORPHX_LEFT_PWM_PIN 5
#define MORPHX_LEFT_IN1_PIN 7
#define MORPHX_LEFT_IN2_PIN 8
#define MORPHX_RIGHT_PWM_PIN 6
#define MORPHX_RIGHT_IN1_PIN 10
#define MORPHX_RIGHT_IN2_PIN 11
#define MORPHX_SERVO_PIN 9

// A conservative prototype range. Calibrate against the physical linkage.
#define MORPHX_SERVO_MIN_DEG 20
#define MORPHX_SERVO_MAX_DEG 160
#define MORPHX_SERVO_HOME_DEG 90

// Stop the motors if a moving command is not refreshed within this interval.
#define MORPHX_DRIVE_TIMEOUT_MS 1000UL
#define MORPHX_SERIAL_BAUD 115200UL
