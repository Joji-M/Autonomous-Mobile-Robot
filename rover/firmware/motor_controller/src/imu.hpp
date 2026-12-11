#pragma once
#include <math.h>

struct IMUdata
{
    float ax;
    float ay;
    float az;

    float gx;
    float gy;
    float gz;
};


void initImu();
bool updateImuData();

IMUdata calibratedImuData();







