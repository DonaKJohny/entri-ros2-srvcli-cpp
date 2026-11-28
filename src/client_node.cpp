
#include "rclcpp/rclcpp.hpp"
#include "entri_ros2_srvcli_cpp/srv/robot_task.hpp"

using RobotTask = entri_ros2_srvcli_cpp::srv::RobotTask;

class ClientNode : public rclcpp::Node
{
public:
    ClientNode() : Node("client_node")
    {
        client_ = this->create_client<RobotTask>("allocate_robot_task");
    }

    void send_request()
    {
        while (!client_->wait_for_service(std::chrono::seconds(1)))
        {
            if (!rclcpp::ok())
            {
                RCLCPP_ERROR(this->get_logger(), "Interrupted while waiting for service.");
                return;
            }

            RCLCPP_INFO(this->get_logger(), "Waiting for service...");
        }

        auto request = std::make_shared<RobotTask::Request>();

        request->task_id = 42;
        request->task_name = "Move_To_A";

        auto result = client_->async_send_request(request);

if (rclcpp::spin_until_future_complete(
        this->get_node_base_interface(), result) ==
    rclcpp::FutureReturnCode::SUCCESS)
{
    auto response = result.get();

    RCLCPP_INFO(
        this->get_logger(),
        "Task allocation status: %s. Response: %s",
        response->success ? "True" : "False",
        response->task_response.c_str());
}
else
{
    RCLCPP_ERROR(this->get_logger(), "Failed to call service.");
}
    }

private:
    rclcpp::Client<RobotTask>::SharedPtr client_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<ClientNode>();
    node->send_request();

    rclcpp::shutdown();
    return 0;
}
