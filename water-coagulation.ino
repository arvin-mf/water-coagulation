#include "config.h"
#include "IntervalTimer.h"
#include "ActuatorWriter.h"
#include "SensorReader.h"
#include "LowPassFilter.h"
#include "FOPDT.h"
#include "SmithPredictor.h"
#include "PIController.h"
#include "wifi-serial.h"

IntervalTimer samplingTimer(SAMPLING_TIME_MS);
SensorReader turbiditySensor(TURBIDITY_SENSOR_PIN);
ActuatorWriter pumpPwm(PUMP_PWM_PIN);

float plantBuffer[BUFFER_SIZE];
float filterBuffer[BUFFER_SIZE];
float samplingTimeS = (float)(SAMPLING_TIME_MS/1000);

FOPDT plant(-8.797f, 769.7f, 60.0f, samplingTimeS, plantBuffer, BUFFER_SIZE);
LowPassFilter sensorFilter(1.0f, samplingTimeS);
SmithPredictor smithPredictor(plant);
PIController piControl(-0.175f, -0.000228f, samplingTimeS);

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

  float initialPWM = 183.0;

  smithPredictor.setSetpoint(5.0);
  for (int i = 0; i < 60; i++) {
      smithPredictor.updateModel(0);
  }

  piControl.setOutputLimit(0.0f, 72.0f);

  pumpPwm.writeRaw((int)initialPWM);
}

void loop() {
  currentMillis = millis();

  if (samplingTimer.shouldDo(currentMillis)) {
    float adc = turbiditySensor.read();
    float adcFiltered = sensorFilter.update(adc);

    float yPlant = turbiditySensor.getNTU(adcFiltered);

    smithPredictor.correct(yPlant);
    float e = smithPredictor.getError();

    float uRaw = piControl.update(e);
    float u = piControl.getU();

    smithPredictor.updateModel(u);

    float fb = smithPredictor.getFeedback();
    float yNoD = smithPredictor.getPrediction();
    float yWithD = smithPredictor.getDelayed();
    float itg = piControl.getIntegral();
    // sendWiFiSerial(currentMillis/1000, adc, adcFiltered, yPlant, uRaw, u);
    int pwm = 183 + u;
    sendWiFiSerial(currentMillis/1000, yPlant, e, fb, yNoD, yWithD, itg, uRaw, u, pwm);

    pumpPwm.writeRaw(pwm);
  }

}
