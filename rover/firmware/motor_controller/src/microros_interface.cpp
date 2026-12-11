#include <Arduino.h>
#include <micro_ros_platformio.h>

#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>
#include <geometry_msgs/msg/twist.h>
#include <rover_interfaces/msg/wheel_encoders.h>
#include <rover_interfaces/msg/wheel_control_state.h>
#include <rover_interfaces/msg/callback_timing.h>
#include <sensor_msgs/msg/imu.h>
#include <rosidl_runtime_c/string_functions.h>

#include "motor_driver.hpp"
#include "microros_interface.hpp"
#include "encoder.hpp"
#include "hardware_pins.hpp"
#include "velocities.hpp"
#include "imu.hpp"



//ROS objects
static rcl_allocator_t allocator;
static rclc_support_t support;
static rcl_node_t node;
static rcl_subscription_t cmd_vel_subscriber;
static rclc_executor_t executor;
static rcl_timer_t encoder_timer;
static rcl_timer_t control_timer;
static rcl_timer_t wheel_control_timer;
static rcl_timer_t imu_timer;


static rcl_publisher_t encoder_publisher;
static rover_interfaces__msg__WheelEncoders encoder_msg;
static rcl_publisher_t wheel_control_publisher;
static rover_interfaces__msg__WheelControlState wheel_control_msg;
static rcl_publisher_t odometry_publisher;
static rcl_publisher_t imu_publisher;



//Message storage
static geometry_msgs__msg__Twist cmd_vel_msg;
static sensor_msgs__msg__Imu imu_msg;

static unsigned long last_cmd_time_ms = 0;
static const unsigned long CMD_TIMEOUT_MS = 500;


static uint32_t max_imu_callback_us = 0;
static uint32_t max_control_callback_us = 0;
static uint32_t max_encoder_callback_us = 0;
static uint32_t max_wheel_state_callback_us = 0;
static uint32_t max_spin_us = 0;



//add a new callback function that checks a tests topic. Send in test name and the paramters. Then it calls the test?
//then I can leave cmdVelCallback alone. 

static void cmdVelCallback(const void *msg_in)
{
    const geometry_msgs__msg__Twist * msg = static_cast<const geometry_msgs__msg__Twist *>(msg_in);

    float linear_x = msg->linear.x;
    float angular_z = msg-> angular.z;

    calculateTargetWheelVelocities(linear_x, angular_z);

    last_cmd_time_ms = millis();
}

void imuCallback(rcl_timer_t * timer, int64_t last_call_time)
{

    const uint32_t start_us = micros();
    (void)last_call_time;

    IMUdata calibratedValues;

    if(timer == nullptr)
    {
        return;
    }
    if(updateImuData()){
        calibratedValues = calibratedImuData();
        
    }
    else{
        const uint32_t elapsed_us = micros() - start_us;

        if (elapsed_us > max_imu_callback_us) {
            max_imu_callback_us = elapsed_us;
        }
        return;
    }
    const int64_t measurement_time_ns = rmw_uros_epoch_nanos();


        // No orientation estimate is available.
    imu_msg.orientation.x = 0.0;
    imu_msg.orientation.y = 0.0;
    imu_msg.orientation.z = 0.0;
    imu_msg.orientation.w = 1.0;

    imu_msg.orientation_covariance[0] = -1.0;

    imu_msg.angular_velocity_covariance[0] = .0033305;
    imu_msg.angular_velocity_covariance[1] = .0;
    imu_msg.angular_velocity_covariance[2] = .0;
    imu_msg.angular_velocity_covariance[3] = .0;
    imu_msg.angular_velocity_covariance[4] = .0037279;
    imu_msg.angular_velocity_covariance[5] = .0;
    imu_msg.angular_velocity_covariance[6] = .0;
    imu_msg.angular_velocity_covariance[7] = .0;
    imu_msg.angular_velocity_covariance[8] = .0056056;

    imu_msg.linear_acceleration_covariance[0] = .0001590;
    imu_msg.linear_acceleration_covariance[1] = .0;
    imu_msg.linear_acceleration_covariance[2] = .0;
    imu_msg.linear_acceleration_covariance[3] = .0;
    imu_msg.linear_acceleration_covariance[4] = .002034;
    imu_msg.linear_acceleration_covariance[5] = .0;
    imu_msg.linear_acceleration_covariance[6] = .0;
    imu_msg.linear_acceleration_covariance[7] = .0;
    imu_msg.linear_acceleration_covariance[8] = .0001671;




    // Direct, calibrated accelerometer measurements in m/s^2.
    imu_msg.linear_acceleration.x = calibratedValues.ax;
    imu_msg.linear_acceleration.y = calibratedValues.ay;
    imu_msg.linear_acceleration.z = calibratedValues.az;

    // Direct, calibrated gyro measurements in rad/s.
    imu_msg.angular_velocity.x = calibratedValues.gx;
    imu_msg.angular_velocity.y = calibratedValues.gy;
    imu_msg.angular_velocity.z = calibratedValues.gz;
    
    imu_msg.header.stamp.sec =
        static_cast<int32_t>(measurement_time_ns / 1000000000LL);

    imu_msg.header.stamp.nanosec =
        static_cast<uint32_t>(measurement_time_ns % 1000000000LL);


    rcl_ret_t result = rcl_publish(&imu_publisher, &imu_msg, nullptr);
    
    const uint32_t elapsed_us = micros() - start_us;

    if (elapsed_us > max_imu_callback_us) {
        max_imu_callback_us = elapsed_us;
    }
}

