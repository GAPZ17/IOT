#include "DisplayManager.h"

DisplayManager::DisplayManager() 
    : lcd(Config::LCD_ADDRESS, Config::LCD_COLS, Config::LCD_ROWS),
      lastUpdateTime(0) {
}

void DisplayManager::initialize() {
    lcd.init();
    lcd.backlight();
    lcd.clear();
    
    // Test del LCD
    lcd.setCursor(0, 0);
    lcd.print("LCD Test - Vivint");
    lcd.setCursor(0, 1);
    lcd.print("Address: 0x27");
    lcd.setCursor(0, 2);
    lcd.print("Rows: 4 Cols: 20");
    lcd.setCursor(0, 3);
    lcd.print("Initializing...");
    
    Serial.println("DisplayManager: LCD initialized at address 0x27");
    Serial.println("DisplayManager: Testing LCD...");
    
    delay(2000);
    showWelcomeMessage();
}

void DisplayManager::showWelcomeMessage() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("=== VIVINT INC. ===");
    lcd.setCursor(0, 1);
    lcd.print("  BeyondLock Pro");
    lcd.setCursor(0, 2);
    lcd.print("Dual Partner Line");
    lcd.setCursor(0, 3);
    lcd.print("  Smart Home 2024");
    
    Serial.println("DisplayManager: Welcome message displayed");
    delay(3000);
}

void DisplayManager::showSystemData(float temperature, float humidity, bool motion, bool doorOpen, bool lightOn) {
    lcd.clear();
    
    // Line 1: Environmental Data
    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(temperature, 1);
    lcd.print("C  H:");
    lcd.print(humidity, 1);
    lcd.print("%");
    
    // Line 2: Motion Status
    lcd.setCursor(0, 1);
    lcd.print("Motion:");
    if (motion) {
        lcd.print(" DETECTED  ");
    } else {
        lcd.print(" NONE      ");
    }
    
    // Line 3: Door and Light Status
    lcd.setCursor(0, 2);
    lcd.print("Door:");
    lcd.print(doorOpen ? "OPEN " : "CLOSED");
    lcd.print(" Light:");
    lcd.print(lightOn ? "ON" : "OFF");
    
    // Line 4: System Status
    lcd.setCursor(0, 3);
    lcd.print("Vivint Smart Home");
}

void DisplayManager::updateDisplay(float temperature, float humidity, bool motion, bool doorOpen, bool lightOn) {
    if (millis() - lastUpdateTime >= Config::DISPLAY_UPDATE_INTERVAL_MS) {
        showSystemData(temperature, humidity, motion, doorOpen, lightOn);
        lastUpdateTime = millis();
        
        // Debug en consola
        Serial.print("DisplayManager: Updated - ");
        Serial.print("T:");
        Serial.print(temperature);
        Serial.print("C H:");
        Serial.print(humidity);
        Serial.print("% Motion:");
        Serial.print(motion);
        Serial.print(" Door:");
        Serial.print(doorOpen ? "OPEN" : "CLOSED");
        Serial.print(" Light:");
        Serial.println(lightOn ? "ON" : "OFF");
    }
}