#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/string.hpp>
#include <string>
#include <cmath>

class DestroyerMove : public rclcpp::Node
{
public:
  DestroyerMove() : Node("move_destroyer")
  {
    // Subscriber untuk topic /power_destroyer
    power_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
      "/power_destroyer", 10,
      std::bind(&DestroyerMove::power_callback, this, std::placeholders::_1));

    // Subscriber untuk topic /move_type
    move_type_sub_ = this->create_subscription<std_msgs::msg::String>(
      "/move_type", 10,
      std::bind(&DestroyerMove::move_type_callback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "Node move_destroyer telah aktif.");
    RCLCPP_INFO(this->get_logger(), "Menunggu data dari /power_destroyer dan /move_type...");
  }

private:
  void power_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    std::string tipe_gerakan = determine_movement(msg);
    RCLCPP_INFO(this->get_logger(), "Orientasi Gerak: %s", tipe_gerakan.c_str());

    // Bonus: Omni Directional
    display_omni_wheels(msg);
  }

  void move_type_callback(const std_msgs::msg::String::SharedPtr msg)
  {
    RCLCPP_INFO(this->get_logger(), "Tipe Kendali Aktif: %s", msg->data.c_str());
  }

  std::string determine_movement(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    double lx = msg->linear.x;
    double ly = msg->linear.y;
    double az = msg->angular.z;

    if (std::abs(lx) < 0.01 && std::abs(ly) < 0.01 && std::abs(az) < 0.01) {
      return "Berhenti";
    }
    if (lx > 0.0 && std::abs(ly) < 0.01 && std::abs(az) < 0.01) {
      return "Maju";
    }
    if (lx < 0.0 && std::abs(ly) < 0.01 && std::abs(az) < 0.01) {
      return "Mundur";
    }
    if (std::abs(lx) < 0.01 && ly > 0.0 && std::abs(az) < 0.01) {
      return "Geser Kiri";
    }
    if (std::abs(lx) < 0.01 && ly < 0.0 && std::abs(az) < 0.01) {
      return "Geser Kanan";
    }
    if (std::abs(lx) < 0.01 && std::abs(ly) < 0.01 && az > 0.0) {
      return "Berputar Kiri";
    }
    if (std::abs(lx) < 0.01 && std::abs(ly) < 0.01 && az < 0.0) {
      return "Berputar Kanan";
    }
    return "Gerakan Kombinasi";
  }

  // Omni Directional wheels display
  void display_omni_wheels(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    double lx = msg->linear.x;
    double ly = msg->linear.y;
    double az = msg->angular.z;

    // Omni wheel kinematics (4 wheel, 45 degree mounting angle)
    // FL = lx - ly - az
    // FR = lx + ly + az
    // BL = lx + ly - az
    // BR = lx - ly + az
    double fl = lx - ly - az;
    double fr = lx + ly + az;
    double bl = lx + ly - az;
    double br = lx - ly + az;

    auto wheel_direction = [](double speed) -> std::string {
      if (speed > 0.01) return "Forward";
      if (speed < -0.01) return "Backward";
      return "Stop";
    };

    RCLCPP_INFO(this->get_logger(), "Omni Wheels -> FL: %s | FR: %s | BL: %s | BR: %s",
      wheel_direction(fl).c_str(),
      wheel_direction(fr).c_str(),
      wheel_direction(bl).c_str(),
      wheel_direction(br).c_str());
  }

  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr power_sub_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr move_type_sub_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DestroyerMove>());
  rclcpp::shutdown();
  return 0;
}
