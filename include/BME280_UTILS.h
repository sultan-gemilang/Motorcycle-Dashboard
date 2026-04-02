#ifndef BME280UTILS_H
#define BME280UTILS_H

struct BME280_UTILS
{
    float temperature;
    float pressure;
    float humidity;
};

BME280_UTILS readBME280Data(char address);
void setupBME280(char address);

#endif // BME280UTILS_H