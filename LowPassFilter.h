#ifndef LOW_PASS_FILTER_H
#define LOW_PASS_FILTER_H

class LowPassFilter {
private:
  float _a, _b;
  float _yPrev;
    
public:
  LowPassFilter(float T, float Ts);
  
  float update(float u);
  void setInitial(float y);
  void reset();
  float getY() const;
};

#endif