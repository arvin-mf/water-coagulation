#include "config.h"
#include "IntervalTimer.h"
#include "SensorReader.h"
#include "ActuatorWriter.h"
#include "InputScheduler.h"
#include "VariablesProcess.h"
#include "Logger.h"

IntervalTimer sampler(IDENTIFICATION_SAMPLING_TIME_MS);
SensorReader turbidity_sensor(TURBIDITY_SENSOR_PIN);
ActuatorWriter pump(PUMP_PIN);
InputScheduler input_scheduler;
VariablesProcess v_process(V, k);
Logger logger;

unsigned long t0;

void setup() {
  turbidity_sensor.begin();
  pump.begin();
  logger.begin();

  Serial.println("t,x,u,c,pwm");

  t0 = millis();
}

void loop() {
  unsigned long millisNow = millis();
  float t = (millisNow - t0) / 1000.0;

  int pwm = input_scheduler.getPWM(t);
  pump.writePWM(pwm);

  if (sampler.shouldDo(millisNow)) {
    float dt = IDENTIFICATION_SAMPLING_TIME_MS / 1000.0;

    float u = v_process.calculateMassFlow(pwm); // g/s tawas
    float c = v_process.updateC(u, dt);
    float x = turbidity_sensor.read();

    logger.log(t, x, u, c, pwm);
  }
}
