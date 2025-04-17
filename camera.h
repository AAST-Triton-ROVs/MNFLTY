#include <Servo.h>

#ifndef CAMERA
#define CAMERA
class Camera {
private:
  Servo _cameraServo;
  unsigned _cameraServoAngle;

  void _updateServo();

public:
  Camera(unsigned servoPWMPin);

  Camera();

  void pitchUp();

  void pitchDown();

  void reset();
};

#endif