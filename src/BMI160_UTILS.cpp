#include "BMI160_UTILS.h"
#include <Wire.h>
#include <Arduino.h>

#define GRAVITY 9.81
#define ACCEL_SCALE 16384.0 // Assuming the accelerometer is set to ±2g
#define GYRO_SCALE 131.0   // Assuming the gyroscope is set to ±250°/s
#define ALPHA 0.90 // Complementary filter constant

unsigned long lastTime = 0;
float roll = 0.0;
float pitch = 0.0;

void setupBMI160(char address) {
    // Initialize the BMI160 sensor here
     // Turn on the sensor, set the necessary registers, etc.
    Wire.beginTransmission(address);
    Wire.write(0x7E); // Power mode register
    Wire.write(0x11); // AccellNormal mode
    Wire.endTransmission();
    delay(100); // Wait for the sensor to stabilize

    Wire.beginTransmission(address);
    Wire.write(0x7E);
    Wire.write(0x15); // GyroNormal mode
    Wire.endTransmission();
    delay(100); // Wait for the sensor to stabilize

    lastTime = millis();
}

BMI160_UTILS readBMI160Data(char address, float rollOffset, float pitchOffset) {
    int16_t ax=0, ay=0, az=0, gx=0, gy=0, gz=0; // Sensor data variables
    
    // Read raw data from the BMI160 sensor here
    Wire.beginTransmission(address);
    Wire.write(0x0C); // Starting register for accelerometer data
    Wire.endTransmission(false);

    uint8_t bytesReceived = Wire.requestFrom(address, 12); // Request 12 bytes for gx, gy, gz, ax, ay, az

    if (bytesReceived == 12){
        uint8_t buffer[12];
        for(int i = 0; i < 12; i++) {
            buffer[i] = Wire.read();
        }
        gx = (buffer[1] << 8) | buffer[0];
        gy = (buffer[3] << 8) | buffer[2];
        gz = (buffer[5] << 8) | buffer[4];
        ax = (buffer[7] << 8) | buffer[6];
        ay = (buffer[9] << 8) | buffer[8];
        az = (buffer[11] << 8) | buffer[10];
    } else {
        // Handle error: sensor not responding or disconnected
        Serial.println("I2C Error: Sensor disconnected!");
        delay(500);
        return {0, 0, 0, 0, 0}; // Return default values on error
    }

    // Convert raw data to physical units (g for acceleration, °/s for gyroscope)
    float ax_g = ax / ACCEL_SCALE;
    float ay_g = ay / ACCEL_SCALE;
    float az_g = az / ACCEL_SCALE;

    float gx_dps = gx / GYRO_SCALE;
    float gy_dps = gy / GYRO_SCALE;
    float gz_dps = gz / GYRO_SCALE;

    unsigned long currentTime = millis();
    float dt = (currentTime - lastTime) / 1000.0;
    lastTime = currentTime;

    if (az_g == 0 && ay_g == 0) az_g = 0.0001; // Prevent division by zero

    float rollAccel = atan2(ay_g, az_g) * 180.0 / PI;
    float pitchAccel = atan2(-ax_g, sqrt(ay_g * ay_g + az_g * az_g)) * 180.0 / PI;

    if (abs(rollAccel - roll) > 180) roll = rollAccel; 
    if (abs(pitchAccel - pitch) > 180) pitch = pitchAccel;

    roll = ALPHA * (roll + gx_dps * dt) + (1.0 - ALPHA) * rollAccel;
    pitch = ALPHA * (pitch + gy_dps * dt) + (1.0 - ALPHA) * pitchAccel;

    float finalRoll = roll - rollOffset;
    float finalPitch = pitch - pitchOffset;

    return {finalRoll, finalPitch, ax_g, ay_g, az_g};
}