#include "BeyondLockSystem.h"

BeyondLockSystem::BeyondLockSystem() 
    : lastSensorUpdateTime(0) {
}

void BeyondLockSystem::printDeveloperInfo() {
    Serial.println();
    Serial.println("================================================");
    Serial.println("=== VIVINT, INC. ===");
    Serial.println("BeyondLock Smart Device - Dual Partner Line");
    Serial.println("Developer: Pardo Zapata Gustavo Adolfo");
    Serial.println("Team Member - Vivint Development Team");
    Serial.println("System Version: 1.0.0");
    Serial.println("================================================");
    Serial.println();
}

void BeyondLockSystem::initialize() {
    Serial.begin(9600);
    delay(2000);  // Esperar para que el Serial esté listo
    
    printDeveloperInfo();
    
    environmentalSensor.initialize();
    motionDetector.initialize();
    doorController.initialize();
    lightingController.initialize();
    displayManager.initialize();
    
    Serial.println("BeyondLockSystem: Fully initialized and ready");
    Serial.println("All components: EnvironmentalSensor, MotionDetector, DoorController, LightingController, DisplayManager");
    Serial.println("----------------------------------------");
}

void BeyondLockSystem::updateSensors() {
    environmentalSensor.updateReadings();
    motionDetector.updateState();
    
    // Debug de movimiento
    if (motionDetector.isNewMotion()) {
        Serial.println("BeyondLockSystem: NEW MOTION DETECTED!");
    }
}

void BeyondLockSystem::processAutomation() {
    // Motion-based automation
    if (motionDetector.isMotionActive()) {
        Serial.println("BeyondLockSystem: Motion active - opening door and turning light ON");
        doorController.openDoor();
        lightingController.turnOn();
    } else {
        lightingController.turnOff();
    }
    
    // Auto-close door after delay
    if (doorController.shouldCloseDoor()) {
        doorController.closeDoor();
    }
}

void BeyondLockSystem::run() {
    updateSensors();
    processAutomation();
    
    displayManager.updateDisplay(
        environmentalSensor.getTemperature(),
        environmentalSensor.getHumidity(),
        motionDetector.isMotionActive(),
        doorController.doorIsOpen(),
        lightingController.lightIsOn()
    );
    
    delay(100);
}