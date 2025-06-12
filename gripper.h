#include <Servo.h>

#ifndef GRIPPER
#define GRIPPER

class Gripper {
private:
  Servo _jawServo;
  int _jawServoAngle;
public:
  Gripper();

  void attach(unsigned, unsigned, unsigned);

  void openJaws();

  void closeJaws();

  void stopServos();

  void reset();
};

#endif
