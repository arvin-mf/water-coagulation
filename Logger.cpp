#include "Logger.h"

#include "Arduino.h"

void Logger::begin() {
  Serial.begin(115200);
}

void Logger::log(float t, float x, int pwm, float u, float c) {
  Serial.print(t, 1);
  Serial.print(",");
  Serial.print(x, 2);
  Serial.print(",");
  Serial.print(u, 5);
  Serial.print(",");
  Serial.print(c, 5);
  Serial.print(",");
  Serial.println(pwm);
}