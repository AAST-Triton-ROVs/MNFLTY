#include "ph_sensor.h"

#define SENSOR_READINGS 20
#define MS_BETWEEN_READINGS 10

float PHSensor::read() {
  unsigned long avgValue = 0;
  for (unsigned i = 0; i < SENSOR_READINGS; ++i) {
    avgValue += analogRead(_sensorPin);
    delay(10);
  }
  avgValue /= SENSOR_READINGS;

  float phValue = (float)avgValue * 5.0 / 1024 / 6;
  phValue = 3.5 * phValue + 1.05;

  return phValue;
}

PHSensor::PHSensor(unsigned sensorPin) {
  _sensorPin = sensorPin;
}

PHSensor::PHSensor() {}