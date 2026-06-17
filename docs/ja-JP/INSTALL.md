# インストール

この文書では、C++ と OpenCV の環境を準備し、Live Face Tracker をビルドする方法を説明します。

## Windows

このワークスペースは以下の環境で設定済みです。

- Visual Studio 2022 Community
- CMake 3.29+
- OpenCV 4.10.0: `C:\opencv\opencv`
- OpenCV CMake 設定: `C:\opencv\opencv\build\x64\vc16\lib`

付属の preset でビルドします。

```powershell
cmake --preset windows-msvc-opencv
cmake --build --preset windows-msvc-opencv-release
```

実行ファイルは次の場所に生成されます。

```text
build-msvc\Release\live_face_tracker.exe
```

ビルド後、OpenCV の実行時 DLL は出力ディレクトリへ自動コピーされます。

## OpenCV のパスが異なる場合

`CMakePresets.json` を編集するか、手動で指定します。

```powershell
cmake -S . -B build-msvc -G "Visual Studio 17 2022" -A x64 -DOpenCV_DIR="C:\path\to\opencv\build\x64\vc16\lib"
cmake --build build-msvc --config Release
```

`OpenCV_DIR` は `OpenCVConfig.cmake` を含むディレクトリを指す必要があります。

## Linux

OpenCV の開発パッケージをインストールしてからビルドします。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## macOS

Homebrew を使う場合：

```bash
brew install opencv cmake
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

CMake が OpenCV を見つけられない場合は、`OpenCV_DIR` を指定してください。
