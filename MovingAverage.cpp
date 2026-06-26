#include "MovingAverage.h"

MovingAverage::MovingAverage(int windowSize) {
  _windowSize = windowSize;
  _buffer = new float[_windowSize];
  reset();
}

MovingAverage::~MovingAverage() {
  delete[] _buffer;
}

void MovingAverage::reset() {
  _currentIndex = 0;
  _sum = 0.0;
  _count = 0;
  for (int i = 0; i < _windowSize; i++) {
      _buffer[i] = 0.0;
  }
}

float MovingAverage::filter(float inputBaru) {
  if (_count < _windowSize) {
    _buffer[_currentIndex] = inputBaru;
    _sum += inputBaru;
    _count++;
    _currentIndex = (_currentIndex + 1) % _windowSize;
    return _sum / _count;
  } else {
    _sum -= _buffer[_currentIndex];
    _buffer[_currentIndex] = inputBaru;
    _sum += inputBaru;
    _currentIndex = (_currentIndex + 1) % _windowSize;
    return _sum / _windowSize;
  }
}
