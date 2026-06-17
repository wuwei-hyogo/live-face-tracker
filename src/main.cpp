#include "live_face_tracker/tracker.hpp"

#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

#include <algorithm>
#include <iostream>
#include <optional>
#include <string>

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

} // namespace

int main(int argc, char** argv) {
    const auto parsed_options = parse_args(argc, argv);
    if (!parsed_options.has_value()) {
        return 0;
    }
    const auto options = parsed_options.value();

    live_face_tracker::Tracker tracker;
    const auto cascade_path = live_face_tracker::resolveCascadePath(options.cascade_path);
    if (cascade_path.empty() || !tracker.loadCascade(cascade_path)) {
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
    live_face_tracker::DetectionOptions detection_options;
    detection_options.scale = options.scale;
    detection_options.detect_motion = options.detect_motion;

    while (true) {
        camera >> frame;
        if (frame.empty()) {
            std::cerr << "Camera returned an empty frame.\n";
            break;
        }

        const auto result = tracker.detect(frame, detection_options);
        tracker.drawDetections(frame, result);

        const std::string status = "faces: " + std::to_string(result.faces.size())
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
