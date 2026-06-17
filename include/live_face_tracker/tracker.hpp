#pragma once

#include <opencv2/core.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/video/background_segm.hpp>

#include <cstddef>
#include <string>
#include <vector>

namespace live_face_tracker {

struct DetectionOptions {
    double scale = 0.5;
    bool detect_motion = true;
    double min_motion_area = 1200.0;
};

struct DetectionResult {
    std::vector<cv::Rect> faces;
    std::vector<cv::Rect> motion_boxes;
};

class Tracker {
public:
    bool loadCascade(const std::string& cascade_path);
    DetectionResult detect(const cv::Mat& frame, const DetectionOptions& options);
    void drawDetections(cv::Mat& frame, const DetectionResult& result) const;

private:
    cv::CascadeClassifier face_detector_;
    cv::Ptr<cv::BackgroundSubtractor> motion_detector_ = cv::createBackgroundSubtractorMOG2(500, 32.0, false);
};

std::string resolveCascadePath(const std::string& user_path);
cv::Rect scaleRect(const cv::Rect& rect, double factor);

} // namespace live_face_tracker
