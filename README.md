# ROS2 C++ Custom Service and Client

## Project Overview
This project demonstrates a custom ROS2 service and client
using C++.

The application simulates a smart factory robot task allocation
system.

## Custom Service

Service file: `srv/RobotTask.srv`

### Request
- task_id (int32)
- task_name (string)

### Response
- success (bool)
- task_response (string)

## Service Logic
- Even task ID: Task allocation successful.
- Odd task ID: Task allocation rejected.

## Nodes
- service_node: Handles incoming task allocation requests.
- client_node: Sends a task allocation request.

## Build Instructions

```bash
cd ~/ros2_ws
source /opt/ros/jazzy/setup.bash
colcon build --packages-select entri_ros2_srvcli_cpp
source install/setup.bash
