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
  
  void update(float u, float& yNoDelay, float& yWithDelay);
  void correctY(float yPlant, float yWithDelay, float yNoDelay);
  void reset();

  float getYPrev() const;
  int getDelaySamples() const;
};

#endif