#include "led.h"

void Led::attach(unsigned controlPin) {
  _controlPin = controlPin;
  pinMode(controlPin, OUTPUT);
}

Led::Led() {
  _controlPin = 0;
}

void Led::on() {
  digitalWrite(_controlPin, LOW);
}

void Led::off() {
  digitalWrite(_controlPin, HIGH);
}
