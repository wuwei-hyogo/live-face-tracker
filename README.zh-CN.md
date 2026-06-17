# Live Face Tracker

语言：[English](README.md) | [中文](README.zh-CN.md) | [日本語](README.ja-JP.md)

Live Face Tracker 是一个基于 C++17 和 OpenCV 的桌面演示项目，用于实时调用摄像头、检测活动物体，并对人脸绘制跟随移动的识别框。

程序会打开本机摄像头，使用 OpenCV Haar 级联模型检测人脸，使用背景减除法标出运动区域，并在每一帧中绘制跟随目标移动的框。

## 功能

- 实时摄像头预览
- 人脸检测与跟随框
- 活动物体检测框
- 支持同一画面中的多个人脸
- 可配置摄像头编号与检测缩放比例
- 本地处理，不上传或保存摄像头画面
- 基于 CMake，适用于 Windows、Linux 和 macOS
- 支持 Android 和 iOS 核心库交叉编译，便于接入移动端 App

## 快速开始

当前工作区已经按 Windows + OpenCV 路径 `C:\opencv\opencv` 配置好。

```powershell
cmake --preset windows-msvc-opencv
cmake --build --preset windows-msvc-opencv-release
.\build-msvc\Release\live_face_tracker.exe --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

按 `q` 或 `Esc` 退出。

## 文档

- [安装说明](docs/zh-CN/INSTALL.md)
- [跨平台构建](docs/zh-CN/CROSS_PLATFORM.md)
- [移动端 Demo](docs/zh-CN/MOBILE_DEMOS.md)
- [使用说明](docs/zh-CN/USAGE.md)
- [架构说明](docs/zh-CN/ARCHITECTURE.md)
- [故障排查](docs/zh-CN/TROUBLESHOOTING.md)
- [隐私说明](docs/zh-CN/PRIVACY.md)
- [贡献指南](CONTRIBUTING.md)
- [安全策略](SECURITY.md)
- [更新日志](CHANGELOG.md)

## 要求

- C++17 编译器
- CMake 3.16+
- OpenCV 4.x，并包含 `core`、`imgproc`、`objdetect`、`video`、`videoio`、`highgui`
- OpenCV 支持的摄像头

## 命令参数

```text
--camera <index>     打开的摄像头编号。默认：0
--cascade <path>     haarcascade_frontalface_default.xml 的路径
--scale <value>      检测缩放比例，范围 0.25-1.0。默认：0.5
--no-motion          关闭活动物体检测框
--help               显示帮助
```

## 项目状态

这是一个早期开源演示项目，适合学习、原型验证和二次开发。它不是生产级生物识别系统。

## 许可证

BSD Zero Clause License。详见 [LICENSE](LICENSE)。
