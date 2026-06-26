#ifndef MOVING_AVERAGE_H
#define MOVING_AVERAGE_H

class MovingAverage {
private:
  int _windowSize;
  float* _buffer;
  int _currentIndex;
  float _sum;
  int _count;

public:
  MovingAverage(int windowSize);
  ~MovingAverage();

  void reset();
  float filter(float inputBaru);
};

#endif
