#include "SensorReader.h"

#include "Arduino.h"

SensorReader::SensorReader(int p) : _pin(p), _recentValue(0.0) {}

void SensorReader::begin() {
    pinMode(_pin, INPUT);
}

float SensorReader::read() {
    int raw = analogRead(_pin);
    _recentValue = (float)raw;

    return _recentValue;
}

float SensorReader::recentValue() {
    return _recentValue;
}