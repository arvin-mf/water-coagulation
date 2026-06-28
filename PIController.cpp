#include "PIController.h"

PIController::PIController(float Kp, float Ki, float Ts) {
  _Kp = Kp;
  _Ki = Ki;
  _Ts = Ts;
  _integral = 0.0f;
  _outputMin = 0.0f;
  _outputMax = 255.0f;
}

void PIController::setOutputLimit(float min, float max) {
  _outputMin = min;
  _outputMax = max;
}

float PIController::update(float error) {
  _integral += error * _Ts;

  float output = _Kp*error + _Ki*_integral;

  if (output > _outputMax) {
    output = _outputMax;
  }
  if (output < _outputMin) {
    output = _outputMin;
  }

  return output;
}

void PIController::reset() {
  _integral = 0.0f;
}
