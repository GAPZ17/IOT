#include "EnvironmentalSensor.h"

EnvironmentalSensor::EnvironmentalSensor() 
    : dhtSensor(Config::DHT_PIN, Config::DHT_TYPE), 
      temperature(0.0), 
      humidity(0.0), 
      isDataValid(false),
      lastReadTime(0) {
}

void EnvironmentalSensor::initialize() {
    dhtSensor.begin();
    Serial.println("EnvironmentalSensor: Initialized successfully");
}

bool EnvironmentalSensor::validateData(float temp, float hum) {
    return (!isnan(temp) && !isnan(hum) &&
            temp >= Config::MIN_TEMPERATURE && temp <= Config::MAX_TEMPERATURE &&
            hum >= Config::MIN_HUMIDITY && hum <= Config::MAX_HUMIDITY);
}

void EnvironmentalSensor::updateReadings() {
    if (millis() - lastReadTime >= Config::SENSOR_UPDATE_INTERVAL_MS) {
        float newTemp = dhtSensor.readTemperature();
        float newHum = dhtSensor.readHumidity();
        
        if (validateData(newTemp, newHum)) {
            temperature = newTemp;
            humidity = newHum;
            isDataValid = true;
            Serial.print("EnvironmentalSensor: Temp=");
            Serial.print(temperature);
            Serial.print("C, Hum=");
            Serial.print(humidity);
            Serial.println("%");
        } else {
            isDataValid = false;
            Serial.println("EnvironmentalSensor: Invalid data received");
        }
        
        lastReadTime = millis();
    }
}

float EnvironmentalSensor::getTemperature() const {
    return temperature;
}

float EnvironmentalSensor::getHumidity() const {
    return humidity;
}

bool EnvironmentalSensor::dataIsValid() const {
    return isDataValid;
}