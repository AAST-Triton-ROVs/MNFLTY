#include "camera.h"

#define MIN_SERVO_ANGLE 6
#define MAX_SERVO_ANGLE 179
#define INC_DEC 20
#define STARTING_ANGLE 93

void Camera::_updateServo() {
  _cameraServo.write(_cameraServoAngle);
}

Camera::Camera(unsigned servoPWMPin) {
  _cameraServo.attach(servoPWMPin);
  _cameraServoAngle = STARTING_ANGLE;
}

Camera::Camera() {}

void Camera::pitchUp() {
  if (_cameraServoAngle + INC_DEC <= MAX_SERVO_ANGLE) {
    _cameraServoAngle += INC_DEC;
  }

  _updateServo();
}

void Camera::pitchDown() {
  if (_cameraServoAngle - INC_DEC >= MIN_SERVO_ANGLE) {
    _cameraServoAngle -= INC_DEC;
  }

  _updateServo();
}

void Camera::reset() {
  _cameraServoAngle = STARTING_ANGLE;

  _updateServo();
}