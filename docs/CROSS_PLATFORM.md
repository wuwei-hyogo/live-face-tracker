# Cross-platform Builds

Live Face Tracker is split into two build targets:

- `live_face_tracker_core`: reusable C++ detection library.
- `live_face_tracker`: desktop camera preview executable.

Android and iOS builds compile the core library only. Mobile apps should provide camera capture, permissions, and UI with their native app layer, then pass frames to the C++ core library.

## Build Scripts

```text
scripts/build-windows.ps1
scripts/build-linux.sh
scripts/build-android.sh
scripts/build-ios.sh
```

## Linux

Requirements:

- CMake
- Ninja
- C++17 compiler
- OpenCV development package

Build:

```bash
./scripts/build-linux.sh
```

Equivalent commands:

```bash
cmake --preset linux-release
cmake --build --preset linux-release
```

Linux builds the desktop executable and the core library.

## Android

Requirements:

- Android NDK
- CMake
- Ninja
- OpenCV Android SDK

Environment variables:

```bash
export ANDROID_NDK_HOME=/path/to/android-ndk
export OpenCV_DIR=/path/to/OpenCV-android-sdk/sdk/native/jni
```

Build:

```bash
./scripts/build-android.sh
```

Equivalent commands:

```bash
cmake --preset android-arm64 -DOpenCV_DIR="$OpenCV_DIR"
cmake --build --preset android-arm64
```

The output is the `live_face_tracker_core` native library for `arm64-v8a`.

## iOS

Requirements:

- macOS
- Xcode
- CMake
- OpenCV built for iOS

Environment variable:

```bash
export OpenCV_DIR=/path/to/opencv/ios/cmake-or-framework
```

Build:

```bash
./scripts/build-ios.sh
```

Equivalent commands:

```bash
cmake --preset ios-arm64 -DOpenCV_DIR="$OpenCV_DIR"
cmake --build --preset ios-arm64-release
```

The output is the `live_face_tracker_core` library for iOS arm64.

## Mobile Integration Notes

The core library accepts `cv::Mat` frames and returns detection rectangles. Android and iOS camera access differs by platform, so the repository ships native demo apps under `examples/android` and `examples/ios` as integration references.

Suggested integration path:

1. Capture camera frames in the native app layer.
2. Convert the frame to `cv::Mat`.
3. Load `haarcascade_frontalface_default.xml`.
4. Call `live_face_tracker::Tracker::detect`.
5. Draw result boxes using the app UI layer.

See [Mobile Demos](MOBILE_DEMOS.md) for runnable sample app structure.

## Current Platform Matrix

| Platform | Target | Status |
| --- | --- | --- |
| Windows | Desktop executable + core library | Verified in this workspace |
| Linux | Desktop executable + core library | CMake preset and script provided |
| Android | Core library | Cross-compile preset and script provided |
| iOS | Core library | Xcode preset and script provided |
