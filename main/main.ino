#include "gripper.h"
#include "camera.h"
#include "pump.h"
#include "ph_sensor.h"

#define CAMERA_SERVO_PIN 5
#define PUMP_IN_PIN 17
#define PH_SENSOR_PIN 0
#define RIGHT_SERVO_PIN 18
#define LEFT_SERVO_PIN 19
#define GRIPPER_PWM_PIN 23
#define GRIPPER_DIR_PIN 22
#define GRIPPER_ENCODER_A_PIN 4
#define GRIPPER_ENCODER_B_PIN 21

Gripper gripper = Gripper(GRIPPER_DIR_PIN, GRIPPER_PWM_PIN, GRIPPER_ENCODER_A_PIN, GRIPPER_ENCODER_B_PIN, LEFT_SERVO_PIN, RIGHT_SERVO_PIN);
Camera camera = Camera(CAMERA_SERVO_PIN);
Pump pump = Pump(PUMP_IN_PIN);
PHSensor phSensor = PHSensor(PH_SENSOR_PIN);

void reset_all() {
  gripper.reset();
  camera.reset();
  pump.off();
}

void setup() {
  reset_all();

  // Serial setup
  Serial.begin(115200);
  while (!Serial)
    ;
}

void loop() {
  if (Serial.available() <= 0) {
    return;
  }

  if (phSensor.newReadingReady()) {
    Serial.println("{\"type\":\"ph_reading\", \"value\":\"" + String(phSensor.getLastReading()) + "\"}");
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
      phSensor.startReading();
      break;

    case 100:
      // RESET
      reset_all();
      break;
    case 1000:
      ESP.restart();
      break;
  }
}
