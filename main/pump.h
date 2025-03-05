#ifndef PUMP
#define PUMP

class Pump {
private:
  unsigned _inPin;
public:
  Pump(unsigned inPin);

  Pump();

  void on();

  void off();
};

#endif