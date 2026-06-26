#include "SensorReader.h"

#include "Arduino.h"

SensorReader::SensorReader(int p, int windowSize) {
    _pin = p;
    _recentValue = 0.0;
    _filterMA = new MovingAverage(windowSize);
}

SensorReader::~SensorReader() {
    delete _filterMA;
}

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

float SensorReader::getFilteredRecent() {
    return _filterMA->filter(_recentValue);
}

float SensorReader::getNTU(float f) {
    float ntu = 1528.73 - 3.1 * f;

    if (ntu < 0) {
        ntu = 0;
    }

    return ntu;
}