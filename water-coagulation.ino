#include "config.h"
#include "ActuatorWriter.h"
#include "IntervalTimer.h"
#include "wifi-serial.h"
#include "SensorReader.h"
#include "FOPDT.h"
#include "LowPassFilter.h"
#include "SmithPredictor.h"
#include "PIController.h"

IntervalTimer samplingTimer(SAMPLING_TIME_MS);
SensorReader turbiditySensor(TURBIDITY_SENSOR_PIN);
ActuatorWriter pumpPwm(PUMP_PWM_PIN);

float plantBuffer[BUFFER_SIZE];
float filterBuffer[BUFFER_SIZE];
float samplingTimeS = (float)(SAMPLING_TIME_MS/1000);

FOPDT plant(-8.797f, 769.7f, 60.0f, samplingTimeS, plantBuffer, BUFFER_SIZE);
LowPassFilter sensorFilter(samplingTimeS);
SmithPredictor smithPredictor(plant);
PIController piControl(-7.0f, -0.0009f, samplingTimeS);

unsigned long currentMillis = 0;
unsigned long lastSendMillis = 0;
int pwmSet = 0;

WiFiServer telnetServer;
WiFiClient telnetClient;

void setup() {
  Serial.begin(115200);

  turbiditySensor.begin();
  pumpPwm.begin();

  setupWiFiSerial();

  smithPredictor.setSetpoint(5.0);
  piControl.setOutputLimit(183.33f, 255.0f);
}

void loop() {
  currentMillis = millis();

  // if (currentMillis > 60000) {
  //   pwmSet = 204;
  // } else {
  //   pwmSet = 0;
  // }
  // pumpPwm.writeRaw(pwmSet);

  if (samplingTimer.shouldDo(currentMillis)) {
    float adc = turbiditySensor.read();
    float adcFiltered = sensorFilter.update(adc);

    float yPlant = turbiditySensor.getNTU(adcFiltered);

    float e = smithPredictor.getError();

    float u = piControl.update(e);

    smithPredictor.updateModel(u);
    smithPredictor.correct(yPlant);

    pumpPwm.writeRaw((int)u);
  }

}
