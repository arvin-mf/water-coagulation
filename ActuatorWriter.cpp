#include "ActuatorWriter.h"

#include "Arduino.h"

ActuatorWriter::ActuatorWriter(int p, float max, int r, int f) {
  _pin = p;
  _resolution = r;
  _frequency = f;
  _maxRate = max;
  _maxDuty = (1 << _resolution) - 1;  // 2^r - 1
}

void ActuatorWriter::begin() {
  ledcAttach(_pin, _frequency, _resolution);
  stop();
}

void ActuatorWriter::stop() {
  ledcWrite(_pin, 0);
}

void ActuatorWriter::writeRaw(int duty) {
  if (duty > _maxDuty) duty = _maxDuty;

  ledcWrite(_pin, duty);
}