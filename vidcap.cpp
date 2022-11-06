#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

std::string src
{
    "libcamerasrc"
    " ! "
    "video/x-raw,"
    "width=4000,"
    "height=3000,"
    "format=BGR"
    " ! "
    "videoconvert"
    " ! "
    "appsink drop=1"
};

int main()
{
    cv::VideoCapture camera(src);
    cv::Mat frame;
    camera.read(frame);
    std::cout
      << "Width = " << frame.cols
      << ", Height =" << frame.rows
      << ", Channels = " << frame.channels()
      << "\n";
    while (cv::waitKey(1) != 033)
    {
        if (!camera.read(frame)) break;
        cv::imshow("capture", frame);
    }
}
