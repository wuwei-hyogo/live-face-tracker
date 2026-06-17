# 跨平台构建

Live Face Tracker 被拆分为两个构建目标：

- `live_face_tracker_core`：可复用的 C++ 检测核心库。
- `live_face_tracker`：桌面摄像头预览程序。

Android 和 iOS 默认只编译核心库。移动端 App 需要由原生层负责摄像头、权限和界面，再把图像帧传给 C++ 核心库处理。

## 构建脚本

```text
scripts/build-windows.ps1
scripts/build-linux.sh
scripts/build-android.sh
scripts/build-ios.sh
```

## Linux

要求：

- CMake
- Ninja
- C++17 编译器
- OpenCV 开发包

构建：

```bash
./scripts/build-linux.sh
```

等价命令：

```bash
cmake --preset linux-release
cmake --build --preset linux-release
```

Linux 会构建桌面程序和核心库。

## Android

要求：

- Android NDK
- CMake
- Ninja
- OpenCV Android SDK

环境变量：

```bash
export ANDROID_NDK_HOME=/path/to/android-ndk
export OpenCV_DIR=/path/to/OpenCV-android-sdk/sdk/native/jni
```

构建：

```bash
./scripts/build-android.sh
```

等价命令：

```bash
cmake --preset android-arm64 -DOpenCV_DIR="$OpenCV_DIR"
cmake --build --preset android-arm64
```

输出结果是 `arm64-v8a` 的 `live_face_tracker_core` 原生库。

## iOS

要求：

- macOS
- Xcode
- CMake
- iOS 版 OpenCV

环境变量：

```bash
export OpenCV_DIR=/path/to/opencv/ios/cmake-or-framework
```

构建：

```bash
./scripts/build-ios.sh
```

等价命令：

```bash
cmake --preset ios-arm64 -DOpenCV_DIR="$OpenCV_DIR"
cmake --build --preset ios-arm64-release
```

输出结果是 iOS arm64 的 `live_face_tracker_core` 库。

## 移动端集成说明

核心库接收 `cv::Mat` 帧并返回检测框。Android 和 iOS 的摄像头访问、权限和 UI 差异较大，因此仓库在 `examples/android` 和 `examples/ios` 下提供原生 Demo App 作为接入参考。

建议接入流程：

1. 在原生 App 层采集摄像头帧。
2. 将图像帧转换为 `cv::Mat`。
3. 加载 `haarcascade_frontalface_default.xml`。
4. 调用 `live_face_tracker::Tracker::detect`。
5. 在 App UI 层绘制检测框。

可运行示例结构请参见[移动端 Demo](MOBILE_DEMOS.md)。

## 当前平台矩阵

| 平台 | 目标 | 状态 |
| --- | --- | --- |
| Windows | 桌面程序 + 核心库 | 已在当前工作区验证 |
| Linux | 桌面程序 + 核心库 | 已提供 CMake preset 和脚本 |
| Android | 核心库 | 已提供交叉编译 preset 和脚本 |
| iOS | 核心库 | 已提供 Xcode preset 和脚本 |
