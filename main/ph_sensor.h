#ifndef PH_SENSOR
#define PH_SENSOR

class PHSensor {
private:
  static unsigned _sensorPin;
  static unsigned long _avgValue;
  static float _phValue;
  TaskHandle_t _task;

  static void _readTask(void* pvParameters);
public:
  PHSensor(unsigned sensorPin);

  void startReading();

  bool newReadingReady();

  float getLastReading();
};

#endif