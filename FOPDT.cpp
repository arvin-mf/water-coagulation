#include "FOPDT.h"

FOPDT::FOPDT(float K, float T, float theta, float Ts, float* buffer, int size) {
  _yPrev = 0.0f;

  _a = T/(T + Ts);
  _b = K*Ts/(T + Ts);

  _delaySamples = (int)(theta/Ts + 0.5f);
  if (_delaySamples < 1) {
    _delaySamples = 1;
  }

  _delayBuffer = buffer;
  _bufferSize = size;
  _bufferIndex = 0;

  for (int i = 0; i < _bufferSize; i++) {
    _delayBuffer[i] = 0.0f;
  }
}

float FOPDT::update(float u, float& yWithDelay) {
  float yNoDelay = _a*_yPrev + _b*u;
  _yPrev = yNoDelay;

  _delayBuffer[_bufferIndex] = yNoDelay;

  int delayIndex = (_bufferIndex - _delaySamples + _bufferSize) % _bufferSize;
  yWithDelay = _delayBuffer[delayIndex];

  _bufferIndex = (_bufferIndex + 1) % _bufferSize;

  return yNoDelay;
}

float FOPDT::correctY(float yPlant, float yWithDelay, float yNoDelay) {
  return yPlant - yWithDelay + yNoDelay;
}

void FOPDT::reset() {
  _yPrev = 0.0f;
  _bufferIndex = 0;
  for (int i = 0; i < _bufferSize; i++) {
    _delayBuffer[i] = 0.0f;
  }
}

float FOPDT::getYPrev() const {
  return _yPrev;
}

int FOPDT::getDelaySamples() const {
  return _delaySamples;
}
