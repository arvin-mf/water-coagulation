#include "LowPassFilter.h"

LowPassFilter::LowPassFilter(float Ts) {
  // 1/(s+1)
  _a = 1.0f / (1.0f + Ts);
  _b = Ts / (1.0f + Ts);
  _yPrev = 0.0f;
}

float LowPassFilter::update(float u) {
  _yPrev = _a * _yPrev + _b * u;
  return _yPrev;
}

void LowPassFilter::reset() {
  _yPrev = 0.0f;
}

float LowPassFilter::getY() const {
  return _yPrev;
}
