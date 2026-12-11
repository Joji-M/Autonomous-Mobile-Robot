#include <rclcpp/rclcpp.hpp>
#include <rover_interfaces/msg/wheel_control_state.hpp>
#include <cmath>
#include <nav_msgs/msg/odometry.hpp>
#include <sensor_msgs/msg/joint_state.hpp>

constexpr float WHEEL_RADIUS = 0.0425f;  
constexpr float TRACK_WIDTH = 0.32f;  

class WheelOdometryNode : public rclcpp::Node
{
public:

    WheelOdometryNode()
        : Node("wheel_odometry_node")
    {
    wheel_control_subscription_ =
        this->create_subscription<rover_interfaces::msg::WheelControlState>(
            "/wheel_control_state",
            rclcpp::SensorDataQoS(),
            std::bind(
                &WheelOdometryNode::wheelControlCallback,
                this,
                std::placeholders::_1
            )
        );
    odom_publisher_ =
    this->create_publisher<nav_msgs::msg::Odometry>(
        "/wheel/odom",
        10
    );
    joint_state_pub_ =
    create_publisher<sensor_msgs::msg::JointState>(
        "/joint_states",
        10
    );
    }

private:
    double x_ = 0.0;
    double y_ = 0.0;
    double yaw_ = 0.0;

    rclcpp::Time last_time_;
    bool first_message_ = true;

    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_publisher_;
   
    rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr joint_state_pub_;

    std::array<double, 4> wheel_positions_{
        0.0, 0.0, 0.0, 0.0
    };
    void wheelControlCallback(
        const rover_interfaces::msg::WheelControlState::SharedPtr msg)
    {
    const float omega_fl = msg->measured_velocity[0];
    const float omega_fr = msg->measured_velocity[1];
    const float omega_bl = msg->measured_velocity[2];
    const float omega_br = msg->measured_velocity[3];

    const float v_fl = omega_fl * WHEEL_RADIUS;
    const float v_fr = omega_fr * WHEEL_RADIUS;
    const float v_bl = omega_bl * WHEEL_RADIUS;
    const float v_br = omega_br * WHEEL_RADIUS;

    const float v_left  = (v_fl + v_bl) / 2.0f;
    const float v_right = (v_fr + v_br) / 2.0f;

    const float linear_x =
    (v_right + v_left) / 2.0f;

    const float angular_z =
    (v_right - v_left) / TRACK_WIDTH;

    const rclcpp::Time current_time = this->now();

    if (first_message_)
    {
        last_time_ = current_time;
        first_message_ = false;
        return;
    }

    const double dt = (current_time - last_time_).seconds();
    last_time_ = current_time;

    x_ += linear_x * std::cos(yaw_) * dt;
    y_ += linear_x * std::sin(yaw_) * dt;
    yaw_ += angular_z * dt;

    nav_msgs::msg::Odometry odom_msg;
    odom_msg.header.stamp = current_time;
    odom_msg.header.frame_id = "odom";
    odom_msg.child_frame_id = "base_link";
    odom_msg.pose.pose.position.x = x_;
    odom_msg.pose.pose.position.y = y_;
    odom_msg.pose.pose.position.z = 0.0;

    odom_msg.pose.pose.orientation.x = 0.0;
    odom_msg.pose.pose.orientation.y = 0.0;
    odom_msg.pose.pose.orientation.z = std::sin(yaw_ / 2.0);
    odom_msg.pose.pose.orientation.w = std::cos(yaw_ / 2.0);

    odom_msg.twist.twist.linear.x = linear_x;
    odom_msg.twist.twist.linear.y = 0.0;
    odom_msg.twist.twist.linear.z = 0.0;

    odom_msg.twist.twist.angular.x = 0.0;
    odom_msg.twist.twist.angular.y = 0.0;
    odom_msg.twist.twist.angular.z = angular_z;

    //set covariance here. Angular velocity covaraince should be high for low confidene. 

    //Linear X velocity variance. 
    odom_msg.twist.covariance[0] = .02;

    //Linear Y is not measured well for skid steer
    odom_msg.twist.covariance[7] = 1.0;

    //Liinear Z unused
    odom_msg.twist.covariance[14] = 1e6;

    //Roll and pitch rates unused
    odom_msg.twist.covariance[21] = 1e6;
    odom_msg.twist.covariance[28] = 1e6;

    //Yaw-rate variance
    odom_msg.twist.covariance[35] = .1;

    odom_msg.pose.covariance[0] = 0.05;   // x

    odom_msg.pose.covariance[7] = 0.05;   // y

    odom_msg.pose.covariance[14] = 1e6;   // z

    odom_msg.pose.covariance[21] = 1e6;   // roll

    odom_msg.pose.covariance[28] = 1e6;   // pitch

    odom_msg.pose.covariance[35] = 0.2;   // yaw
    odom_publisher_->publish(odom_msg);

    wheel_positions_[0] += omega_fl * dt;
    wheel_positions_[1] += omega_fr * dt;
    wheel_positions_[2] += omega_bl * dt;
    wheel_positions_[3] += omega_br * dt;

    sensor_msgs::msg::JointState joint_state;

    joint_state.header.stamp = now();

    joint_state.name = {
        "front_left_wheel_joint",
        "front_right_wheel_joint",
        "back_left_wheel_joint",
        "back_right_wheel_joint"
    };

    joint_state.position = {
        wheel_positions_[0],
        wheel_positions_[1],
        wheel_positions_[2],
        wheel_positions_[3]
    };

    joint_state.velocity = {
        omega_fl,
        omega_fr,
        omega_bl,
        omega_br
    };

    joint_state_pub_->publish(joint_state);

    RCLCPP_INFO(
        this->get_logger(),
        "FL %.2f FR %.2f BL %.2f BR %.2f | L %.3f R %.3f | vx %.3f wz %.3f",
        omega_fl,
        omega_fr,
        omega_bl,
        omega_br,
        v_left,
        v_right,
        linear_x,
        angular_z
    );
    
    }
    rclcpp::Subscription<
        rover_interfaces::msg::WheelControlState
    >::SharedPtr wheel_control_subscription_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    rclcpp::spin(
        std::make_shared<WheelOdometryNode>()
    );

    rclcpp::shutdown();
    return 0;
}