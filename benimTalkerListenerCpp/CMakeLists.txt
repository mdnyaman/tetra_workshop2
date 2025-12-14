cmake_minimum_required(VERSION 3.8)
project(benimTalkerListenerCpp)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/benimMesajim.msg"
)

ament_package()

add_executable(talker src/talker.cpp)
ament_target_dependencies(talker rclcpp)
rosidl_target_interfaces(talker ${PROJECT_NAME} "rosidl_typesupport_cpp")

add_executable(listener src/listener.cpp)
ament_target_dependencies(listener rclcpp)
rosidl_target_interfaces(listener ${PROJECT_NAME} "rosidl_typesupport_cpp")

install(TARGETS
  talker
  listener
  DESTINATION lib/${PROJECT_NAME}
)
