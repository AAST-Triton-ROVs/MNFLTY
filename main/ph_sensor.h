#ifndef PH_SENSOR
#define PH_SENSOR

class PHSensor {
private:
  unsigned _sensorPin;;

public:
  PHSensor(unsigned sensorPin);
  
  float read();
};

#endif