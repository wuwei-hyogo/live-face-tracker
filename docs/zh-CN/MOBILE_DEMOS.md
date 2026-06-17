# 移动端 Demo

仓库包含 Android 和 iOS 原生 Demo App。

## Android Demo

位置：

```text
examples/android
```

Demo 使用：

- Kotlin
- Camera2
- JNI
- CMake
- OpenCV Android SDK
- `live_face_tracker_core`

运行前，将 `haarcascade_frontalface_default.xml` 复制到：

```text
examples/android/app/src/main/assets/
```

在 `examples/android` 目录构建：

```bash
./gradlew assembleDebug -PopencvDir=/path/to/OpenCV-android-sdk/sdk/native/jni
```

App 会采集摄像头帧，将 NV21 数据传给 JNI，转换为 `cv::Mat`，调用 `live_face_tracker::Tracker`，再在 Android 原生 overlay 中绘制检测框。

## iOS Demo

位置：

```text
examples/ios
```

Demo 使用：

- UIKit
- AVFoundation
- Objective-C++
- CMake + Xcode generator
- iOS 版 OpenCV
- `live_face_tracker_core`

运行前，将 `haarcascade_frontalface_default.xml` 加入 App bundle 资源。占位说明位于：

```text
examples/ios/Resources/README.md
```

在 macOS 上配置和构建：

```bash
cmake -S examples/ios -B build/ios-demo -G Xcode \
  -DCMAKE_TOOLCHAIN_FILE=cmake/ios.toolchain.cmake \
  -DOpenCV_DIR=/path/to/opencv-ios

cmake --build build/ios-demo --config Release
```

App 会通过 `AVCaptureVideoDataOutput` 采集 BGRA 帧，转换为 `cv::Mat`，调用 `live_face_tracker::Tracker`，并在 UIKit overlay 中绘制检测框。

## 说明

移动端 Demo 是接入参考。生产级 App 还应补充设备旋转、模型打包、应用签名、发布构建配置和平台性能优化。
