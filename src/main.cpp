#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/video/background_segm.hpp>
#include <opencv2/videoio.hpp>

#include <algorithm>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

namespace {

struct AppOptions {
    int camera_index = 0;
    double scale = 0.5;
    bool detect_motion = true;
    std::string cascade_path;
};

void print_usage(const char* program) {
    std::cout
        << "Usage: " << program << " [options]\n\n"
        << "Options:\n"
        << "  --camera <index>     Camera index to open. Default: 0\n"
        << "  --cascade <path>     Path to haarcascade_frontalface_default.xml\n"
        << "  --scale <value>      Detection scale, 0.25-1.0. Default: 0.5\n"
        << "  --no-motion          Disable moving-object detection boxes\n"
        << "  --help               Show this help message\n\n"
        << "Controls:\n"
        << "  q or Esc             Quit\n";
}

std::optional<AppOptions> parse_args(int argc, char** argv) {
    AppOptions options;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return std::nullopt;
        }

        if (arg == "--camera" && i + 1 < argc) {
            options.camera_index = std::stoi(argv[++i]);
            continue;
        }

        if (arg == "--cascade" && i + 1 < argc) {
            options.cascade_path = argv[++i];
            continue;
        }

        if (arg == "--scale" && i + 1 < argc) {
            options.scale = std::stod(argv[++i]);
            options.scale = std::clamp(options.scale, 0.25, 1.0);
            continue;
        }

        if (arg == "--no-motion") {
            options.detect_motion = false;
            continue;
        }

        std::cerr << "Unknown or incomplete option: " << arg << "\n\n";
        print_usage(argv[0]);
        return std::nullopt;
    }

    return options;
}

std::string resolve_cascade_path(const std::string& user_path) {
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

cv::Rect scale_rect(const cv::Rect& rect, double factor) {
    return cv::Rect{
        static_cast<int>(rect.x / factor),
        static_cast<int>(rect.y / factor),
        static_cast<int>(rect.width / factor),
        static_cast<int>(rect.height / factor),
    };
}

void draw_face_box(cv::Mat& frame, const cv::Rect& face, std::size_t index) {
    const cv::Scalar color(40, 220, 90);
    const int thickness = 2;

    cv::rectangle(frame, face, color, thickness);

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

void draw_motion_boxes(cv::Mat& frame, const std::vector<std::vector<cv::Point>>& contours) {
    const cv::Scalar color(70, 170, 255);

    for (const auto& contour : contours) {
        const double area = cv::contourArea(contour);
        if (area < 1200.0) {
            continue;
        }

        const cv::Rect box = cv::boundingRect(contour);
        const double frame_area = static_cast<double>(frame.cols * frame.rows);
        if (box.area() > frame_area * 0.70) {
            continue;
        }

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
}

} // namespace

int main(int argc, char** argv) {
    const auto parsed_options = parse_args(argc, argv);
    if (!parsed_options.has_value()) {
        return 0;
    }
    const auto options = parsed_options.value();

    cv::CascadeClassifier face_detector;
    const auto cascade_path = resolve_cascade_path(options.cascade_path);
    if (cascade_path.empty() || !face_detector.load(cascade_path)) {
        std::cerr
            << "Failed to load face cascade model.\n"
            << "Pass a valid model path with --cascade <path>.\n"
            << "Common file name: haarcascade_frontalface_default.xml\n";
        return 1;
    }

    cv::VideoCapture camera(options.camera_index);
    if (!camera.isOpened()) {
        std::cerr << "Failed to open camera index " << options.camera_index << ".\n";
        return 1;
    }

    camera.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
    camera.set(cv::CAP_PROP_FRAME_HEIGHT, 720);

    const std::string window_name = "Live Face Tracker";
    cv::namedWindow(window_name, cv::WINDOW_NORMAL);

    cv::Mat frame;
    cv::Mat resized;
    cv::Mat gray;
    cv::Mat motion_mask;
    cv::Ptr<cv::BackgroundSubtractor> motion_detector = cv::createBackgroundSubtractorMOG2(500, 32.0, false);

    while (true) {
        camera >> frame;
        if (frame.empty()) {
            std::cerr << "Camera returned an empty frame.\n";
            break;
        }

        cv::resize(frame, resized, cv::Size(), options.scale, options.scale, cv::INTER_LINEAR);
        cv::cvtColor(resized, gray, cv::COLOR_BGR2GRAY);
        cv::equalizeHist(gray, gray);

        std::vector<cv::Rect> faces;
        face_detector.detectMultiScale(
            gray,
            faces,
            1.1,
            5,
            cv::CASCADE_SCALE_IMAGE,
            cv::Size(40, 40)
        );

        for (std::size_t i = 0; i < faces.size(); ++i) {
            draw_face_box(frame, scale_rect(faces[i], options.scale), i);
        }

        if (options.detect_motion) {
            motion_detector->apply(frame, motion_mask);
            cv::threshold(motion_mask, motion_mask, 200, 255, cv::THRESH_BINARY);
            cv::erode(motion_mask, motion_mask, cv::Mat(), cv::Point(-1, -1), 1);
            cv::dilate(motion_mask, motion_mask, cv::Mat(), cv::Point(-1, -1), 3);

            std::vector<std::vector<cv::Point>> contours;
            cv::findContours(motion_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
            draw_motion_boxes(frame, contours);
        }

        const std::string status = "faces: " + std::to_string(faces.size())
            + " | motion: " + std::string(options.detect_motion ? "on" : "off")
            + " | q/Esc to quit";
        cv::putText(
            frame,
            status,
            cv::Point(16, 32),
            cv::FONT_HERSHEY_SIMPLEX,
            0.8,
            cv::Scalar(255, 255, 255),
            2,
            cv::LINE_AA
        );

        cv::imshow(window_name, frame);
        const int key = cv::waitKey(1);
        if (key == 27 || key == 'q' || key == 'Q') {
            break;
        }
    }

    return 0;
}
