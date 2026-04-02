#include "M10GPS_UTILS.h"
#include <Wire.h>
#include <Arduino.h>
#include <TinyGPS++.h>

float speedKmh;
float headingDeg;
float altitudeM;
float latitude;
float longitude;
int numSatellites;

// Create a TinyGPS++ object to parse GPS data
TinyGPSPlus gps;

// Use a hardware serial port for GPS communication
HardwareSerial gpsSerial(2); // Use UART2 for GPS communication

void setupM10GPS(int baudRate, uint8_t rxPin, uint8_t txPin) {
    Serial.begin(baudRate);
    
    // Initialize the GPS serial communication
    Serial.println("Initializing M10 GPS...");
    gpsSerial.begin(baudRate, SERIAL_8N1, rxPin, txPin);

    // Wait for GPS lock
    Serial.println("GPS Initializing. Waiting for satellite lock...");
}

M10GPS_UTILS readM10GPSData(int baudRate) {
    while (gpsSerial.available() > 0) {
        gps.encode(gpsSerial.read());
    }

    speedKmh = gps.speed.kmph();
    headingDeg = gps.course.deg();
    altitudeM = gps.altitude.meters();
    latitude = gps.location.lat();
    longitude = gps.location.lng();
    numSatellites = gps.satellites.value();

    return {speedKmh, headingDeg, altitudeM, latitude, longitude, numSatellites};
}