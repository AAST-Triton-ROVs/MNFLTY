#ifndef RELAY
#define RELAY

class Relay {
private:
  unsigned _controlPin;
public:
  Relay();

  void attach(unsigned);

  void on();

  void off();
};

#endif