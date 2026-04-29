#ifndef VARIABLES_PROCESS_H
#define VARIABLES_PROCESS_H

class VariablesProcess {
private:
  float c;
  float V;
  float k_pwm;

public:
  VariablesProcess(float volume, float k);

  float calculateMassFlow(int pwm);
  float updateC(float u, float dt);
  float getC();
};

#endif