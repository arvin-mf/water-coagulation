#ifndef SENSOR_READER_H
#define SENSOR_READER_H

#include "MovingAverage.h"

class SensorReader {
private:
    int _pin;
    float _recentValue;
    MovingAverage* _filterMA;

public:
    SensorReader(int p, int windowSize = 10);
    ~SensorReader();

    void begin();
    float read();
    float recentValue();
    float getFilteredRecent();
    float getNTU(float f);

};

#endif