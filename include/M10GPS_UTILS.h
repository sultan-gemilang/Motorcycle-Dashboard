#ifndef M10GPS_UTILS_H
#define M10GPS_UTILS_H
#include <cstdint>

struct M10GPS_UTILS
{
    float speedKmh;
    float headingDeg;
    float altitudeM;
    float latitude;
    float longitude;
    int numSatellites;
};

M10GPS_UTILS readM10GPSData(int baudRate);
void setupM10GPS(int baudRate, uint8_t rxPin, uint8_t txPin);

#endif // M10GPS_UTILS_H