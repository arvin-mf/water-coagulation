#include "config.h"
// #include "ActuatorWriter.h"
#include "IntervalTimer.h"
#include "wifi-serial.h"
#include "SensorReader.h"

IntervalTimer samplingTimer(SAMPLING_TIME_MS);
SensorReader turbiditySensor(TURBIDITY_SENSOR_PIN);
// ActuatorWriter pumpPwm(PUMP_PWM_PIN, MAX_PUMP);

unsigned long currentMillis = 0;

WiFiServer telnetServer;
WiFiClient telnetClient;

void setup() {
  Serial.begin(115200);

  turbiditySensor.begin();
  // pumpPwm.begin();

  // setupWiFiSerial();

  Serial.println("Waktu(s)\tADC\tNTU");
}

void loop() {
  // if (millis() - startMillis < 6000) {
  //   pumpPwm.writeRaw(225);
  // } else {
  //   pumpPwm.writeRaw(0);
  // }

  currentMillis = millis();

  if (samplingTimer.shouldDo(currentMillis)) {
    float v = turbiditySensor.read();

    // sendWiFiSerial(currentMillis/1000, v);

    Serial.print(currentMillis/1000);
    Serial.print("\t\t");
    Serial.print(v);
    Serial.print("\t");
    Serial.println(turbiditySensor.getNTU(v));
  }

}
