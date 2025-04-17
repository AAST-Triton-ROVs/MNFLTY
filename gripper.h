#include <Servo.h>

#ifndef GRIPPER
#define GRIPPER

class Gripper {
private:
  Servo _leftServo, _rightServo, _jawServo;
  int _jawServoAngle, _currentOperation;
  unsigned long _stopTime, _currentTime;
public:  
  Gripper();

  void attach(unsigned, unsigned, unsigned);

  void openJaws();

  void closeJaws();

  void pitchUp();

  void pitchDown();

  void rollClockwise();

  void rollCounterClockwise();

  void stopServos();

  void update();

  void reset();
};

#endif
