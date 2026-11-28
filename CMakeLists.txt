
cmake_minimum_required(VERSION 3.8)
project(entri_ros2_srvcli_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_srvs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# Generate custom service
rosidl_generate_interfaces(${PROJECT_NAME}
  "srv/RobotTask.srv"
)

# Service node
add_executable(service_node src/service_node.cpp)
ament_target_dependencies(service_node
  rclcpp
  std_srvs
)
rosidl_target_interfaces(service_node
  ${PROJECT_NAME} "rosidl_typesupport_cpp"
)

# Client node
add_executable(client_node src/client_node.cpp)
ament_target_dependencies(client_node
  rclcpp
  std_srvs
)
rosidl_target_interfaces(client_node
  ${PROJECT_NAME} "rosidl_typesupport_cpp"
)

# Install executables
install(TARGETS
  service_node
  client_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_export_dependencies(rosidl_default_runtime)

ament_package()
