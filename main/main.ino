#include "gripper.h"
#include "camera.h"
#include "pump.h"
#include "ph_sensor.h"

#define CAMERA_SERVO_PIN 11
#define RIGHT_SERVO_PIN 10
#define LEFT_SERVO_PIN 9
#define PUMP_IN_PIN 8
#define GRIPPER_PWM_PIN 6
#define GRIPPER_DIR_PIN 2
#define GRIPPER_ENCODER_A_PIN 4
#define GRIPPER_ENCODER_B_PIN 3
#define RESET_CONTROL_PIN 2
#define PH_SENSOR_PIN A0

Gripper gripper;
Camera camera;
Pump pump;
PHSensor phSensor;

void restart_arduino() {
  digitalWrite(RESET_CONTROL_PIN, LOW);
}

void reset_all() {
  gripper.reset();
  camera.reset();
  pump.off();
}

void setup() {
  gripper = Gripper(GRIPPER_DIR_PIN, GRIPPER_PWM_PIN, GRIPPER_ENCODER_A_PIN, GRIPPER_ENCODER_B_PIN, LEFT_SERVO_PIN, RIGHT_SERVO_PIN);
  camera = Camera(CAMERA_SERVO_PIN);
  pump = Pump(PUMP_IN_PIN);
  phSensor = PHSensor(PH_SENSOR_PIN);

  reset_all();
  pinMode(RESET_CONTROL_PIN, OUTPUT);

  // Serial setup
  Serial.begin(115200);
  while (!Serial)
    ;
}

void loop() {
  if (Serial.available() <= 0) {
    return;
  }

  String st = Serial.readStringUntil('\n');
  int command = st.toInt();
  switch (command) {
    case 1:
      gripper.toggleCloseJaws();
      break;
    case -1:
      gripper.toggleOpenJaws();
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
    case 1000:
      restart_arduino();
      break;
  }
}
