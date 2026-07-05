#include "PIController.h"

PIController::PIController(float Kp, float Ki, float Ts) {
  _Kp = Kp;
  _Ki = Ki;
  _Ts = Ts;
  _integral = 0.0f;
  _outputMin = 0.0f;
  _outputMax = 255.0f;
  _u = 0.0f;
}

void PIController::setOutputLimit(float min, float max) {
  _outputMin = min;
  _outputMax = max;
}

float PIController::update(float error) {
  float outputBefore = _Kp*error + _Ki*_integral;

  if (!(((outputBefore > _outputMax) && (error > 0)) || ((outputBefore < _outputMin) && (error < 0)))) {
    _integral += error * _Ts;
  }

  float output = _Kp*error + _Ki*_integral;

  if (output > _outputMax) {
    _u = _outputMax;
  } else if (output < _outputMin) {
    _u = _outputMin;
  } else {
    _u = output;
  }

  return output;
}

float PIController::getU() {
  return _u;
}

void PIController::reset() {
  _integral = 0.0f;
}
