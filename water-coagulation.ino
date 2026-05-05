#include "config.h"
#include "IntervalTimer.h"
#include "SensorReader.h"

IntervalTimer sampling_timer(SAMPLING_TIME_MS);
SensorReader turbidity_sensor(TURBIDITY_SENSOR_PIN);

unsigned long lastMillis = 0;

void setup() {
  Serial.begin(115200);

  turbidity_sensor.begin();
}

void loop() {
  unsigned long currentMillis = millis();

  if (sampling_timer.shouldDo(currentMillis)) {
    float turbidity = turbidity_sensor.read();

    Serial.printf("turbidiy: %f\n", turbidity);
  }
}
