#ifndef DOOR_CONTROLLER_H
#define DOOR_CONTROLLER_H

#include <Arduino.h>
#include <Servo.h>
#include "config.h"

class DoorController {
private:
    Servo doorServo;
    uint8_t trigPin;
    uint8_t echoPin;
    bool isOpen;
    unsigned long doorOpenTime;

public:
    DoorController();
    void initialize();
    void openDoor();
    void closeDoor();
    bool shouldCloseDoor() const;
    bool doorIsOpen() const;
    float getDistance();
};

#endif