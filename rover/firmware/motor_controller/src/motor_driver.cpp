#include <Arduino.h>
#include <cmath>
#include "hardware_pins.hpp"
#include "motor_driver.hpp"
#include "velocities.hpp"

#define LED_PIN 2


volatile double received_vel = 0;
volatile double received_angle = 0;


void initMotors()
{
pinMode(RoverPins::PWMB_BL, OUTPUT);
pinMode(RoverPins::AIN1_BL, OUTPUT);
pinMode(RoverPins::AIN2_BL, OUTPUT);

pinMode(RoverPins::STBY_pin, OUTPUT);

pinMode(RoverPins::PWMB_FL, OUTPUT);
pinMode(RoverPins::AIN1_FL, OUTPUT);
pinMode(RoverPins::AIN2_FL, OUTPUT);


pinMode(RoverPins::PWMA_BR, OUTPUT);
pinMode(RoverPins::AIN1_BR, OUTPUT);
pinMode(RoverPins::AIN2_BR, OUTPUT);


pinMode(RoverPins::PWMA_FR, OUTPUT);
pinMode(RoverPins::AIN1_FR, OUTPUT);
pinMode(RoverPins::AIN2_FR, OUTPUT);


digitalWrite(RoverPins::STBY_pin, HIGH);


//Serial.print("set up");

}


constexpr float TARGET_ZERO_THRESHOLD = .001;
constexpr float VELOCITY_STOPPED_THRESHOLD = .05;
constexpr int STATIC_FS_PWM = 35;

constexpr float kv_FL = 12.407;
constexpr float kv_FR = 12.180;
constexpr float kv_BL = 11.655;
constexpr float kv_BR = 12.453;



constexpr float ki = 0.0;
constexpr float kp = 0;

constexpr float MAX_INTEGRAL_PWM = 50.0f;


bool dead_stopped_fl = true;
bool dead_stopped_fr = true;
bool dead_stopped_bl = true;
bool dead_stopped_br = true;

float integral_fl = 0;
float integral_fr = 0;
float integral_bl = 0;
float integral_br = 0;

static int current_pwm_fl = 0;
static int current_pwm_fr = 0;
static int current_pwm_bl = 0;
static int current_pwm_br = 0;

int get_current_pwm_fl(){
    return current_pwm_fl;
}
int get_current_pwm_fr(){
    return current_pwm_fr;
}

int get_current_pwm_bl(){
    return current_pwm_bl;
}

int get_current_pwm_br(){
    return current_pwm_br;
}

void set_integrals(int value){
    float integral_fl = 0;
    float integral_fr = 0;
    float integral_bl = 0;
    float integral_br = 0;
}



void motorController_Vel_to_PWM(int pwm_pin, float target_angular_vel, float measured_angular_vel,  bool &dead_stopped, float &integral, float kv, float dt, int &current_pwm){

    float target_speed = fabs(target_angular_vel);
    float measured_speed = fabs(measured_angular_vel);
    float error = target_speed - measured_speed;

    const bool target_is_zero = target_speed < TARGET_ZERO_THRESHOLD;

    const bool wheel_is_stopped = measured_speed < VELOCITY_STOPPED_THRESHOLD;

    //Rover/wheel has fuly stopped

    if (target_is_zero)
    {
        analogWrite(pwm_pin, 0);
        integral = 0.0f;
        current_pwm = 0;

        if (wheel_is_stopped)
        {
            dead_stopped = true;
        }

        return;
    }

    //trying to start from rest
    if(dead_stopped &&  !target_is_zero){
        if(!wheel_is_stopped)
        {
            dead_stopped = false;
        }
        else{
            analogWrite(pwm_pin, STATIC_FS_PWM);
            current_pwm = STATIC_FS_PWM;
            return;

        }
        
    }

    float feedforward_pwm = kv * target_speed;

    float proportional_pwm = kp * error;

    // Calculate output using current integral
    float integral_pwm = ki * integral;

    float unsaturated_pwm =
        feedforward_pwm
        + proportional_pwm
        + integral_pwm;

    // Should integration be frozen?
    bool pushing_further_high = unsaturated_pwm >= 255.0f && error > 0.0f;

    bool pushing_further_low = unsaturated_pwm <= 0.0f && error < 0.0f;

    // Only integrate if it won't worsen saturation
    if (!pushing_further_high && !pushing_further_low)
    {
        integral += error * dt;
    }

    // Recalculate using updated integral
    integral_pwm = ki * integral;

    float pwm = feedforward_pwm + proportional_pwm + integral_pwm;

    current_pwm = pwm;
  
    pwm = constrain(pwm, 0, 255);
    
    analogWrite(pwm_pin, static_cast<int>(pwm));

}

void setMotorDirectionHelper(float target_angular_vel, int pin1, int pin2){
    if(target_angular_vel < 0)
    {
        digitalWrite(pin1, LOW);
        digitalWrite(pin2, HIGH);
     

    }
    else if(target_angular_vel > 0)
    {
        digitalWrite(pin1, HIGH);
        digitalWrite(pin2, LOW);

    }
    else{
        digitalWrite(pin1, LOW);
        digitalWrite(pin2, LOW);
    }

}

void setMotorFL(float target_angular_vel, float measured_angular_vel, float dt)
{
    //bool negative = false;
    setMotorDirectionHelper(target_angular_vel,RoverPins::AIN1_FL, RoverPins::AIN2_FL);
    motorController_Vel_to_PWM(RoverPins::PWMB_FL, target_angular_vel, measured_angular_vel, dead_stopped_fl, integral_fl, kv_FL, dt, current_pwm_fl);

}

void setMotorBL(float target_angular_vel, float measured_angular_vel, float dt)
{
    setMotorDirectionHelper(target_angular_vel, RoverPins::AIN1_BL, RoverPins::AIN2_BL);
  
    motorController_Vel_to_PWM(RoverPins::PWMB_BL, target_angular_vel, measured_angular_vel, dead_stopped_bl, integral_bl, kv_BL, dt, current_pwm_bl);
}


void setMotorBR(float target_angular_vel, float measured_angular_vel, float dt)
{

    setMotorDirectionHelper(target_angular_vel, RoverPins::AIN1_BR, RoverPins::AIN2_BR);

    motorController_Vel_to_PWM(RoverPins::PWMA_BR, target_angular_vel, measured_angular_vel, dead_stopped_br, integral_br, kv_BR, dt, current_pwm_br);
}


void setMotorFR(float target_angular_vel, float measured_angular_vel, float dt)
{
    setMotorDirectionHelper(target_angular_vel, RoverPins::AIN1_FR, RoverPins::AIN2_FR);

    motorController_Vel_to_PWM(RoverPins::PWMA_FR, target_angular_vel, measured_angular_vel, dead_stopped_fr, integral_fr, kv_FR, dt, current_pwm_fr);
}


void stopAllMotors()
{
  digitalWrite(RoverPins::AIN1_BL, LOW);
  digitalWrite(RoverPins::AIN2_BL, LOW);
  digitalWrite(RoverPins::AIN1_FL, LOW);
  digitalWrite(RoverPins::AIN2_FL, LOW);
  digitalWrite(RoverPins::AIN1_BR, LOW);
  digitalWrite(RoverPins::AIN2_BR, LOW);
  digitalWrite(RoverPins::AIN1_FR, LOW);
  digitalWrite(RoverPins::AIN2_FR, LOW);

  analogWrite(RoverPins::PWMB_BL, 0);
  analogWrite(RoverPins::PWMB_FL, 0);
  analogWrite(RoverPins::PWMA_BR, 0);
  analogWrite(RoverPins::PWMA_FR, 0);
}

