#include "relay.h"

void Relay::attach(unsigned controlPin) {
  _controlPin = controlPin;
  pinMode(controlPin, OUTPUT);
}

Relay::Relay() {
  _controlPin = 0;
}

void Relay::on() {
  digitalWrite(_controlPin, LOW);
}

void Relay::off() {
  digitalWrite(_controlPin, HIGH);
}
