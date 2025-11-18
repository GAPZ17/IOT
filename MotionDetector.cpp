#include "MotionDetector.h"

MotionDetector::MotionDetector() 
    : pirPin(Config::PIR_PIN),
      motionDetected(false),
      previousState(false),
      lastMotionTime(0) {
}

void MotionDetector::initialize() {
    pinMode(pirPin, INPUT);
    Serial.println("MotionDetector: Initialized successfully");
}

void MotionDetector::updateState() {
    previousState = motionDetected;
    motionDetected = digitalRead(pirPin);
    
    if (motionDetected && !previousState) {
        lastMotionTime = millis();
        Serial.println("MotionDetector: Motion detected");
    }
}

bool MotionDetector::isMotionActive() const {
    return motionDetected;
}

bool MotionDetector::isNewMotion() const {
    return motionDetected && !previousState;
}

unsigned long MotionDetector::getLastMotionTime() const {
    return lastMotionTime;
}