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
  _integral += error * _Ts;

  float p = _Kp * error;
  
  float output;
  float origOutput = p + _Ki * _integral;
  
  if (origOutput > _outputMax) {
    output = _outputMax;
    _integral = (_outputMax - p) / _Ki;
  } else if (origOutput < _outputMin) {
    output = _outputMin;
    _integral = (_outputMin - p) / _Ki;
  } else {
    output = origOutput;
  }
  
  _u = output;
  return origOutput;
}

float PIController::getU() const {
  return _u;
}

float PIController::getIntegral() const {
  return _integral;
}

void PIController::reset() {
  _integral = 0.0f;
}
