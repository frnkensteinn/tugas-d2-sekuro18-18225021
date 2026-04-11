#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <random>

class DestroyerAuto : public rclcpp::Node
{
public:
  DestroyerAuto() : Node("auto_mode_destroyer"),
    gen_(rd_()), dist_(0, 5)
  {
    // Publisher ke topic /autonomous_destroyer
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>(
      "/autonomous_destroyer", 10);

    // Timer dengan frekuensi 2Hz (500ms)
    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(500),
      std::bind(&DestroyerAuto::timer_callback, this));

    RCLCPP_INFO(this->get_logger(), "Node auto_mode_destroyer telah aktif.");
    RCLCPP_INFO(this->get_logger(), "Mengirim gerakan random ke /autonomous_destroyer pada 2Hz...");
  }

private:
  void timer_callback()
  {
    auto msg = geometry_msgs::msg::Twist();
    int random_move = dist_(gen_);

    std::string move_name;

    switch (random_move) {
      case 0: // Maju
        msg.linear.x = 5.0;
        move_name = "Maju";
        break;
      case 1: // Mundur
        msg.linear.x = -5.0;
        move_name = "Mundur";
        break;
      case 2: // Geser Kiri
        msg.linear.y = 5.0;
        move_name = "Geser Kiri";
        break;
      case 3: // Geser Kanan
        msg.linear.y = -5.0;
        move_name = "Geser Kanan";
        break;
      case 4: // Berputar Kiri
        msg.angular.z = 1.0;
        move_name = "Berputar Kiri";
        break;
      case 5: // Berputar Kanan
        msg.angular.z = -1.0;
        move_name = "Berputar Kanan";
        break;
    }

    publisher_->publish(msg);
    RCLCPP_INFO(this->get_logger(), "Auto publish: %s", move_name.c_str());
  }

  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::random_device rd_;
  std::mt19937 gen_;
  std::uniform_int_distribution<> dist_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DestroyerAuto>());
  rclcpp::shutdown();
  return 0;
}
