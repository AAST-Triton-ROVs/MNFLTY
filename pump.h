#ifndef PUMP
#define PUMP

class Pump {
private:
  unsigned _controlPin;
public:
  Pump();

  void attach(unsigned);

  void on();

  void off();
};

#endif