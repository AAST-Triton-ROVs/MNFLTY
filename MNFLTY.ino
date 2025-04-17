#include "gripper.h"
#include "camera.h"
#include "pump.h"
#include "ph_sensor.h"

#define CAMERA_SERVO_PIN 11
#define RIGHT_SERVO_PIN 10
#define LEFT_SERVO_PIN 9
#define JAW_SERVO_PIN 6
#define PUMP_CONTROL_PIN 8
#define PH_SENSOR_PIN A0

Gripper gripper;
Camera camera;
Pump pump;
PHSensor phSensor;

void reset_all() {
  gripper.reset();
  camera.reset();
  pump.off();
}

void setup() {
  gripper.attach(LEFT_SERVO_PIN, RIGHT_SERVO_PIN, JAW_SERVO_PIN);
  camera.attach(CAMERA_SERVO_PIN);
  pump.attach(PUMP_CONTROL_PIN);
  phSensor.attach(PH_SENSOR_PIN);

  reset_all();

  // Serial setup
  Serial.begin(115200);
  while (!Serial)
    ;
}

void loop() {
  gripper.update();
  if (Serial.available() <= 0) {
    return;
  }

  int command = Serial.readStringUntil('\n').toInt();
  switch (command) {
    case 1:
      gripper.openJaws();
      break;
    case -1:
      gripper.closeJaws();
      break;
    case 2:
      // pitch up
      gripper.pitchUp();
      break;
    case -2:
      // pitch down
      gripper.pitchDown();
      break;
    case 3:
      // roll right
      gripper.rollClockwise();
      break;
    case -3:
      // roll left
      gripper.rollCounterClockwise();
      break;
    case 4:
      camera.pitchUp();
      break;
    case -4:
      camera.pitchDown();
      break;
    case 5:
      pump.on();
      break;
    case -5:
      pump.off();
      break;
    case 6:
      Serial.println(phSensor.read());
      break;
    case 100:
      // RESET
      reset_all();
      break;
  }
}
