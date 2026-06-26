#ifndef WIFI_SERIAL_H
#define WIFI_SERIAL_H

#include <WiFi.h>
#include "config.h"

extern WiFiServer telnetServer;
extern WiFiClient telnetClient;

void setupWiFiSerial() {
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi.");
  while(WiFi.status() != WL_CONNECTED);

  Serial.println("WiFi: Connected.");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  telnetServer = WiFiServer(TELNET_PORT);

  telnetServer.begin();
  telnetServer.setNoDelay(true);
}

void setTelnetClient() {
  if (telnetServer.hasClient()) {
    if (!telnetClient || !telnetClient.connected()) {
      if (telnetClient) {
        telnetClient.stop();
      }
      telnetClient = telnetServer.available();

      telnetClient.print("Waktu s\tPWM\tADC\tADC_f\tNTU\t_");
    }
  } else {
    telnetServer.available().stop();
  }
}

void sendWiFiSerial(int t, int pwm, float adc, float adcFilter, float ntu) {
  setTelnetClient();

  if (telnetClient && telnetClient.connected()) {
    telnetClient.println();
    telnetClient.print(t);
    telnetClient.print("\t");
    telnetClient.print(pwm);
    telnetClient.print("\t");
    telnetClient.print(adc);
    telnetClient.print("\t");
    telnetClient.print(adcFilter);
    telnetClient.print("\t");
    telnetClient.print(ntu);
    telnetClient.print("\t");
  }
}

void sendWiFiSerialCount(int t) {
  setTelnetClient();

  if (telnetClient && telnetClient.connected()) {
    if ((t == 5) || (t == 10)) {
      telnetClient.print(t);
    } else {
      telnetClient.print(".");
    }
  }
}

#endif
