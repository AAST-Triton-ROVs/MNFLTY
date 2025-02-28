#include "pump.h"


Pump::Pump(unsigned inPin) {
  _inPin = inPin;

  pinMode(_inPin, OUTPUT);
  off();
}
void Pump::on() {
  digitalWrite(_inPin, true);
}

void Pump::off() {
  digitalWrite(_inPin, false);
}
