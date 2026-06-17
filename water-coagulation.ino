#include "config.h"
#include "ActuatorWriter.h"
// #include "IntervalTimer.h"
// #include "SensorReader.h"

// IntervalTimer samplingTimer(SAMPLING_TIME_MS);
// SensorReader turbiditySensor(TURBIDITY_SENSOR_PIN);
ActuatorWriter pumpPwm(PUMP_PWM_PIN, MAX_PUMP);

// unsigned long lastMillis = 0;

void setup() {
  Serial.begin(115200);

  // turbiditySensor.begin();
  pumpPwm.begin();

}

void loop() {
  // unsigned long currentMillis = millis();

  // if (samplingTimer.shouldDo(currentMillis)) {
  //   float adcVal = turbiditySensor.read();

  //   Serial.printf("ADC: %f\n", adcVal);
  // }


  pumpPwm.writeRaw(225);
  Serial.println("duty: 225");
  delay(3000);
  pumpPwm.writeRaw(250);
  Serial.println("duty: 250");
  delay(3000);
  pumpPwm.writeRaw(200);
  Serial.println("duty: 200");
  delay(3000);
}
