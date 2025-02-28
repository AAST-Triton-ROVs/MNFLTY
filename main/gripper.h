#include <ESP32Servo.h>

#ifndef GRIPPER
#define GRIPPER

class Gripper {
private:
  Servo _leftServo, _rightServo;
  bool _moveServos, _servoDirectionForward;
  unsigned _jawPWMPin, _jawDIRPin, _jawEncoderAPin, _jawEncoderBPin, _leftServoAngle, _rightServoAngle;

  void _setJawPWM(unsigned pwm);

  void _setJawDirection(bool forward);

  void _updateServos();

  void _updateJaws();
public:
  Gripper(unsigned jawDIRPin, unsigned jawPWMPin, unsigned jawEncoderAPin, unsigned jawEncoderBPin, unsigned leftServoPWMPin, unsigned rightServoPWMPin);

  void openJaws();

  void toggleOpenJaws();

  void closeJaws();

  void toggleCloseJaws();

  void stopJaws();

  void pitchUp();

  void pitchDown();

  void rollClockwise();

  void rollCounterClockwise();

  void reset();
};

#endif
