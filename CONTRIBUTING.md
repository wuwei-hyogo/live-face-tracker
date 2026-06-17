# Contributing

Thank you for considering a contribution to Live Face Tracker.

## Development Setup

Follow [docs/INSTALL.md](docs/INSTALL.md) to install CMake, OpenCV, and a C++17 compiler.

On this Windows workspace:

```powershell
cmake --preset windows-msvc-opencv
cmake --build --preset windows-msvc-opencv-release
```

## Before Submitting Changes

Please check:

- The project configures with CMake.
- The project builds successfully.
- The camera window opens on a machine with a supported camera.
- Documentation is updated when behavior or options change.

## Code Style

- Use C++17.
- Prefer small functions with clear names.
- Keep OpenCV processing steps readable.
- Avoid storing camera frames unless a feature explicitly requires it and documents the privacy impact.

## Good First Issues

- Add FPS display.
- Add configurable motion sensitivity.
- Add command-line validation tests.
- Add OpenCV DNN face detection as an optional mode.
- Split `src/main.cpp` into focused modules.
