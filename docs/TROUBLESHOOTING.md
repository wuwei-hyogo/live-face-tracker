# Troubleshooting

## CMake Cannot Find OpenCV

Error:

```text
Could not find a package configuration file provided by "OpenCV"
```

Fix:

Pass `OpenCV_DIR` to the folder containing `OpenCVConfig.cmake`.

On this Windows workspace:

```powershell
cmake --preset windows-msvc-opencv
```

Manual example:

```powershell
cmake -S . -B build-msvc -G "Visual Studio 17 2022" -A x64 -DOpenCV_DIR="C:\opencv\opencv\build\x64\vc16\lib"
```

## Camera Cannot Open

Error:

```text
Failed to open camera index 0.
```

Try another camera index:

```powershell
.\build-msvc\Release\live_face_tracker.exe --camera 1 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

Also check that no other app is using the camera.

## Face Cascade Cannot Load

Error:

```text
Failed to load face cascade model.
```

Pass the cascade file explicitly:

```powershell
.\build-msvc\Release\live_face_tracker.exe --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

## DLL Missing On Windows

If Windows reports that an OpenCV DLL is missing, rebuild with the provided CMake preset. The project copies OpenCV runtime DLLs after build:

```powershell
cmake --build --preset windows-msvc-opencv-release
```

## Motion Boxes Are Too Noisy

Motion detection uses background subtraction. At startup, the background model needs a few frames to stabilize.

Try:

- Keep the camera still for a few seconds.
- Improve lighting.
- Run with `--no-motion` if you only need face boxes.

## Face Detection Is Slow

Lower the detection scale:

```powershell
.\build-msvc\Release\live_face_tracker.exe --scale 0.4 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

Lower values are faster but may miss small faces.
