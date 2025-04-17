#include "gripper.h"

#define INC_DEC 10
#define JAW_STARTING_ANGLE 90
#define MAX_SERVO_ANGLE 176
#define MIN_SERVO_ANGLE 6
#define MS_PER_MOVEMENT 100
#define NEUTRAL_PWM 1500
#define MAX_PWM 1800
#define MIN_PWM 1200

void Gripper::attach(unsigned leftServoPWMPin, unsigned rightServoPWMPin, unsigned jawServoPWMPin) {
  _leftServo.attach(leftServoPWMPin);
  _rightServo.attach(rightServoPWMPin);
  _jawServo.attach(jawServoPWMPin);
}

Gripper::Gripper() {
  _jawServoAngle = JAW_STARTING_ANGLE;

  _currentOperation = 0;
  _stopTime = _currentTime = 0;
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

void Gripper::pitchUp() {
  if (_currentOperation == 2) {
    _stopTime += MS_PER_MOVEMENT;
    return;
  }

  _stopTime = millis() + MS_PER_MOVEMENT;
  _currentOperation = 2;
  _leftServo.writeMicroseconds(MAX_PWM);
  _rightServo.writeMicroseconds(MIN_PWM);
}

void Gripper::pitchDown() {
  if (_currentOperation == -2) {
    _stopTime += MS_PER_MOVEMENT;
    return;
  }

  _stopTime = millis() + MS_PER_MOVEMENT;
  _currentOperation = -2;
  _leftServo.writeMicroseconds(MIN_PWM);
  _rightServo.writeMicroseconds(MAX_PWM);
}

void Gripper::rollClockwise() {
  if (_currentOperation == 3) {
    _stopTime += MS_PER_MOVEMENT;
    return;
  }

  _stopTime = millis() + MS_PER_MOVEMENT;
  _currentOperation = 3;
  _leftServo.writeMicroseconds(MAX_PWM);
  _rightServo.writeMicroseconds(MAX_PWM);
}

void Gripper::rollCounterClockwise() {
  if (_currentOperation == -3) {
    _stopTime += MS_PER_MOVEMENT;
    return;
  }

  _stopTime = millis() + MS_PER_MOVEMENT;
  _currentOperation = -3;
  _leftServo.writeMicroseconds(MIN_PWM);
  _rightServo.writeMicroseconds(MIN_PWM);
}

void Gripper::stopServos() {
  _leftServo.writeMicroseconds(NEUTRAL_PWM);
  _rightServo.writeMicroseconds(NEUTRAL_PWM);
}

void Gripper::update() {
  _currentTime = millis();
  if (_currentTime >= _stopTime) {
    stopServos();
    _currentOperation = 0;
    return;
  }

  switch (_currentOperation) {
    case 2:
      _leftServo.writeMicroseconds(MAX_PWM);
      _rightServo.writeMicroseconds(MIN_PWM);
      break;
    case -2:
      _leftServo.writeMicroseconds(MIN_PWM);
      _rightServo.writeMicroseconds(MAX_PWM);
      break;
    case 3:
      _leftServo.writeMicroseconds(MAX_PWM);
      _rightServo.writeMicroseconds(MAX_PWM);
      break;
    case -3:
      _leftServo.writeMicroseconds(MIN_PWM);
      _rightServo.writeMicroseconds(MIN_PWM);
      break;
  };
}

void Gripper::reset() {
  _jawServo.write(JAW_STARTING_ANGLE);
}
