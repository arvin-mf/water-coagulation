#ifndef CONFIG_H
#define CONFIG_H

const int TURBIDITY_SENSOR_PIN = 34;
const int PUMP_PWM_PIN = 18;

const float MAX_PUMP = 40.0;

const unsigned long SAMPLING_TIME_MS = 20;

const int BUFFER_SIZE = 62;

const int TELNET_PORT = -1;

const char* ssid = "";
const char* password = "";

#endif