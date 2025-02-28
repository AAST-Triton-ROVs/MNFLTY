#include "gripper.h"

#define MIN_SERVO_ANGLE 6
#define MAX_SERVO_ANGLE 179
#define INC_DEC 20
#define STARTING_ANGLE 93
#define GRIPPER_JAW_PWM 150

void Gripper::_setJawPWM(unsigned pwm) {
  analogWrite(_jawPWMPin, pwm);
}

void Gripper::_setJawDirection(bool forward) {
  digitalWrite(_jawDIRPin, forward);
}

void Gripper::_updateServos() {
  _leftServo.write(_leftServoAngle);
  _rightServo.write(_rightServoAngle);
}

void Gripper::_updateJaws() {
  if (_moveServos) {
    _setJawPWM(GRIPPER_JAW_PWM);
  } else {
    _setJawPWM(0);
  }

  if (_servoDirectionForward) {
    _setJawDirection(true);
  } else {
    _setJawDirection(false);
  }
}

Gripper::Gripper(unsigned jawDIRPin, unsigned jawPWMPin, unsigned jawEncoderAPin, unsigned jawEncoderBPin, unsigned leftServoPWMPin, unsigned rightServoPWMPin) {
  _leftServoAngle = _rightServoAngle = STARTING_ANGLE;
  _moveServos = _servoDirectionForward = false;
  _jawEncoderAPin = jawEncoderAPin;
  _jawEncoderBPin = jawEncoderBPin;
  _jawDIRPin = jawDIRPin;
  _jawPWMPin = jawPWMPin;

  pinMode(_jawDIRPin, OUTPUT);
  pinMode(_jawPWMPin, OUTPUT);
  pinMode(_jawEncoderAPin, INPUT);
  pinMode(_jawEncoderBPin, INPUT);

  _leftServo.attach(leftServoPWMPin);
  _rightServo.attach(rightServoPWMPin);
}

void Gripper::openJaws() {
  _moveServos = true;
  _servoDirectionForward = true;

  _updateJaws();
}

void Gripper::toggleOpenJaws() {
  if (_moveServos) {
    stopJaws();
    return;
  }

  openJaws();
}

void Gripper::closeJaws() {
  _moveServos = true;
  _servoDirectionForward = false;

  _updateJaws();
}

void Gripper::toggleCloseJaws() {
  if (_moveServos) {
    stopJaws();
    return;
  }

  closeJaws();
}

void Gripper::stopJaws() {
  _moveServos = false;
  _updateJaws();
}

void Gripper::pitchUp() {
  if (_leftServoAngle + INC_DEC <= MAX_SERVO_ANGLE && _rightServoAngle + INC_DEC <= MAX_SERVO_ANGLE) {
    _leftServoAngle += INC_DEC;
    _rightServoAngle += INC_DEC;
  }

  _updateServos();
}

void Gripper::pitchDown() {
  if (_leftServoAngle - INC_DEC >= MIN_SERVO_ANGLE && _rightServoAngle - INC_DEC >= MIN_SERVO_ANGLE) {
    _leftServoAngle -= INC_DEC;
    _rightServoAngle -= INC_DEC;
  }

  _updateServos();
}

void Gripper::rollClockwise() {
  if (_leftServoAngle - INC_DEC >= MIN_SERVO_ANGLE && _rightServoAngle + INC_DEC <= MAX_SERVO_ANGLE) {
    _leftServoAngle -= INC_DEC;
    _rightServoAngle += INC_DEC;
  }

  _updateServos();
}

void Gripper::rollCounterClockwise() {
  if (_leftServoAngle + INC_DEC <= MAX_SERVO_ANGLE && _rightServoAngle - INC_DEC >= MIN_SERVO_ANGLE) {
    _leftServoAngle += INC_DEC;
    _rightServoAngle -= INC_DEC;
  }

  _updateServos();
}

void Gripper::reset() {
  _leftServoAngle = STARTING_ANGLE;
  _rightServoAngle = STARTING_ANGLE;
  _moveServos = false;

  _updateServos();
  _updateJaws();
}
