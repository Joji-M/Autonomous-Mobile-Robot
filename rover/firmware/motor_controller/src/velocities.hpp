#pragma once
#include <Arduino.h>
#include <stdint.h>
#include <rcl/rcl.h>

struct WheelVelocities
{
    float front_left;
    float front_right;
    float back_left;
    float back_right;
};





bool updateMeasuredWheelVelocities(float &dt);
WheelVelocities getTargetWheelVelocities();


void calculateTargetWheelVelocities(
    float linear_velocity,
    float angular_velocity
);
WheelVelocities getMeasuredWheelVelocities();

float getFrontRightMeasuredWheelVelocity();
float getFrontLeftMeasuredWheelVelocity();
float getBackRightMeasuredWheelVelocity();
float getBackLeftMeasuredWheelVelocity();


void setMotors(float dt);

void setTargetWheelVelocities(int velocity);