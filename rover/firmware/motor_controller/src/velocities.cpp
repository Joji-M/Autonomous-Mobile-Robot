#include <Arduino.h>
#include <micro_ros_platformio.h>
#include "encoder.hpp"
#include "hardware_pins.hpp"
#include "motor_driver.hpp"
#include "velocities.hpp"

constexpr float TICKS_PER_REV_FL = 1243;
constexpr float TICKS_PER_REV_FR = 1203;
constexpr float TICKS_PER_REV_BL = 1233;
constexpr float TICKS_PER_REV_BR = 1237;

constexpr float WHEEL_DIAMETER_M = .085;
constexpr float TRACK_WIDTH_M = .32;
constexpr float WHEEL_RADIUS_M = WHEEL_DIAMETER_M / 2.0f;

constexpr float SMALLEST_MAX_WHEEL_SPEED_RADIANS = 19.628;
constexpr float MAX_ANGULAR_WHEEL_SPEED = .85 * SMALLEST_MAX_WHEEL_SPEED_RADIANS;


static int32_t previous_FL = 0;
static int32_t previous_FR = 0;
static int32_t previous_BL = 0;
static int32_t previous_BR= 0;

static bool first_control_update = true;
static uint32_t previous_control_time_us = 0;

static WheelVelocities target_velocities = {
    0.0f,
    0.0f,
    0.0f,
    0.0f
};

static WheelVelocities current_velocities = {
    0.0f,
    0.0f,
    0.0f,
    0.0f
};


WheelVelocities getTargetWheelVelocities()
{
    return target_velocities;
}

WheelVelocities getMeasuredWheelVelocities()
{
    return current_velocities;
}

float getFrontRightMeasuredWheelVelocity(){
    return current_velocities.front_right;
}
float getFrontLeftMeasuredWheelVelocity(){
    return current_velocities.front_left;
}
float getBackRightMeasuredWheelVelocity(){
    return current_velocities.back_right;
}
float getBackLeftMeasuredWheelVelocity(){
    return current_velocities.back_left;
}

void setTargetWheelVelocities(int velocity){
    target_velocities.front_left = 0;
    target_velocities.front_right = 0;
    target_velocities.back_left = 0;
    target_velocities.back_right = 0;
}



void calculateTargetWheelVelocities(
    float linear_velocity,
    float angular_velocity
)
{

   //max FL wheel angular vel =  19.628 rad/s
   //max FR wheel angular vel = 20.654 rad/s
   //max BL wheel angular vel = 20.292 rad/s
   //max BR wheel angular vel =  19.701 rad/s
   //max speed = 16.6838

    const float left_linear_velocity = linear_velocity - angular_velocity * TRACK_WIDTH_M / 2.0f;

    const float right_linear_velocity = linear_velocity + angular_velocity * TRACK_WIDTH_M / 2.0f;

    float left_angular_velocity = left_linear_velocity / WHEEL_RADIUS_M;

    float right_angular_velocity = right_linear_velocity / WHEEL_RADIUS_M;

    //here set limmits. Should also be limited in ROS. 

    if(left_angular_velocity > MAX_ANGULAR_WHEEL_SPEED || right_angular_velocity > MAX_ANGULAR_WHEEL_SPEED){
        if(left_angular_velocity > right_angular_velocity){
            float ratio = left_angular_velocity / right_angular_velocity;
            left_angular_velocity = MAX_ANGULAR_WHEEL_SPEED;
            right_angular_velocity = (MAX_ANGULAR_WHEEL_SPEED / ratio);

        }
        else{
            float ratio = right_angular_velocity / left_angular_velocity;
            right_angular_velocity = MAX_ANGULAR_WHEEL_SPEED;
            left_angular_velocity = (MAX_ANGULAR_WHEEL_SPEED / ratio);
        }


    }

    
    target_velocities.front_left = left_angular_velocity;
    target_velocities.back_left = left_angular_velocity;

    target_velocities.front_right= right_angular_velocity;
    target_velocities.back_right = right_angular_velocity;

}





bool updateMeasuredWheelVelocities(float &dt)
{
    const uint32_t now_us = micros();

    int32_t current_fl;
    int32_t current_fr;
    int32_t current_bl;
    int32_t current_br;

    getEncoderCounts(
        current_fl,
        current_fr,
        current_bl,
        current_br
    );

    if (first_control_update)
    {
        previous_control_time_us = now_us;

        previous_FL = current_fl;
        previous_FR = current_fr;
        previous_BL = current_bl;
        previous_BR = current_br;

        first_control_update = false;
        return false;
    }

    const uint32_t elapsed_us =
        now_us - previous_control_time_us;

    if (elapsed_us == 0 || elapsed_us > 100000)
    {
        previous_control_time_us = now_us;

        previous_FL = current_fl;
        previous_FR = current_fr;
        previous_BL = current_bl;
        previous_BR = current_br;

        return false;
    }

    dt = static_cast<float>(elapsed_us) / 1000000.0f;
    //temporary taken off but, fr,and br should be negative
    const int32_t delta_fl = current_fl - previous_FL;
    const int32_t delta_fr = -(current_fr - previous_FR);
    const int32_t delta_bl = current_bl - previous_BL;
    const int32_t delta_br = -(current_br - previous_BR);

    //current velocities is in radians / second. 
    current_velocities.front_left =
        (static_cast<float>(delta_fl) /  TICKS_PER_REV_FL) * TWO_PI  / dt;

    current_velocities.front_right =
        (static_cast<float>(delta_fr) / TICKS_PER_REV_FR) * TWO_PI  / dt;

    current_velocities.back_left =
        (static_cast<float>(delta_bl) / TICKS_PER_REV_BL) * TWO_PI  / dt;

    current_velocities.back_right =
        (static_cast<float>(delta_br) / TICKS_PER_REV_BR) * TWO_PI  / dt;

    previous_FL = current_fl;
    previous_FR = current_fr;
    previous_BL = current_bl;
    previous_BR = current_br;

    previous_control_time_us = now_us;
    return true;
}



void setMotors(float dt){
    setMotorFL(target_velocities.front_left, current_velocities.front_left, dt);
    setMotorFR(target_velocities.front_right, current_velocities.front_right, dt);
    setMotorBL(target_velocities.back_left, current_velocities.back_left, dt);
    setMotorBR(target_velocities.back_right, current_velocities.back_right, dt);

}