#include "gripper.h"
#include "relay.h"
#include "ph_sensor.h"
#include <avr/wdt.h>

#define JAW_SERVO_PIN 6
#define RELAY_CONTROL_PIN 8
#define PH_SENSOR_PIN A0

Gripper gripper;
Relay relay;
PHSensor phSensor;

void reset_peripherals() {
  gripper.reset();
  relay.off();
}

void reset_arduino() {
  wdt_disable();
  wdt_enable(WDTO_15MS);
  while (1) {}
}

void setup() {
  gripper.attach(JAW_SERVO_PIN);
  relay.attach(RELAY_CONTROL_PIN);
  phSensor.attach(PH_SENSOR_PIN);

  reset_peripherals();

  Serial.begin(115200);
  while (!Serial)
    ;
}

void loop() {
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
      relay.on();
      break;
    case -2:
      relay.off();
      break;
    case 3:
      Serial.println(phSensor.read());
      break;
    case 100:
      // RESET motors
      reset_peripherals();
      break;
    case 1000:
      reset_arduino();
      break;
    default:
      break;
  }
}
