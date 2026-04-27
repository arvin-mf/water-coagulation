#ifndef INTERVAL_TIMER_H
#define INTERVAL_TIMER_H

class IntervalTimer {
private:
  unsigned long _lastMillis;
  unsigned long _interval;

public:
  IntervalTimer(unsigned long intervalMS);

  bool shouldDo(unsigned long m);
  void reset(unsigned long m);
};

#endif