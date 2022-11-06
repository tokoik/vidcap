#include <opencv2/opencv.hpp>
#if defined(_MSC_VER)
#  define CV_VERSION_STR CVAUX_STR(CV_MAJOR_VERSION) CVAUX_STR(CV_MINOR_VERSION) CVAUX_STR(CV_SUBMINOR_VERSION)
#  if defined(_DEBUG)
#    define CV_EXT_STR "d.lib"
#  else
#    define CV_EXT_STR ".lib"
#  endif
#  pragma comment(lib, "opencv_core" CV_VERSION_STR CV_EXT_STR)
#  pragma comment(lib, "opencv_highgui" CV_VERSION_STR CV_EXT_STR)
#  pragma comment(lib, "opencv_imgproc" CV_VERSION_STR CV_EXT_STR)
#  pragma comment(lib, "opencv_imgcodecs" CV_VERSION_STR CV_EXT_STR)
#  pragma comment(lib, "opencv_videoio" CV_VERSION_STR CV_EXT_STR)
#endif
#include <iostream>
#include <string>

std::string src
{
#if defined(_MSC_VER)
  "ksvideosrc device-index=0"
#else
  "libcamerasrc"
#endif
  " ! video/x-raw,"
  "width=1280,"
  "height=720,"
  "format=BGR"
  " ! videoconvert ! appsink"
};

int main()
{
  cv::VideoCapture camera(src, cv::CAP_GSTREAMER);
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
