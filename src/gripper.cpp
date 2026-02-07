#include "gripper.h"
#include <Arduino.h>

#define PWM_PIN 2
#define DIR_PIN 3




void Gripper::openJaws() {
  
  digitalWrite(PWM_PIN,LOW);
}

void Gripper::closeJaws() {
  digitalWrite(PWM_PIN,HIGH);
}
