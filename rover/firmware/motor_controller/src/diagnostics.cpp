/*

#include <Arduino.h>
#include <micro_ros_platformio.h>

#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rover_interfaces/msg/callback_timing.h>
#include <sensor_msgs/msg/imu.h>
#include <rosidl_runtime_c/string_functions.h>
#include <rclc/executor.h>

static rcl_timer_t timing_diagnostics_timer;
static rcl_publisher_t diagnostics_publisher;
static rover_interfaces__msg__CallbackTiming diagnostic_msg;


//testing bottlneck error
static uint32_t max_imu_callback_us = 0;
static uint32_t max_control_callback_us = 0;
static uint32_t max_encoder_callback_us = 0;
static uint32_t max_wheel_state_callback_us = 0;
static uint32_t max_spin_us = 0;



bool initDiagnostic(){
    if(!rover_interfaces__msg__CallbackTiming__init(&diagnostic_msg))
    {
        return false;
    }
}
void fatalBlink(uint8_t count)
{
    pinMode(LED_BUILTIN, OUTPUT);

    while (true)
    {
        for (uint8_t i = 0; i < count; ++i)
        {
            digitalWrite(LED_BUILTIN, HIGH);
            delay(150);

            digitalWrite(LED_BUILTIN, LOW);
            delay(150);
        }

        delay(1000);
    }
}


bool diagnostics_function_for_initMicroros(rcl_ret_t &ret, rcl_node_t &node, rclc_support_t &support, rclc_executor_t &executor){

    digitalWrite(LED_BUILTIN, HIGH);
    ret = rclc_publisher_init_best_effort(
        &diagnostics_publisher,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(
            rover_interfaces,
            msg,
            CallbackTiming
        ),
        "/callback_timing"
        
    );

    digitalWrite(LED_BUILTIN, LOW);

    if(ret != RCL_RET_OK){
        fatalBlink(2);
        return false;
    }
    
    digitalWrite(LED_BUILTIN, LOW);
    ret = rclc_timer_init_default(
        &timing_diagnostics_timer,
        &support,
        RCL_MS_TO_NS(1000),
        timingDiagnosticsCallback
    );
    digitalWrite(LED_BUILTIN, HIGH);
    if(ret != RCL_RET_OK){
        fatalBlink(4);
        return false;
    }

    ret = rclc_executor_add_timer(
        &executor,
        &timing_diagnostics_timer
    );
    
    if(ret != RCL_RET_OK){
        return false;
    }




}



void timingDiagnosticsCallback(
    rcl_timer_t* timer,
    int64_t last_call_time)
{
    (void)last_call_time;

    if (timer == nullptr) {
        return;
    }

    diagnostic_msg.imu_max_us =
        max_imu_callback_us;

    diagnostic_msg.control_max_us =
        max_control_callback_us;

    diagnostic_msg.encoder_max_us =
        max_encoder_callback_us;

    diagnostic_msg.wheel_state_max_us =
        max_wheel_state_callback_us;

    diagnostic_msg.spin_max_us =
        max_spin_us;

    rcl_publish(
        &diagnostics_publisher,
        &diagnostic_msg,
        nullptr
    );

    // Reset so the next message reports the maximum
    // observed during the next one-second interval.
    max_imu_callback_us = 0;
    max_control_callback_us = 0;
    max_encoder_callback_us = 0;
    max_wheel_state_callback_us = 0;
    max_spin_us = 0;
}
*/