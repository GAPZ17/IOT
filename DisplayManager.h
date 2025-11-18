#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"

class DisplayManager {
private:
    LiquidCrystal_I2C lcd;
    unsigned long lastUpdateTime;

    void showWelcomeMessage();
    void showSystemData(float temperature, float humidity, bool motion, bool doorOpen, bool lightOn);

public:
    DisplayManager();
    void initialize();
    void updateDisplay(float temperature, float humidity, bool motion, bool doorOpen, bool lightOn);
};

#endif