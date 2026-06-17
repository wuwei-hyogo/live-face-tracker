# 安装说明

本文说明如何准备 C++ 与 OpenCV 环境，并构建 Live Face Tracker。

## Windows

当前工作区已经按以下环境配置：

- Visual Studio 2022 Community
- CMake 3.29+
- OpenCV 4.10.0，路径为 `C:\opencv\opencv`
- OpenCV CMake 配置目录为 `C:\opencv\opencv\build\x64\vc16\lib`

使用内置 preset 构建：

```powershell
cmake --preset windows-msvc-opencv
cmake --build --preset windows-msvc-opencv-release
```

可执行文件会生成在：

```text
build-msvc\Release\live_face_tracker.exe
```

构建完成后，项目会自动把 OpenCV 运行时 DLL 复制到输出目录。

## OpenCV 路径不同的情况

如果 OpenCV 安装在其他位置，可以修改 `CMakePresets.json`，或手动指定：

```powershell
cmake -S . -B build-msvc -G "Visual Studio 17 2022" -A x64 -DOpenCV_DIR="C:\path\to\opencv\build\x64\vc16\lib"
cmake --build build-msvc --config Release
```

`OpenCV_DIR` 必须指向包含 `OpenCVConfig.cmake` 的目录。

## Linux

安装 OpenCV 开发包后构建：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## macOS

使用 Homebrew：

```bash
brew install opencv cmake
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

如果 CMake 找不到 OpenCV，请显式传入 `OpenCV_DIR`。
