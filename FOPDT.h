#ifndef FOPDT_H
#define FOPDT_H

class FOPDT {
private:
  float _yPrev;
  float _a, _b;
  float* _delayBuffer;
  int _delaySamples;
  int _bufferSize;
  int _bufferIndex;

public:
  FOPDT(float K, float T, float theta, float Ts, float* buffer, int size);
  
  float update(float u, float& yWithDelay);
  float correctY(float yPlant, float yWithDelay, float yNoDelay);
  void setInitialState(float y);
  void reset();

  float getYPrev() const;
  int getDelaySamples() const;
};

#endif