void encoderTimerCallback(rcl_timer_t * timer, int64_t last_call_time)
{
    const uint32_t start_us = micros();
    (void)last_call_time;

    if(timer == nullptr)
    {
        return;
    }

    int32_t fl;
    int32_t fr;
    int32_t bl;
    int32_t br;


    getEncoderCounts(fl,fr,bl,br);
    //fr and br shuld be negative
    encoder_msg.front_left = fl;
    encoder_msg.front_right = -fr;
    encoder_msg.back_left = bl;
    encoder_msg.back_right = -br;

    rcl_ret_t result =
        rcl_publish(&encoder_publisher, &encoder_msg, nullptr);

    if (result != RCL_RET_OK)
    {
        // Optionally record or print an error.
    }

    const uint32_t elapsed_us = micros() - start_us;

    if (elapsed_us > max_encoder_callback_us) {
        max_encoder_callback_us = elapsed_us;
    }
}

//this is called by the micro-ros executor every 10ms, to update the motor controller. 
//Also sees chcks if there is a new target velocity. But either way it runs almost continously
void controlTimerCallback(
    rcl_timer_t *timer,
    int64_t last_call_time
)
{
    const uint32_t start_us = micros();
    (void)last_call_time;



    if (timer == nullptr)
    {
        return;
    }



    const bool command_timed_out =
    (millis() - last_cmd_time_ms) > CMD_TIMEOUT_MS;
    float dt;

    if (command_timed_out)
    {
        setTargetWheelVelocities(0);
        set_integrals(0);
        stopAllMotors();
        updateMeasuredWheelVelocities(dt);
    }
    else{
      
        if(!updateMeasuredWheelVelocities(dt)){
            return;
        }
        //calls setMotors in velocities.cpp which calls motor_driver
        setMotors(dt);

    }

    const uint32_t elapsed_us = micros() - start_us;

    if (elapsed_us > max_control_callback_us) {
        max_control_callback_us = elapsed_us;
    }
}





