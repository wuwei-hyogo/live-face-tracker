# クロスプラットフォームビルド

Live Face Tracker は 2 つのターゲットに分かれています。

- `live_face_tracker_core`: 再利用可能な C++ 検出コアライブラリ。
- `live_face_tracker`: デスクトップ向けカメラプレビュー実行ファイル。

Android と iOS では、既定でコアライブラリのみをビルドします。モバイルアプリでは、カメラ入力、権限、UI をネイティブ層で実装し、フレームを C++ コアライブラリへ渡します。

## ビルドスクリプト

```text
scripts/build-windows.ps1
scripts/build-linux.sh
scripts/build-android.sh
scripts/build-ios.sh
```

## Linux

必要環境：

- CMake
- Ninja
- C++17 コンパイラ
- OpenCV 開発パッケージ

ビルド：

```bash
./scripts/build-linux.sh
```

同等のコマンド：

```bash
cmake --preset linux-release
cmake --build --preset linux-release
```

Linux ではデスクトップ実行ファイルとコアライブラリをビルドします。

## Android

必要環境：

- Android NDK
- CMake
- Ninja
- OpenCV Android SDK

環境変数：

```bash
export ANDROID_NDK_HOME=/path/to/android-ndk
export OpenCV_DIR=/path/to/OpenCV-android-sdk/sdk/native/jni
```

ビルド：

```bash
./scripts/build-android.sh
```

同等のコマンド：

```bash
cmake --preset android-arm64 -DOpenCV_DIR="$OpenCV_DIR"
cmake --build --preset android-arm64
```

出力は `arm64-v8a` 向けの `live_face_tracker_core` ネイティブライブラリです。

## iOS

必要環境：

- macOS
- Xcode
- CMake
- iOS 向け OpenCV

環境変数：

```bash
export OpenCV_DIR=/path/to/opencv/ios/cmake-or-framework
```

ビルド：

```bash
./scripts/build-ios.sh
```

同等のコマンド：

```bash
cmake --preset ios-arm64 -DOpenCV_DIR="$OpenCV_DIR"
cmake --build --preset ios-arm64-release
```

出力は iOS arm64 向けの `live_face_tracker_core` ライブラリです。

## モバイル統合メモ

コアライブラリは `cv::Mat` フレームを受け取り、検出矩形を返します。Android と iOS ではカメラ、権限、UI の実装が異なるため、このリポジトリでは `examples/android` と `examples/ios` にネイティブ Demo App を提供しています。

推奨される統合手順：

1. ネイティブアプリ層でカメラフレームを取得する。
2. フレームを `cv::Mat` に変換する。
3. `haarcascade_frontalface_default.xml` を読み込む。
4. `live_face_tracker::Tracker::detect` を呼び出す。
5. アプリの UI 層で検出矩形を描画する。

実行可能なサンプル構成については、[モバイル Demo](MOBILE_DEMOS.md)を参照してください。

## 現在のプラットフォーム表

| プラットフォーム | ターゲット | 状態 |
| --- | --- | --- |
| Windows | デスクトップ実行ファイル + コアライブラリ | このワークスペースで検証済み |
| Linux | デスクトップ実行ファイル + コアライブラリ | CMake preset とスクリプトを提供 |
| Android | コアライブラリ | クロスコンパイル preset とスクリプトを提供 |
| iOS | コアライブラリ | Xcode preset とスクリプトを提供 |
