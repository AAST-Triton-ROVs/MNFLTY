#include "gripper.h"

#define INC_DEC 20
#define STARTING_ANGLE 90
#define JAW_STARTING_ANGLE 176

void Gripper::_updateServos() {
  _leftServo.write(_leftServoAngle);
  _rightServo.write(_rightServoAngle);
  _jawServo.write(_jawServoAngle);
}

Gripper::Gripper(unsigned leftServoPWMPin, unsigned rightServoPWMPin, unsigned jawServoPWMPin) {
  _leftServoAngle = _rightServoAngle = STARTING_ANGLE;
  _jawServoAngle = JAW_STARTING_ANGLE;

  _leftServo.attach(leftServoPWMPin);
  _rightServo.attach(rightServoPWMPin);
  _jawServo.attach(jawServoPWMPin);

  // reset();
}

Gripper::Gripper(){};

void Gripper::openJaws() {
  if (_jawServoAngle + INC_DEC <= MAX_SERVO_ANGLE) {
    _jawServoAngle += INC_DEC;
  }

  _updateServos();
}

void Gripper::closeJaws() {
  if (_jawServoAngle - INC_DEC >= MIN_SERVO_ANGLE) {
    _jawServoAngle -= INC_DEC;
  }

  _updateServos();
}

void Gripper::pitchUp() {
  _leftServoAngle += INC_DEC;
  _rightServoAngle += INC_DEC;

  _updateServos();
}

void Gripper::pitchDown() {

  _leftServoAngle -= INC_DEC;
  _rightServoAngle -= INC_DEC;

  _updateServos();
}

void Gripper::rollClockwise() {

  _leftServoAngle -= INC_DEC;
  _rightServoAngle += INC_DEC;

  _updateServos();
}

void Gripper::rollCounterClockwise() {

  _leftServoAngle += INC_DEC;
  _rightServoAngle -= INC_DEC;

  _updateServos();
}

void Gripper::reset() {
  _leftServoAngle = STARTING_ANGLE;
  _rightServoAngle = STARTING_ANGLE;
  _jawServoAngle = JAW_STARTING_ANGLE;

  _updateServos();
}
