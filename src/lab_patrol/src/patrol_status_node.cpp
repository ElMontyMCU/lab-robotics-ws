#include <chrono>
#include <memory>

#include "lab_interfaces/msg/patrol_status.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "rclcpp_lifecycle/lifecycle_publisher.hpp"

using CallbackReturn =
  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

namespace lab_patrol
{

class PatrolStatusNode : public rclcpp_lifecycle::LifecycleNode
{
public:
  explicit PatrolStatusNode(const rclcpp::NodeOptions & options)
  : rclcpp_lifecycle::LifecycleNode("patrol_status", options)
  {
    // TODO 1: declara el parámetro publish_rate_hz (double, valor 1.0).

    this->declare_parameter<double>("publish_rate_hz", 1.0);
  }

  CallbackReturn on_configure(const rclcpp_lifecycle::State &) override
  {
    // TODO 2: lee el parámetro y crea el publicador lifecycle del topic "patrol_status".
    parametro_ = this->get_parameter("publish_rate_hz").as_double();
    publisher_ = this->create_publisher<lab_interfaces::msg::PatrolStatus>("patrol_status", 10);
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_activate(const rclcpp_lifecycle::State & state) override
  {
    // TODO 3: llama a la función de la clase base y crea el timer.
    rclcpp_lifecycle::LifecycleNode::on_activate(state);
    timer_ = this->create_wall_timer(std::chrono::duration<double>(1 / parametro_), [this]() {
          publish_status();
                                                                                                               });
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_deactivate(const rclcpp_lifecycle::State & state) override
  {
    // TODO 4: para el timer y llama a la función de la clase base.
    timer_->cancel();
    rclcpp_lifecycle::LifecycleNode::on_deactivate(state);
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_cleanup(const rclcpp_lifecycle::State &) override
  {
    // TODO 5: libera el publicador y el timer.
    publisher_.reset();
    timer_.reset();
    return CallbackReturn::SUCCESS;
  }

private:
  void publish_status()
  {
    // TODO 6: rellena un PatrolStatus (state "patrolling", un waypoint,
    // una vuelta, batería 100.0) y publícalo.
    auto msg = lab_interfaces::msg::PatrolStatus();
    msg.state = "patrolling";
    msg.current_waypoint = 1;
    msg.laps_completed = 1;
    msg.battery_percent = 100.0;
    publisher_->publish(msg);
  }

  // TODO 7: declara aquí los miembros: publicador y timer.
  rclcpp_lifecycle::LifecyclePublisher<lab_interfaces::msg::PatrolStatus>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  double parametro_ = 1.0f;

};

}  // namespace lab_patrol

RCLCPP_COMPONENTS_REGISTER_NODE(lab_patrol::PatrolStatusNode)
