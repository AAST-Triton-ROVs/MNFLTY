#include <Servo.h>

#ifndef GRIPPER
#define GRIPPER

class Gripper {
private:
  Servo _jawServo;
  int _jawServoAngle;
public:
  Gripper();

  void attach(unsigned);

  void openJaws();

  void closeJaws();

  void reset();
};

#endif
