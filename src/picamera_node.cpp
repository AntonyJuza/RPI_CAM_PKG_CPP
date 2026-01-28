#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

class PiCameraNode : public rclcpp::Node
{
public:
    PiCameraNode() : Node("picamera_node")
    {
        pub_ = this->create_publisher<sensor_msgs::msg::Image>(
            "/camera/image_raw", 10);

        cap_.open("libcamerasrc ! video/x-raw,width=640,height=480,framerate=30/1 ! videoconvert ! appsink",
                  cv::CAP_GSTREAMER);

        if(!cap_.isOpened())
        {
            RCLCPP_ERROR(this->get_logger(), "Camera failed");
            return;
        }

        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(5),
            std::bind(&PiCameraNode::capture, this));
    }

private:
    void capture()
    {
        cv::Mat frame;
        cap_ >> frame;

        if(frame.empty()) return;

        auto msg = cv_bridge::CvImage(
            std_msgs::msg::Header(),
            "bgr8",
            frame).toImageMsg();

        pub_->publish(*msg);
    }

    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    cv::VideoCapture cap_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PiCameraNode>());
    rclcpp::shutdown();
    return 0;
}