void wheelControlTimerCallback(rcl_timer_t * timer, int64_t last_call_time)
{
    const uint32_t start_us = micros();
    (void) last_call_time;

    if(timer ==NULL)
        return;


    WheelVelocities velocities = getMeasuredWheelVelocities();
    const int64_t measurement_time_ns = rmw_uros_epoch_nanos();

    wheel_control_msg.measured_velocity[0] = velocities.front_left;
    wheel_control_msg.measured_velocity[1] = velocities.front_right;
    wheel_control_msg.measured_velocity[2] = velocities.back_left;
    wheel_control_msg.measured_velocity[3] = velocities.back_right;
    // Target velocities (rad/s)


    WheelVelocities target_velocities = getTargetWheelVelocities();

    wheel_control_msg.target_velocity[0] = target_velocities.front_left;
    wheel_control_msg.target_velocity[1] = target_velocities.front_right;
    wheel_control_msg.target_velocity[2] = target_velocities.back_left;
    wheel_control_msg.target_velocity[3] = target_velocities.back_right;


    // Velocity errors (rad/s)
    //target - measured
    wheel_control_msg.velocity_error[0] = target_velocities.front_left - velocities.front_left;
    wheel_control_msg.velocity_error[1] = target_velocities.front_right - velocities.front_right;
    wheel_control_msg.velocity_error[2] = target_velocities.back_left - velocities.back_left;
    wheel_control_msg.velocity_error[3] = target_velocities.back_right - velocities.back_right;

    // PWM outputs
    wheel_control_msg.pwm[0] = get_current_pwm_fl();
    wheel_control_msg.pwm[1] = get_current_pwm_fr();
    wheel_control_msg.pwm[2] = get_current_pwm_bl();
    wheel_control_msg.pwm[3] = get_current_pwm_br();

    wheel_control_msg.stamp.sec =
        static_cast<int32_t>(measurement_time_ns / 1000000000LL);

    wheel_control_msg.stamp.nanosec =
        static_cast<uint32_t>(measurement_time_ns % 1000000000LL);


    rcl_ret_t ret = rcl_publish(&wheel_control_publisher, &wheel_control_msg, NULL);

    if(ret != RCL_RET_OK)
    {
        //Serial.print("Failed to publish WheelControlState. Error: ");
        //Serial.println(ret);
    }
    
    const uint32_t elapsed_us = micros() - start_us;   
    if (elapsed_us > max_wheel_state_callback_us) {
        max_wheel_state_callback_us = elapsed_us;
    }
}




