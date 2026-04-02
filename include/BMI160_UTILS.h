#ifndef BMI160UTILS_H
#define BMI160UTILS_H

struct BMI160_UTILS
{
    float roll;
    float pitch;
    float aX_g;
    float aY_g;
    float aZ_g;
};

BMI160_UTILS readBMI160Data(char address, float rollOffset, float pitchOffset);
void setupBMI160(char address);
#endif