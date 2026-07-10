#include "LowPassFilter.h"

LowPassFilter::LowPassFilter(float T, float Ts) {
  _a = T / (T + Ts);
  _b = Ts / (T + Ts);
  _yPrev = 0.0f;
}

float LowPassFilter::update(float u) {
  _yPrev = _a * _yPrev + _b * u;
  return _yPrev;
}

void LowPassFilter::setInitial(float y) {
  _yPrev = y;
}

void LowPassFilter::reset() {
  _yPrev = 0.0f;
}

float LowPassFilter::getY() const {
  return _yPrev;
}
