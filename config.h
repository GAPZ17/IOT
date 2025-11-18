#ifndef CONFIG_H
#define CONFIG_H

#include <DHT.h>  // Incluir la librería DHT

// Pin Configuration
namespace Config {
    const uint8_t DHT_PIN = 2;
    const uint8_t DHT_TYPE = DHT22;  // Ahora DHT22 está definido
    const uint8_t PIR_PIN = 3;
    const uint8_t ULTRASONIC_TRIG_PIN = 4;
    const uint8_t ULTRASONIC_ECHO_PIN = 5;
    const uint8_t SERVO_PIN = 6;
    const uint8_t LED_PIN = 7;
    
    // LCD Configuration
    const uint8_t LCD_ADDRESS = 0x27;
    const uint8_t LCD_COLS = 20;
    const uint8_t LCD_ROWS = 4;
    
    // Timing Configuration
    const unsigned long DOOR_CLOSE_DELAY_MS = 5000;
    const unsigned long SENSOR_UPDATE_INTERVAL_MS = 2000;
    const unsigned long DISPLAY_UPDATE_INTERVAL_MS = 1000;
    
    // System Limits
    const float MIN_TEMPERATURE = -40.0;
    const float MAX_TEMPERATURE = 80.0;
    const float MIN_HUMIDITY = 0.0;
    const float MAX_HUMIDITY = 100.0;
}

#endif