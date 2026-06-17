#include "live_face_tracker/tracker.hpp"

#include <opencv2/imgproc.hpp>

#include <algorithm>

namespace live_face_tracker {
namespace {

void drawFaceBox(cv::Mat& frame, const cv::Rect& face, std::size_t index) {
    const cv::Scalar color(40, 220, 90);

    cv::rectangle(frame, face, color, 2);

    const std::string label = "face " + std::to_string(index + 1);
    int baseline = 0;
    const auto label_size = cv::getTextSize(label, cv::FONT_HERSHEY_SIMPLEX, 0.55, 1, &baseline);
    const int label_top = std::max(face.y - label_size.height - 8, 0);
    const cv::Rect label_bg(face.x, label_top, label_size.width + 10, label_size.height + baseline + 8);

    cv::rectangle(frame, label_bg, color, cv::FILLED);
    cv::putText(
        frame,
        label,
        cv::Point(face.x + 5, label_top + label_size.height + 2),
        cv::FONT_HERSHEY_SIMPLEX,
        0.55,
        cv::Scalar(15, 20, 20),
        1,
        cv::LINE_AA
    );
}

void drawMotionBox(cv::Mat& frame, const cv::Rect& box) {
    const cv::Scalar color(70, 170, 255);
    cv::rectangle(frame, box, color, 2);
    cv::putText(
        frame,
        "motion",
        cv::Point(box.x, std::max(box.y - 8, 16)),
        cv::FONT_HERSHEY_SIMPLEX,
        0.55,
        color,
        2,
        cv::LINE_AA
    );
}

} // namespace

bool Tracker::loadCascade(const std::string& cascade_path) {
    return face_detector_.load(cascade_path);
}

DetectionResult Tracker::detect(const cv::Mat& frame, const DetectionOptions& options) {
    DetectionResult result;
    if (frame.empty()) {
        return result;
    }

    const double scale = std::clamp(options.scale, 0.25, 1.0);

    cv::Mat resized;
    cv::Mat gray;
    cv::resize(frame, resized, cv::Size(), scale, scale, cv::INTER_LINEAR);
    cv::cvtColor(resized, gray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(gray, gray);

    std::vector<cv::Rect> scaled_faces;
    face_detector_.detectMultiScale(
        gray,
        scaled_faces,
        1.1,
        5,
        cv::CASCADE_SCALE_IMAGE,
        cv::Size(40, 40)
    );

    result.faces.reserve(scaled_faces.size());
    for (const auto& face : scaled_faces) {
        result.faces.push_back(scaleRect(face, scale));
    }

    if (options.detect_motion) {
        cv::Mat motion_mask;
        motion_detector_->apply(frame, motion_mask);
        cv::threshold(motion_mask, motion_mask, 200, 255, cv::THRESH_BINARY);
        cv::erode(motion_mask, motion_mask, cv::Mat(), cv::Point(-1, -1), 1);
        cv::dilate(motion_mask, motion_mask, cv::Mat(), cv::Point(-1, -1), 3);

        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(motion_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        const double frame_area = static_cast<double>(frame.cols * frame.rows);
        for (const auto& contour : contours) {
            if (cv::contourArea(contour) < options.min_motion_area) {
                continue;
            }

            const cv::Rect box = cv::boundingRect(contour);
            if (box.area() > frame_area * 0.70) {
                continue;
            }

            result.motion_boxes.push_back(box);
        }
    }

    return result;
}

void Tracker::drawDetections(cv::Mat& frame, const DetectionResult& result) const {
    for (std::size_t i = 0; i < result.faces.size(); ++i) {
        drawFaceBox(frame, result.faces[i], i);
    }

    for (const auto& box : result.motion_boxes) {
        drawMotionBox(frame, box);
    }
}

std::string resolveCascadePath(const std::string& user_path) {
    if (!user_path.empty()) {
        return user_path;
    }

    const std::vector<std::string> candidates = {
        "haarcascade_frontalface_default.xml",
        "data/haarcascade_frontalface_default.xml",
        "models/haarcascade_frontalface_default.xml",
    };

    for (const auto& candidate : candidates) {
        try {
            const auto resolved = cv::samples::findFile(candidate, false, false);
            if (!resolved.empty()) {
                return resolved;
            }
        } catch (const cv::Exception&) {
        }
    }

    return {};
}

cv::Rect scaleRect(const cv::Rect& rect, double factor) {
    return cv::Rect{
        static_cast<int>(rect.x / factor),
        static_cast<int>(rect.y / factor),
        static_cast<int>(rect.width / factor),
        static_cast<int>(rect.height / factor),
    };
}

} // namespace live_face_tracker
