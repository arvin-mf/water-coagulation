#include "IntervalTimer.h"

IntervalTimer::IntervalTimer(unsigned long intervalMS) : _interval(intervalMS), _lastMillis(0) {}

bool IntervalTimer::shouldDo(unsigned long m) {
  if (m - _lastMillis >= _interval) {
    _lastMillis = m;

    return true;
  }

  return false;
}

void IntervalTimer::reset(unsigned long m) {
  _lastMillis = m;
}