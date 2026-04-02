#include "BME280_UTILS.h"
#include "Adafruit_BME280.h"

#include <Wire.h>
#include <Arduino.h>

Adafruit_BME280 bme;

void setupBME280(char address) {
    // Initialize the BME280 sensor here
    // You can use the Adafruit_BME280 library for easier setup and data reading
    if (!bme.begin(address)) {
        Serial.println("Could not find a valid BME280 sensor, check wiring!");
        while (1);
    }
}

BME280_UTILS readBME280Data(char address) {
    float temperature = bme.readTemperature();
    float pressure = bme.readPressure() / 100.0F; // Convert to hPa
    float humidity = bme.readHumidity();

    return {temperature, pressure, humidity};
}