#include "gripper.h"

#define MIN_SERVO_ANGLE 0
#define MAX_SERVO_ANGLE 180
#define INC_DEC 20
#define STARTING_ANGLE 90
#define GRIPPER_JAW_PWM 255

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
  if (_moveMotor) {
    _setJawPWM(GRIPPER_JAW_PWM);
  } else {
    _setJawPWM(0);
  }

  if (_motorDirectionForward) {
    _setJawDirection(true);
  } else {
    _setJawDirection(false);
  }
}

Gripper::Gripper(unsigned jawDIRPin, unsigned jawPWMPin, unsigned jawEncoderAPin, unsigned jawEncoderBPin, unsigned leftServoPWMPin, unsigned rightServoPWMPin) {
  _leftServoAngle = _rightServoAngle = STARTING_ANGLE;
  _moveMotor = _motorDirectionForward = false;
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

  // reset();
}

Gripper::Gripper(){};

void Gripper::openJaws() {
  _moveMotor = true;
  _motorDirectionForward = true;

  _updateJaws();
}

void Gripper::toggleOpenJaws() {
  if (_moveMotor && _motorDirectionForward) {
    stopJaws();
    return;
  }

  openJaws();
}

void Gripper::closeJaws() {
  _moveMotor = true;
  _motorDirectionForward = false;

  _updateJaws();
}

void Gripper::toggleCloseJaws() {
  if (_moveMotor && !_motorDirectionForward) {
    stopJaws();
    return;
  }

  closeJaws();
}

void Gripper::stopJaws() {
  _moveMotor = false;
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
  _leftServo.write(STARTING_ANGLE);
  _rightServo.write(STARTING_ANGLE);
  _moveMotor = false;

  _updateJaws();
}
