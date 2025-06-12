#include "gripper.h"
#include "pump.h"
#include "ph_sensor.h"
#include "led.h"
#include <avr/wdt.h>

#define JAW_SERVO_PIN 6
#define LED_CONTROL_PIN 9
#define PUMP_CONTROL_PIN 8
#define PH_SENSOR_PIN A0

Gripper gripper;
Pump pump;
Led led;
PHSensor phSensor;

void reset_peripherals() {
  gripper.reset();
  pump.off();
  led.off();
}

void reset_arduino() {
  wdt_disable();
  wdt_enable(WDTO_15MS);
  while (1) {}
}

void setup() {
  gripper.attach(JAW_SERVO_PIN);
  pump.attach(PUMP_CONTROL_PIN);
  phSensor.attach(PH_SENSOR_PIN);
  led.attach(LED_CONTROL_PIN);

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
      pump.on();
      break;
    case -2:
      pump.off();
      break;
    case 3:
      led.on();
      break;
    case -3:
      led.off();
      break;
    case 4:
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
