# モバイル Demo

このリポジトリには Android と iOS のネイティブ Demo App が含まれています。

## Android Demo

場所：

```text
examples/android
```

Demo で使用するもの：

- Kotlin
- Camera2
- JNI
- CMake
- OpenCV Android SDK
- `live_face_tracker_core`

実行前に `haarcascade_frontalface_default.xml` を次の場所へコピーしてください。

```text
examples/android/app/src/main/assets/
```

`examples/android` でビルドします。

```bash
./gradlew assembleDebug -PopencvDir=/path/to/OpenCV-android-sdk/sdk/native/jni
```

アプリはカメラフレームを取得し、NV21 データを JNI に渡し、`cv::Mat` に変換して `live_face_tracker::Tracker` を呼び出します。検出矩形は Android のネイティブ overlay に描画されます。

## iOS Demo

場所：

```text
examples/ios
```

Demo で使用するもの：

- UIKit
- AVFoundation
- Objective-C++
- CMake + Xcode generator
- iOS 向け OpenCV
- `live_face_tracker_core`

実行前に `haarcascade_frontalface_default.xml` を App bundle リソースに追加してください。プレースホルダーは次にあります。

```text
examples/ios/Resources/README.md
```

macOS で設定とビルドを行います。

```bash
cmake -S examples/ios -B build/ios-demo -G Xcode \
  -DCMAKE_TOOLCHAIN_FILE=cmake/ios.toolchain.cmake \
  -DOpenCV_DIR=/path/to/opencv-ios

cmake --build build/ios-demo --config Release
```

アプリは `AVCaptureVideoDataOutput` で BGRA フレームを取得し、`cv::Mat` に変換して `live_face_tracker::Tracker` を呼び出します。検出矩形は UIKit overlay に描画されます。

## メモ

モバイル Demo は統合の参考実装です。本番アプリでは、画面回転、モデルのバンドル、署名、リリース設定、プラットフォーム別の性能調整を追加してください。
