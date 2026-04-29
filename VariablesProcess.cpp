#include "VariablesProcess.h"

VariablesProcess::VariablesProcess(float v, float k) {
  V = v;
  k_pwm = k;
  c = 0.0;
}

float VariablesProcess::calculateMassFlow(int pwm) {
  return k_pwm * pwm;
}

float VariablesProcess::updateC(float u, float dt) {
  c = c + (u/V) * dt;
  return c;
}

float VariablesProcess::getC() {
  return c;
}