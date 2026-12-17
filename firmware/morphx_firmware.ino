#include "morphx_config.h"

#if MORPHX_HARDWARE_CONFIGURED
#include <Servo.h>
Servo morphServo;
#endif

String inputLine;
String activeMode = "COMPACT";
int leftSpeed = 0;
int rightSpeed = 0;
int servoAngle = MORPHX_SERVO_HOME_DEG;
unsigned long lastDriveCommandMs = 0;

bool validMode(const String& mode) {
  return mode == "COMPACT" || mode == "SNAKE" ||
         mode == "WIDE" || mode == "MANIPULATION";
}

void stopMotors() {
  leftSpeed = 0;
  rightSpeed = 0;
#if MORPHX_HARDWARE_CONFIGURED
  analogWrite(MORPHX_LEFT_PWM_PIN, 0);
  analogWrite(MORPHX_RIGHT_PWM_PIN, 0);
#endif
}

#if MORPHX_HARDWARE_CONFIGURED
void setOneMotor(int pwmPin, int in1Pin, int in2Pin, int speedValue) {
  int magnitude = abs(speedValue);
  digitalWrite(in1Pin, speedValue >= 0 ? HIGH : LOW);
  digitalWrite(in2Pin, speedValue >= 0 ? LOW : HIGH);
  analogWrite(pwmPin, constrain(magnitude, 0, 255));
}

void driveMotors(int left, int right) {
  leftSpeed = constrain(left, -255, 255);
  rightSpeed = constrain(right, -255, 255);
  setOneMotor(MORPHX_LEFT_PWM_PIN, MORPHX_LEFT_IN1_PIN,
              MORPHX_LEFT_IN2_PIN, leftSpeed);
  setOneMotor(MORPHX_RIGHT_PWM_PIN, MORPHX_RIGHT_IN1_PIN,
              MORPHX_RIGHT_IN2_PIN, rightSpeed);
  lastDriveCommandMs = millis();
}
#endif

void reportStatus() {
  Serial.print("STATUS MODE="); Serial.print(activeMode);
  Serial.print(" LEFT="); Serial.print(leftSpeed);
  Serial.print(" RIGHT="); Serial.print(rightSpeed);
  Serial.print(" SERVO="); Serial.print(servoAngle);
  Serial.print(" HW_CONFIGURED="); Serial.println(MORPHX_HARDWARE_CONFIGURED);
}

void handleCommand(String line) {
  line.trim();
  if (line.length() == 0) return;

  if (line == "PING") {
    Serial.println("OK PONG");
    return;
  }
  if (line == "STATUS") {
    reportStatus();
    return;
  }
  if (line == "STOP") {
    stopMotors();
    Serial.println("OK STOP");
    return;
  }
  if (line.startsWith("MODE ")) {
    String requested = line.substring(5);
    requested.trim();
    if (!validMode(requested)) {
      Serial.println("ERR UNKNOWN_MODE");
      return;
    }
    activeMode = requested;
    Serial.print("OK MODE "); Serial.println(activeMode);
    return;
  }
  if (line.startsWith("DRIVE ")) {
#if MORPHX_HARDWARE_CONFIGURED
    int splitAt = line.indexOf(' ', 6);
    if (splitAt < 0) { stopMotors(); Serial.println("ERR DRIVE_FORMAT"); return; }
    int left = line.substring(6, splitAt).toInt();
    int right = line.substring(splitAt + 1).toInt();
    driveMotors(left, right);
    Serial.println("OK DRIVE");
#else
    stopMotors();
    Serial.println("ERR HW_NOT_CONFIGURED");
#endif
    return;
  }
  if (line.startsWith("SERVO ")) {
#if MORPHX_HARDWARE_CONFIGURED
    int requested = line.substring(6).toInt();
    servoAngle = constrain(requested, MORPHX_SERVO_MIN_DEG, MORPHX_SERVO_MAX_DEG);
    morphServo.write(servoAngle);
    Serial.println("OK SERVO");
#else
    Serial.println("ERR HW_NOT_CONFIGURED");
#endif
    return;
  }

  stopMotors();
  Serial.println("ERR UNKNOWN_COMMAND");
}

void setup() {
  Serial.begin(MORPHX_SERIAL_BAUD);
  inputLine.reserve(96);
#if MORPHX_HARDWARE_CONFIGURED
  pinMode(MORPHX_LEFT_PWM_PIN, OUTPUT);
  pinMode(MORPHX_LEFT_IN1_PIN, OUTPUT);
  pinMode(MORPHX_LEFT_IN2_PIN, OUTPUT);
  pinMode(MORPHX_RIGHT_PWM_PIN, OUTPUT);
  pinMode(MORPHX_RIGHT_IN1_PIN, OUTPUT);
  pinMode(MORPHX_RIGHT_IN2_PIN, OUTPUT);
  morphServo.attach(MORPHX_SERVO_PIN);
  morphServo.write(servoAngle);
#endif
  stopMotors();
  Serial.println("OK MORPHX_READY");
}

void loop() {
  while (Serial.available() > 0) {
    char ch = (char)Serial.read();
    if (ch == '\n') {
      handleCommand(inputLine);
      inputLine = "";
    } else if (ch != '\r' && inputLine.length() < 96) {
      inputLine += ch;
    }
  }

#if MORPHX_HARDWARE_CONFIGURED
  if ((leftSpeed != 0 || rightSpeed != 0) &&
      millis() - lastDriveCommandMs > MORPHX_DRIVE_TIMEOUT_MS) {
    stopMotors();
    Serial.println("WARN DRIVE_TIMEOUT_STOP");
  }
#endif
}
