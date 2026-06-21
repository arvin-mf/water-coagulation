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

void sendWiFiSerial(unsigned long t, int ntu) {
  if (telnetServer.hasClient()) {
    if (!telnetClient || !telnetClient.connected()) {
      if (telnetClient) {
        telnetClient.stop();
      }
      telnetClient = telnetServer.available();

      telnetClient.println("Waktu(ms)\tADC");
    }
  } else {
    telnetServer.available().stop();
  }

  if (telnetClient && telnetClient.connected()) {
    telnetClient.print(t);
    telnetClient.print("\t");
    telnetClient.println(ntu);
  }
}

#endif
