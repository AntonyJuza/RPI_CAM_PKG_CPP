find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(picamera_node src/picamera_node.cpp)

ament_target_dependencies(picamera_node
  rclcpp
  sensor_msgs
  cv_bridge
  image_transport
)

target_link_libraries(picamera_node ${OpenCV_LIBS})

install(TARGETS picamera_node
  DESTINATION lib/${PROJECT_NAME})
