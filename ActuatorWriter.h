#ifndef ACTUATOR_WRITER_H
#define ACTUATOR_WRITER_H

class ActuatorWriter {
private:
  int _pin;
  int _resolution;
  int _maxDuty;
  float _maxRate;
  int _frequency;

public:
  ActuatorWriter(int p, float max, int r = 8, int f = 5000);

  void begin();
  void stop();
  void writeRaw(int duty);
};

#endif