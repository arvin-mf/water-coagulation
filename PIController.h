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

public:
  PIController(float Kp, float Ki, float Ts);

  void setOutputLimit(float min, float max);
  float update(float error);
  void reset();
};

#endif