#include "SmithPredictor.h"

SmithPredictor::SmithPredictor(FOPDT& modelRef) : _model(modelRef) {
  _setpoint = 0.0f;
  _yNoDelay = 0.0f;
  _yWithDelay = 0.0f;
}

void SmithPredictor::updateModel(float u) {
  _model.update(u, _yNoDelay, _yWithDelay);
}

void SmithPredictor::correct(float yPlant) {
  _model.correctY(yPlant, _yWithDelay, _yNoDelay);
}

void SmithPredictor::setSetpoint(float sp) {
  _setpoint = sp;
}

void SmithPredictor::reset() {
  _model.reset();
  _yNoDelay = 0.0f;
  _yWithDelay = 0.0f;
}

float SmithPredictor::getPrediction() const {
  return _yNoDelay;
}

float SmithPredictor::getDelayed() const {
  return _yWithDelay;
}

float SmithPredictor::getError() const {
  return _setpoint - _yNoDelay;
}
