#ifndef ENVIRONMENTAL_SENSOR_H
#define ENVIRONMENTAL_SENSOR_H

#include <Arduino.h>
#include <DHT.h>
#include "config.h"

class EnvironmentalSensor {
private:
    DHT dhtSensor;
    float temperature;
    float humidity;
    bool isDataValid;
    unsigned long lastReadTime;

    bool validateData(float temp, float hum);

public:
    EnvironmentalSensor();
    void initialize();
    void updateReadings();
    float getTemperature() const;
    float getHumidity() const;
    bool dataIsValid() const;
};

#endif