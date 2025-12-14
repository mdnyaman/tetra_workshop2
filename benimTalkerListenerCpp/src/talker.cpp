#include <chrono>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "benimTalkerListenerCpp/msg/benim_mesajim.hpp"

using namespace std::chrono_literals;


class Talker : public rclcpp::Node {
    public:
        Talker() : Node("talker") {
            publisher_ = this->create_publisher<benimTalkerListenerCpp::msg::BenimMesajim>("/benim_topic", 10);
            timer_ = this->create_wall_timer(500ms, std::bind(&Talker::timer_callback, this));
        count_ = 0;
}

    private:
        void timer_callback() {
            auto msg = benimTalkerListenerCpp::msg::BenimMesajim();
            msg.data = "Merhaba, ROS2!";
            msg.id = count_++;
            RCLCPP_INFO(this->get_logger(), "Publishing: '%s' [%d]", msg.data.c_str(), msg.id);
            publisher_->publish(msg);
        }
        rclcpp::Publisher<benimTalkerListenerCpp::msg::BenimMesajim>::SharedPtr publisher_;
        rclcpp::TimerBase::SharedPtr timer_;
        int count_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto benimObject = std::make_shared<Talker>();
  rclcpp::spin(std::make_shared<Talker>());
  rclcpp::shutdown();
  return 0;
}
