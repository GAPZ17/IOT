#ifndef MOTION_DETECTOR_H
#define MOTION_DETECTOR_H

#include <Arduino.h>
#include "config.h"

class MotionDetector {
private:
    uint8_t pirPin;
    bool motionDetected;
    bool previousState;
    unsigned long lastMotionTime;

public:
    MotionDetector();
    void initialize();
    void updateState();
    bool isMotionActive() const;
    bool isNewMotion() const;
    unsigned long getLastMotionTime() const;
};

#endif