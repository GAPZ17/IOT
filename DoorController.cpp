#include "DoorController.h"

DoorController::DoorController() 
    : trigPin(Config::ULTRASONIC_TRIG_PIN),
      echoPin(Config::ULTRASONIC_ECHO_PIN),
      isOpen(false),
      doorOpenTime(0) {
}

void DoorController::initialize() {
    doorServo.attach(Config::SERVO_PIN);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    closeDoor();
    Serial.println("DoorController: Servo initialized on pin 6");
}

void DoorController::openDoor() {
    if (!isOpen) {
        doorServo.write(90);  // 90 grados para abierto
        isOpen = true;
        doorOpenTime = millis();
        Serial.println("DoorController: Door OPENED (90°)");
    }
}

void DoorController::closeDoor() {
    if (isOpen) {
        doorServo.write(0);   // 0 grados para cerrado
        isOpen = false;
        doorOpenTime = 0;
        Serial.println("DoorController: Door CLOSED (0°)");
    }
}

bool DoorController::shouldCloseDoor() const {
    bool shouldClose = isOpen && (millis() - doorOpenTime > Config::DOOR_CLOSE_DELAY_MS);
    if (shouldClose) {
        Serial.println("DoorController: Auto-closing door after delay");
    }
    return shouldClose;
}

bool DoorController::doorIsOpen() const {
    return isOpen;
}

float DoorController::getDistance() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    
    long duration = pulseIn(echoPin, HIGH);
    float distance = (duration > 0) ? (duration * 0.034 / 2) : -1.0;
    
    Serial.print("DoorController: Distance measured: ");
    Serial.print(distance);
    Serial.println(" cm");
    
    return distance;
}