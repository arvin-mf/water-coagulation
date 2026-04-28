#ifndef ACTUATOR_WRITER_H
#define ACTUATOR_WRITER_H

class ActuatorWriter {
private:
  int _pin;

public:
  ActuatorWriter(int p);

  void begin();
  void write(float value);
};

#endif