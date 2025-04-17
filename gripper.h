#include <Servo.h>

#ifndef GRIPPER
#define GRIPPER

class Gripper {
private:
  Servo _leftServo, _rightServo, _jawServo;
  int _leftServoAngle, _rightServoAngle, _jawServoAngle;

  void _updateServos();

public:
  Gripper(
    unsigned leftServoPWMPin, 
    unsigned rightServoPWMPin,
    unsigned jawServoPWMPin);
  
  Gripper();

  void openJaws();

  void closeJaws();

  void pitchUp();

  void pitchDown();

  void rollClockwise();

  void rollCounterClockwise();

  void reset();
};

#endif
