# Installation

This guide explains how to prepare the C++ and OpenCV environment and build Live Face Tracker.

## Windows

The current workspace is configured for this local setup:

- Visual Studio 2022 Community
- CMake 3.29+
- OpenCV 4.10.0 installed at `C:\opencv\opencv`
- OpenCV CMake config at `C:\opencv\opencv\build\x64\vc16\lib`

Build with the included preset:

```powershell
cmake --preset windows-msvc-opencv
cmake --build --preset windows-msvc-opencv-release
```

The executable is created at:

```text
build-msvc\Release\live_face_tracker.exe
```

The build copies OpenCV runtime DLLs into the same output directory.

## Windows With A Different OpenCV Path

If OpenCV is installed somewhere else, either edit `CMakePresets.json` or configure manually:

```powershell
cmake -S . -B build-msvc -G "Visual Studio 17 2022" -A x64 -DOpenCV_DIR="C:\path\to\opencv\build\x64\vc16\lib"
cmake --build build-msvc --config Release
```

`OpenCV_DIR` must point to the folder containing `OpenCVConfig.cmake`.

## Linux

Install OpenCV development packages with your package manager, then build:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The executable is usually:

```text
build/live_face_tracker
```

## macOS

With Homebrew:

```bash
brew install opencv cmake
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

If CMake cannot find OpenCV, pass `OpenCV_DIR` to the OpenCV CMake package directory.

## Verify OpenCV

CMake should print a line similar to:

```text
Found OpenCV: ... found version "4.x.x"
```

If it does not, see [Troubleshooting](TROUBLESHOOTING.md).
