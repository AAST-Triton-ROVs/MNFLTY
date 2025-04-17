#ifndef PH_SENSOR
#define PH_SENSOR

class PHSensor {
private:
  unsigned _sensorPin;

public:
  PHSensor();

  void attach(unsigned);

  float read();
};

#endif