bool initMicroROS()
{

    Serial.begin(115200);
    delay(2000);
    set_microros_serial_transports(Serial);

    delay(2000);

    allocator = rcl_get_default_allocator();
    if (!rover_interfaces__msg__WheelEncoders__init(&encoder_msg))
    {
        return false;
    }

    if(!rover_interfaces__msg__WheelControlState__init(&wheel_control_msg))
    {
        return false;
    }

    if(!sensor_msgs__msg__Imu__init(&imu_msg))
    {
        return false;
    }

    if (!rosidl_runtime_c__String__assign(
            &imu_msg.header.frame_id,
            "imu_link"))
    {
        return false;
    }

    rcl_ret_t ret;

    ret = rclc_support_init(
        &support, 
        0,
        NULL,
        &allocator
    );

    if(ret != RCL_RET_OK)
    {
        //Serial.println("Failed: rclc_support_init");
        return false;
    }

    if (rmw_uros_sync_session(1000) != RMW_RET_OK) {
        return false;
    }

    //Create node
    ret = rclc_node_init_default(
        &node,
        "rover_motor_controller",
        "",
        &support
    );
    if(ret != RCL_RET_OK){
        //Serial.println("Failed: rclc_node_init_default");
        return false;
    }

    ret = rclc_subscription_init_default(
        &cmd_vel_subscriber,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(geometry_msgs, msg, Twist),
        "/cmd_vel"
    );

    if(ret != RCL_RET_OK)
    {
        //Serial.println("Failed: rclc_subscription_init_default");
        return false;
    }
//should be 6
    ret = rclc_executor_init(
        &executor,
        &support.context,
        6,
        &allocator
    );

    if (ret != RCL_RET_OK)
    {
        //Serial.println("Failed: rclc_executor_init");
        return false;
    }


    ret = rclc_publisher_init_best_effort(
    &wheel_control_publisher,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(
        rover_interfaces,
        msg,
        WheelControlState),
    "/wheel_control_state"
    );

    if (ret != RCL_RET_OK)
    {
        return false;
    }



    ret = rclc_publisher_init_best_effort(
        &encoder_publisher,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(
            rover_interfaces,
            msg,
            WheelEncoders
        ),
        "/wheel_ticks"
    );
    if(ret != RCL_RET_OK){
        //Serial.println("Failed: rclc_publisher_init_default");
        return false;
    }

    //timer and publisher for the imu. 
    ret = rclc_publisher_init_best_effort(
        &imu_publisher,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(
            sensor_msgs, 
            msg,
            Imu
        ),
        "/imu/data_raw"
    );

    if(ret != RCL_RET_OK){
        return false;
    }


    //timer for setting the imu, but also the publish. They will be the same timer. If seperate, I will need to mplmeent some queue
    //because I want to perserve all accel/gyro reads unlike the encoders where i only need them once in a while.. . 
    const unsigned int imu_control_ms = 10;

    ret = rclc_timer_init_default(
        &imu_timer,
        &support,
        RCL_MS_TO_NS(imu_control_ms),
        imuCallback
    );

    if(ret != RCL_RET_OK){
        return false;
    }


    ret = rclc_executor_add_timer(&executor, &imu_timer);

    if(ret != RCL_RET_OK){
        return false;
    }



    const unsigned int encoder_publish_period_ms = 20;

    ret = rclc_timer_init_default(
        &encoder_timer,
        &support,
        RCL_MS_TO_NS(encoder_publish_period_ms),
        encoderTimerCallback
    );

    if(ret != RCL_RET_OK){
        //Serial.println("Failed: rclc_timer_init_default");
        return false;
    }
    


    ret = rclc_executor_add_subscription(
        &executor,
        &cmd_vel_subscriber,
        &cmd_vel_msg,
        &cmdVelCallback,
        ON_NEW_DATA
    );

    

    if (ret != RCL_RET_OK){
        //Serial.println("Failed: rclc_executor_add_subscription");
        return false;
    }


    ret = rclc_executor_add_timer(
        &executor,
        &encoder_timer
    );


    if (ret != RCL_RET_OK){
        //Serial.println("Failed: rclc_executor_add_timer");
        return false;
    }
    const unsigned int control_period_ms = 10;

    ret = rclc_timer_init_default(
        &control_timer,
        &support,
        RCL_MS_TO_NS(control_period_ms),
        controlTimerCallback
    );

    if(ret != RCL_RET_OK)
    {
        return false;
    }

    ret = rclc_executor_add_timer(
        &executor,
        &control_timer

    );

    if (ret != RCL_RET_OK)
    {
        return false;
    }



    const unsigned int wheel_control_publish_period_ms = 20;

    ret = rclc_timer_init_default(
        &wheel_control_timer,
        &support,
        RCL_MS_TO_NS(wheel_control_publish_period_ms),
        wheelControlTimerCallback
    );

    if (ret != RCL_RET_OK)
    {
        return false;
    }


    ret = rclc_executor_add_timer(
        &executor,
        &wheel_control_timer
    );

    if (ret != RCL_RET_OK)
    {
        Serial.print("Failed to add wheel control timer to executor. Error: ");
        Serial.println(ret);
        return false;
    }


   
    last_cmd_time_ms = millis();
    return true;

    //Serial.println("micro-ROS initialized");

}

void spinMicroROS()
{
    const uint32_t start_us = micros();
    rcl_ret_t ret;

    ret = rclc_executor_spin_some(
        &executor,
        RCL_MS_TO_NS(1)
    );

    if (ret != RCL_RET_OK)
    {
        
    }
    const uint32_t elapsed_us = micros() - start_us;

    if (elapsed_us > max_spin_us) {
        max_spin_us = elapsed_us;
    }
    /*
    -------------------------
    Temporary Disabled for my kP, kI tests
    -------------------------
    unsigned long now = millis();
    if(!pwm_test_active && (now - last_cmd_time_ms )> CMD_TIMEOUT_MS)
    {
        stopAllMotors();
    }
    */

}
    




