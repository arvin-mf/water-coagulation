#ifndef PI_CONTROLLER_H
#define PI_CONTROLLER_H

class PIController {
private:
  float _Kp;
  float _Ki;
  float _Ts;
  float _integral;
  float _outputMax;
  float _outputMin;
  float _u;

public:
  PIController(float Kp, float Ki, float Ts);

  void setOutputLimit(float min, float max);
  float update(float error);
  float getU() const;
  float getIntegral() const;
  void reset();
};

#endif