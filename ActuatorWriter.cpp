#include "ActuatorWriter.h"

#include "Arduino.h"

ActuatorWriter::ActuatorWriter(int p) : _pin(p) {}

void ActuatorWriter::begin() {
  ledcAttach(_pin, 5000, 8);
}

void ActuatorWriter::writePWM(int pwm) {
  ledcWrite(_pin, pwm);
}