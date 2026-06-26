#include "config.h"
#include "ActuatorWriter.h"
#include "IntervalTimer.h"
#include "wifi-serial.h"
#include "SensorReader.h"

IntervalTimer samplingTimer(SAMPLING_TIME_MS);
SensorReader turbiditySensor(TURBIDITY_SENSOR_PIN);
ActuatorWriter pumpPwm(PUMP_PWM_PIN);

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

  // Serial.println("Waktu s\tADC\tNTU");
}

void loop() {
  // if (millis() - startMillis < 6000) {
  //   pumpPwm.writeRaw(225);
  // } else {
  //   pumpPwm.writeRaw(0);
  // }

  currentMillis = millis();

  if (currentMillis > 60000) {
    pwmSet = 204;
  } else {
    pwmSet = 0;
  }
  pumpPwm.writeRaw(pwmSet);

  if (samplingTimer.shouldDo(currentMillis)) {
    float v = turbiditySensor.read();
    int t = currentMillis/1000;

    float adcFiltered = turbiditySensor.getFilteredRecent();
    float ntu = turbiditySensor.getNTU(adcFiltered);
    sendWiFiSerial(t, pwmSet, v, adcFiltered, ntu);

    // Serial.print(t);
    // Serial.print("\t");
    // Serial.print(v);
    // Serial.print("\t");
    // Serial.println(ntu);

    lastSendMillis = currentMillis;
  } else {
    if (currentMillis % 1000 == 0) {
      if (currentMillis/1000 >= 15) {
        int t = (currentMillis - lastSendMillis)/1000;
        sendWiFiSerialCount(t);
      }
    }
  }

}
