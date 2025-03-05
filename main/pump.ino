#include "pump.h"


Pump::Pump(unsigned inPin) {
  _inPin = inPin;

  pinMode(_inPin, OUTPUT);
}

Pump::Pump() {}

void Pump::on() {
  digitalWrite(_inPin, false);
}

void Pump::off() {
  digitalWrite(_inPin, true);
}
