#ifndef SENSOR_READER_H
#define SENSOR_READER_H

class SensorReader {
private:
    int _pin;
    float _recentValue;

public:
    SensorReader(int p, int windowSize = 10);

    void begin();
    float read();
    float recentValue();
    float getNTU(float f);

};

#endif