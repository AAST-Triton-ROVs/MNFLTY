#ifndef LED
#define LED

class Led {
private:
  unsigned _controlPin;
public:
  Led();

  void attach(unsigned);

  void on();

  void off();
};

#endif