#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include "BMI160_UTILS.h"
#include "BME280_UTILS.h"
#include "M10GPS_UTILS.h"

// --- Pins ---
const uint8_t sdaPin = 11; // SDA pin for I2C communication
const uint8_t sclPin = 10; // SCL pin for I2C communication

// --- GPS Constants ---
const int GPS_BAUD_RATE = 115200; // Baud rate for GPS communication
const uint8_t txPin = 43; // TX pin for serial communication
const uint8_t rxPin = 44; // RX pin for serial communication

// --- Sensor Address and Registers ---
const uint8_t BMI160_ADDR = 0x68; // I2C address of the BMI160
const uint8_t BME280_ADDR = 0x76; // I2C address of the BME280

// --- Manual Calibration Offsets ---
// These values can be adjusted based on your specific sensor and environment
const float rollOffset = -5.64;  
const float pitchOffset = 3.01;

void setup() {
  // put your setup code here, to run once:
  // Set up I2C communication
  delay(10000); // Give yourself 10 seconds to open the Serial Monitor after reset
  
  Serial.begin(115200);
  Wire.begin(sdaPin, sclPin);
  Serial.println("I2C communication initialized.");

  setupM10GPS(GPS_BAUD_RATE, rxPin, txPin);
  Serial.println("M10 GPS initialized.");
  
  setupBME280(BME280_ADDR);
  Serial.println("BME280 sensor initialized.");

  setupBMI160(BMI160_ADDR);
  Serial.println("BMI160 sensor initialized.");
}

void loop() {
  // put your main code here, to run repeatedly:
  BMI160_UTILS sensorData = readBMI160Data(BMI160_ADDR, rollOffset, pitchOffset);
  BME280_UTILS envData = readBME280Data(BME280_ADDR);
  M10GPS_UTILS gpsData = readM10GPSData(GPS_BAUD_RATE);

  Serial.print("Roll: ");
  Serial.print(sensorData.roll);
  Serial.print(" | Pitch: ");
  Serial.print(sensorData.pitch);
  Serial.print(" | AccelX: ");
  Serial.print(sensorData.aX_g);
  Serial.print(" | AccelY: ");
  Serial.print(sensorData.aY_g);
  Serial.print(" | AccelZ: ");
  Serial.print(sensorData.aZ_g);
  Serial.print(" | Temperature: ");
  Serial.print(envData.temperature);
  Serial.print(" °C | Pressure: ");
  Serial.print(envData.pressure);
  Serial.print(" hPa | Altitude: ");
  Serial.print((44330. * (1.0 - pow((envData.pressure) / 1013.25, 0.1902)))); // Using pressure to estimate altitude in meters
  Serial.print(" m | Humidity: ");
  Serial.print(envData.humidity);
  Serial.println(" %");

  Serial.print("Speed: ");
  Serial.print(gpsData.speedKmh < 3 ? 0 : gpsData.speedKmh); // Set speed to 0 if it's less than 3 km/h to avoid noise
  Serial.print(" km/h | Heading: ");
  Serial.print(gpsData.headingDeg);
  Serial.print(" ° | Altitude: ");
  Serial.print(gpsData.altitudeM);
  Serial.print(" m | Latitude: ");
  Serial.print(gpsData.latitude, 6); // Print with 6 decimal places for precision
  Serial.print(" | Longitude: ");
  Serial.print(gpsData.longitude, 6); // Print with 6 decimal places for precision
  Serial.print(" | Satellites: ");
  Serial.print(gpsData.numSatellites);
  Serial.println();
  Serial.println("------------------------------------------------");
  delay(100); // Adjust the delay as needed for your application
}