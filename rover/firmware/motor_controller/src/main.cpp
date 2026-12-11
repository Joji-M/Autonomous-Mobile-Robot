#include <Arduino.h>
#include "motor_driver.hpp"
#include "microros_interface.hpp"
#include "encoder.hpp"
#include "imu.hpp"


static bool micro_ros_ready = false;


void setup()
{
  
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  initMotors();
  stopAllMotors();

  initializeEncoders();

  initImu();
  initializeEncoders();
  
  micro_ros_ready = initMicroROS();

  if(!micro_ros_ready){
    stopAllMotors();
    while (true)
    {

    }
  }
  /*
  micro_ros_ready = initMicroROS();
  if(!micro_ros_ready){
    stopAllMotors();
    while (true)
    {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(200);
        digitalWrite(LED_BUILTIN, LOW);
        delay(200);
    }
  };
  initializeEncoders();
  initMotors();
  initImu();

  */
}

void loop()
{

  if(micro_ros_ready)
  {
    spinMicroROS();
    //updatePwmTest();
    //updateKpTest();
  }
  else{
    stopAllMotors();
    delay(100);
  }

}

