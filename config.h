#ifndef CONFIG_H
#define CONFIG_H

const int TURBIDITY_SENSOR_PIN = 34;
const int PUMP_PIN = 25;

const unsigned long SAMPLING_TIME_MS = 20;
const unsigned long IDENTIFICATION_SAMPLING_TIME_MS = 500;

// 50 g/L; maks 40 mL/minute
// 1/30 = 0.0333 g/s
// k = 0.0333/255
const float k = 0.00013;
const float V = 0.8;

#endif