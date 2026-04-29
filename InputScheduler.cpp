#include "InputScheduler.h"

int InputScheduler::getPWM(float t) {
  if (t < 15) return 0;
  else if (t < 40) return 80;
  else if (t < 65) return 140;
  else if (t < 90) return 40;
  else return 0;
}