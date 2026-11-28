
#include "rclcpp/rclcpp.hpp"
#include "entri_ros2_srvcli_cpp/srv/robot_task.hpp"

using RobotTask = entri_ros2_srvcli_cpp::srv::RobotTask;

class ServiceNode : public rclcpp::Node
{
public:
    ServiceNode() : Node("service_node")
    {
        service_ = this->create_service<RobotTask>(
            "allocate_robot_task",
            std::bind(&ServiceNode::handle_task, this,
                      std::placeholders::_1,
                      std::placeholders::_2));
    }

private:
    void handle_task(
        const std::shared_ptr<RobotTask::Request> request,
        std::shared_ptr<RobotTask::Response> response)
    {
        RCLCPP_INFO(
            this->get_logger(),
            "Incoming request\ntask_id: %d\ntask_name: %s",
            request->task_id,
            request->task_name.c_str());

        if (request->task_id % 2 == 0)
        {
            response->success = true;
            response->task_response =
                "Task " + request->task_name + " allocated successfully.";
        }
        else
        {
            response->success = false;
            response->task_response =
                "Task " + request->task_name + " rejected.";
        }
    }

    rclcpp::Service<RobotTask>::SharedPtr service_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ServiceNode>());
    rclcpp::shutdown();
    return 0;
}
