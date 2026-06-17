# Live Face Tracker

Languages: [English](README.md) | [中文](README.zh-CN.md) | [日本語](README.ja-JP.md)

Live Face Tracker is a C++17 and OpenCV desktop demo for real-time camera capture, moving-object detection, and face-box tracking.

The application opens a local camera, detects faces with an OpenCV Haar cascade model, marks moving regions with background subtraction, and draws boxes that follow the detected targets frame by frame.

## Features

- Real-time camera preview
- Face detection and tracking boxes
- Moving-object detection boxes
- Multiple faces in one frame
- Adjustable camera index and detection scale
- Local-only processing with no frame upload or storage
- CMake-based build for Windows, Linux, and macOS
- Core-library build path for Android and iOS integration

## Quick Start

This workspace is already configured for Windows with OpenCV at `C:\opencv\opencv`.

```powershell
cmake --preset windows-msvc-opencv
cmake --build --preset windows-msvc-opencv-release
.\build-msvc\Release\live_face_tracker.exe --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

Press `q` or `Esc` to quit.

## Documentation

- [Installation](docs/INSTALL.md)
- [Cross-platform Builds](docs/CROSS_PLATFORM.md)
- [Mobile Demos](docs/MOBILE_DEMOS.md)
- [Usage](docs/USAGE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Troubleshooting](docs/TROUBLESHOOTING.md)
- [Privacy](docs/PRIVACY.md)
- [Chinese Docs](docs/zh-CN/README.md)
- [Japanese Docs](docs/ja-JP/README.md)
- [Contributing](CONTRIBUTING.md)
- [Security](SECURITY.md)
- [Changelog](CHANGELOG.md)

## Requirements

- C++17 compiler
- CMake 3.16+
- OpenCV 4.x with `core`, `imgproc`, `objdetect`, `video`, `videoio`, and `highgui`
- A camera supported by OpenCV

## Command Options

```text
--camera <index>     Camera index to open. Default: 0
--cascade <path>     Path to haarcascade_frontalface_default.xml
--scale <value>      Detection scale, 0.25-1.0. Default: 0.5
--no-motion          Disable moving-object detection boxes
--help               Show help
```

## Project Status

This is an early open-source demo intended for learning, prototyping, and extension. It is not a production biometric identification system.

## License

BSD Zero Clause License. See [LICENSE](LICENSE).
