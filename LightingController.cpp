#include "LightingController.h"

LightingController::LightingController() 
    : ledPin(Config::LED_PIN),
      isLightOn(false) {
}

void LightingController::initialize() {
    pinMode(ledPin, OUTPUT);
    turnOff();
    Serial.println("LightingController: Initialized successfully");
}

void LightingController::turnOn() {
    if (!isLightOn) {
        digitalWrite(ledPin, HIGH);
        isLightOn = true;
        Serial.println("LightingController: Light turned ON");
    }
}

void LightingController::turnOff() {
    if (isLightOn) {
        digitalWrite(ledPin, LOW);
        isLightOn = false;
        Serial.println("LightingController: Light turned OFF");
    }
}

bool LightingController::lightIsOn() const {
    return isLightOn;
}