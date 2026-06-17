# Mobile Demos

This repository includes native demo apps for Android and iOS.

## Android Demo

Location:

```text
examples/android
```

The demo uses:

- Kotlin
- Camera2
- JNI
- CMake
- OpenCV Android SDK
- `live_face_tracker_core`

Before running, copy `haarcascade_frontalface_default.xml` into:

```text
examples/android/app/src/main/assets/
```

Build from `examples/android`:

```bash
./gradlew assembleDebug -PopencvDir=/path/to/OpenCV-android-sdk/sdk/native/jni
```

The app captures camera frames, sends NV21 frame data to JNI, converts frames to `cv::Mat`, calls `live_face_tracker::Tracker`, and draws detection boxes in a native Android overlay.

## iOS Demo

Location:

```text
examples/ios
```

The demo uses:

- UIKit
- AVFoundation
- Objective-C++
- CMake with Xcode generator
- OpenCV built for iOS
- `live_face_tracker_core`

Before running, add `haarcascade_frontalface_default.xml` to the app bundle resources. A placeholder note is available at:

```text
examples/ios/Resources/README.md
```

Configure and build on macOS:

```bash
cmake -S examples/ios -B build/ios-demo -G Xcode \
  -DCMAKE_TOOLCHAIN_FILE=cmake/ios.toolchain.cmake \
  -DOpenCV_DIR=/path/to/opencv-ios

cmake --build build/ios-demo --config Release
```

The app captures BGRA frames with `AVCaptureVideoDataOutput`, converts frames to `cv::Mat`, calls `live_face_tracker::Tracker`, and draws detection boxes in a UIKit overlay.

## Notes

The mobile demos are reference integrations. Production apps should add device rotation handling, model bundling, app signing, release build settings, and platform-specific performance tuning.
