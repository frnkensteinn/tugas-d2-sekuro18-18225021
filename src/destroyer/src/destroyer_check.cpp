#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/string.hpp>
#include <chrono>

class DestroyerCheck : public rclcpp::Node
{
public:
  DestroyerCheck() : Node("check_move_destroyer"),
    last_drive_time_(this->now())
  {
    // Subscribers
    drive_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
      "/drive_destroyer", 10,
      std::bind(&DestroyerCheck::drive_callback, this, std::placeholders::_1));

    auto_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
      "/autonomous_destroyer", 10,
      std::bind(&DestroyerCheck::auto_callback, this, std::placeholders::_1));

    // Publishers
    power_pub_ = this->create_publisher<geometry_msgs::msg::Twist>(
      "/power_destroyer", 10);

    move_type_pub_ = this->create_publisher<std_msgs::msg::String>(
      "/move_type", 10);

    RCLCPP_INFO(this->get_logger(), "Node check_move_destroyer telah aktif.");
    RCLCPP_INFO(this->get_logger(), "Subscribing ke /drive_destroyer dan /autonomous_destroyer...");
  }

private:
  void drive_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    // Input keyboard selalu diprioritaskan
    last_drive_time_ = this->now();
    drive_active_ = true;

    // Publish Twist ke /power_destroyer
    power_pub_->publish(*msg);

    // Publish tipe kendali "Driver" ke /move_type
    auto type_msg = std_msgs::msg::String();
    type_msg.data = "Driver";
    move_type_pub_->publish(type_msg);

    RCLCPP_INFO(this->get_logger(), "Menerima dari /drive_destroyer -> Meneruskan ke /power_destroyer [Driver]");
  }

  void auto_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    // Cek apakah drive masih aktif (dalam 1 detik terakhir)
    auto elapsed = (this->now() - last_drive_time_).seconds();

    if (drive_active_ && elapsed < 1.0) {
      // Prioritaskan drive, abaikan autonomous
      RCLCPP_INFO(this->get_logger(), "Menerima dari /autonomous_destroyer -> Diabaikan (Driver aktif)");
      return;
    }

    drive_active_ = false;

    // Publish Twist ke /power_destroyer
    power_pub_->publish(*msg);

    // Publish tipe kendali "Autonomous" ke /move_type
    auto type_msg = std_msgs::msg::String();
    type_msg.data = "Autonomous";
    move_type_pub_->publish(type_msg);

    RCLCPP_INFO(this->get_logger(), "Menerima dari /autonomous_destroyer -> Meneruskan ke /power_destroyer [Autonomous]");
  }

  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr drive_sub_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr auto_sub_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr power_pub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr move_type_pub_;
  rclcpp::Time last_drive_time_;
  bool drive_active_ = false;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DestroyerCheck>());
  rclcpp::shutdown();
  return 0;
}
