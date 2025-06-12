#include "gripper.h"

#define INC_DEC 10
#define MAX_SERVO_ANGLE 176
#define MIN_SERVO_ANGLE 6
#define SERVO_STARTING_ANGLE 176

void Gripper::attach(unsigned jawServoPWMPin) {
  _jawServo.attach(jawServoPWMPin);
}

Gripper::Gripper() {
  _jawServoAngle = SERVO_STARTING_ANGLE;
};

void Gripper::openJaws() {
  if (_jawServoAngle + INC_DEC <= MAX_SERVO_ANGLE) {
    _jawServoAngle += INC_DEC;
  }

  _jawServo.write(_jawServoAngle);
}

void Gripper::closeJaws() {
  if (_jawServoAngle - INC_DEC >= MIN_SERVO_ANGLE) {
    _jawServoAngle -= INC_DEC;
  }

  _jawServo.write(_jawServoAngle);
}

void Gripper::reset() {
  _jawServo.write(SERVO_STARTING_ANGLE);
}