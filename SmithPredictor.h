#ifndef SMITH_PREDICTOR_H
#define SMITH_PREDICTOR_H

#include "FOPDT.h"

class SmithPredictor {
private:
  FOPDT& _model;
  float _setpoint;
  float _yNoDelay;
  float _yWithDelay;
  float _feedback;

public:
  SmithPredictor(FOPDT& modelRef);

  void updateModel(float u);
  void correct(float yPlant);
  void setSetpoint(float sp);
  void reset();

  float getPrediction() const;
  float getDelayed() const;
  float getFeedback() const;
  float getError() const;
};

#endif