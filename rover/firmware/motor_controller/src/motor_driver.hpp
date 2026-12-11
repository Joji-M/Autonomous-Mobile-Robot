#pragma once

void initMotors();

void setMotorFL(float target_angular_vel, float measured_angular_vel, float dt);
void setMotorFR(float target_angular_vel, float measured_angular_vel, float dt);
void setMotorBL(float target_angular_vel, float measured_angular_vel, float dt);
void setMotorBR(float target_angular_vel, float measured_angular_vel, float dt);
void stopAllMotors();

int get_current_pwm_fl();
int get_current_pwm_fr();
int get_current_pwm_bl();
int get_current_pwm_br();

void set_integrals(int value);
