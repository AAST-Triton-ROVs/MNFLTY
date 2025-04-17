#include <Servo.h>

#ifndef CAMERA
#define CAMERA
class Camera {
private:
  Servo _cameraServo;
  unsigned _cameraServoAngle;
public:
  Camera();

  void attach(unsigned);

  void pitchUp();

  void pitchDown();

  void reset();
};

#endif