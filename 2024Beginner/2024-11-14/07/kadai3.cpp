#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>
#include <vector>
#include <iostream>

int main(int argc, const char *argv[]) {
    cv::Mat img = cv::imread( argv[1], 1 );;
    if (img.empty()) {
        printf("Not image");
        return -1;
    }

    cv::HOGDescriptor hog;
    hog.setSVMDetector(cv::HOGDescriptor::getDefaultPeopleDetector());

    cv::Mat gray_img;
    cv::cvtColor(img, gray_img, cv::COLOR_BGR2GRAY);

    std::vector<cv::Rect> found;
    hog.detectMultiScale(img, found);

    for (size_t i = 0; i < found.size(); i++) {
        cv::Rect r = found[i];
        cv::rectangle(img, r, cv::Scalar(0, 255, 0), 2);
    }

    cv::imshow("HOG Detector", img);
    cv::imwrite("output.jpg", img);
    cv::waitKey(0);

    return 0;
}


