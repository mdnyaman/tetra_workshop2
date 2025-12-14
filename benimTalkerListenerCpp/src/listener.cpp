#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "benimTalkerListenerCpp/msg/benim_mesajim.hpp"

class Listener : public rclcpp::Node {
public:
  Listener() : Node("listener") {
    subscription_ = this->create_subscription<benimTalkerListenerCpp::msg::BenimMesajim>(
      "/benim_topic", 10,
      std::bind(&Listener::topic_callback, this, std::placeholders::_1));
  }
private:
  void topic_callback(const benimTalkerListenerCpp::msg::BenimMesajim::SharedPtr msg) const {
    RCLCPP_INFO(this->get_logger(), "I heard: '%s' [%d]", msg->data.c_str(), msg->id);
  }
  rclcpp::Subscription<benimTalkerListenerCpp::msg::BenimMesajim>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Listener>());
  rclcpp::shutdown();
  return 0;
}
