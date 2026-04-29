#ifndef LOGGER_H
#define LOGGER_H

class Logger {
public:
  void begin();
  void log(float t, float x, int pwm, float u, float c);
};

#endif