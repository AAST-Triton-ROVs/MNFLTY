#include <Servo.h>

#ifndef GRIPPER
#define GRIPPER

class Gripper {
private:
  Servo _leftServo, _rightServo;
  bool _moveMotor, _motorDirectionForward;
  unsigned _jawPWMPin, _jawDIRPin, _jawEncoderAPin, _jawEncoderBPin;
  int _leftServoAngle, _rightServoAngle;

  void _setJawPWM(unsigned pwm);

  void _setJawDirection(bool forward);

  void _updateServos();

  void _updateJaws();
public:
  Gripper(
    unsigned jawDIRPin, 
    unsigned jawPWMPin, 
    unsigned jawEncoderAPin,
    unsigned jawEncoderBPin, 
    unsigned leftServoPWMPin, 
    unsigned rightServoPWMPin);
  
  Gripper();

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
