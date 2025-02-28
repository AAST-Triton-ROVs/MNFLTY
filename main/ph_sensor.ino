#include "ph_sensor.h"

#define SENSOR_READINGS 20

unsigned PHSensor::_sensorPin = NULL;
unsigned long PHSensor::_avgValue = NULL;
float PHSensor::_phValue = NULL;

void PHSensor::_readTask(void* pvParameters) {
  for (unsigned i = 0; i < SENSOR_READINGS; ++i) {
    _avgValue += analogRead(_sensorPin);
    delay(10);
  }
  _avgValue /= SENSOR_READINGS;

  _phValue = (float)_avgValue * 5.0 / 1024 / 6;
  _phValue = 3.5 * _phValue + 1.05;
}

PHSensor::PHSensor(unsigned sensorPin) {
  _task = NULL;
  _sensorPin = sensorPin;
  _phValue = NULL;
  _avgValue = 0;
}

void PHSensor::startReading() {
  _phValue = NULL;

  xTaskCreatePinnedToCore(_readTask, "PHReadingTask", 10000, NULL, 1, &_task, 0);
}

bool PHSensor::newReadingReady() {
  return _phValue != NULL;
}

float PHSensor::getLastReading() {
  if (!newReadingReady()) {
    return NULL;
  }

  float temp = _phValue;
  _phValue = NULL;
  _task = NULL;

  return temp;
}