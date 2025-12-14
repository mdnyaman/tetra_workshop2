import rclpy
from rclpy.node import Node
from benimTalkerListenerPython.msg import BenimMesajim

class Talker(Node):
    def __init__(self):
        super().__init__('talker')
        self.publisher_ = self.create_publisher(BenimMesajim, '/benim_topic', 10)
        self.timer_ = self.create_timer(0.5, self.timer_callback)
        self.count_ = 0

    def timer_callback(self):
        msg = BenimMesajim()
        msg.data = 'Merhaba, ROS2!'
        msg.id = self.count_
        self.get_logger().info(f'Publishing: "{msg.data}" [{msg.id}]')
        self.publisher_.publish(msg)
        self.count_ += 1

def main(args=None):
    rclpy.init(args=args)
    node = Talker()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()
