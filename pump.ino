#include "pump.h"

void Pump::attach(unsigned controlPin) {
  _controlPin = controlPin;
  pinMode(controlPin, OUTPUT);
}

Pump::Pump() {
  _controlPin = 0;
}

void Pump::on() {
  digitalWrite(_controlPin, LOW);
}

void Pump::off() {
  digitalWrite(_controlPin, HIGH);
}
