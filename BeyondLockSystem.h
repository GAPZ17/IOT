#ifndef BEYOND_LOCK_SYSTEM_H
#define BEYOND_LOCK_SYSTEM_H

#include <Arduino.h>
#include "EnvironmentalSensor.h"
#include "MotionDetector.h"
#include "DoorController.h"
#include "LightingController.h"
#include "DisplayManager.h"

class BeyondLockSystem {
private:
    EnvironmentalSensor environmentalSensor;
    MotionDetector motionDetector;
    DoorController doorController;
    LightingController lightingController;
    DisplayManager displayManager;

    unsigned long lastSensorUpdateTime;

    void printDeveloperInfo();
    void updateSensors();
    void processAutomation();

public:
    BeyondLockSystem();
    void initialize();
    void run();
};

#endif