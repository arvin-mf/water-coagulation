#include "ActuatorWriter.h"

#include "Arduino.h"

ActuatorWriter::ActuatorWriter(int p) : _pin(p) {}

void ActuatorWriter::begin() {
  pinMode(_pin, OUTPUT);
}

void ActuatorWriter::write(float value) {
  analogWrite(_pin, value);
}