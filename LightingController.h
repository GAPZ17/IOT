#ifndef LIGHTING_CONTROLLER_H
#define LIGHTING_CONTROLLER_H

#include <Arduino.h>
#include "config.h"

class LightingController {
private:
    uint8_t ledPin;
    bool isLightOn;

public:
    LightingController();
    void initialize();
    void turnOn();
    void turnOff();
    bool lightIsOn() const;
};

#endif