import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
from std_msgs.msg import Bool

class RoverVelocityPublisher(Node):
    def __init__(self):
        super().__init__('control_publisher')
        self.vel_publisher = self.create_publisher(Twist, '/cmd_vel', 10)
     


        self.vel = 0

    
    def publish_vel(self):
        msg = Twist()
        msg.linear.x = .5
        msg.angular.z = 0
        self.vel_publisher.publish(msg)

    
    def main(args = None):
        rclpy.init(args=args)
        node = RoverVelocityPublisher()
        rclpy.spin(node)
        node.destroy_node()
        rclpy.shutdown()



        