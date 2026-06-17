# Usage

Live Face Tracker runs as a desktop camera window.

## Run On This Windows Workspace

```powershell
.\build-msvc\Release\live_face_tracker.exe --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

## Run With Defaults

```powershell
.\build-msvc\Release\live_face_tracker.exe
```

This works when OpenCV can locate `haarcascade_frontalface_default.xml` automatically.

## Options

```text
--camera <index>     Camera index to open. Default: 0
--cascade <path>     Path to haarcascade_frontalface_default.xml
--scale <value>      Detection scale, 0.25-1.0. Default: 0.5
--no-motion          Disable moving-object detection boxes
--help               Show help
```

## Examples

Use the second camera:

```powershell
.\build-msvc\Release\live_face_tracker.exe --camera 1 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

Use a higher detection scale for better face accuracy:

```powershell
.\build-msvc\Release\live_face_tracker.exe --scale 0.75 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

Disable moving-object boxes:

```powershell
.\build-msvc\Release\live_face_tracker.exe --no-motion --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

## Controls

- Press `q` to quit.
- Press `Esc` to quit.

## Detection Behavior

Green boxes mark detected faces.

Orange boxes mark regions where motion is detected. Motion detection is based on background subtraction, so the first few frames may be noisy while the model learns the scene.
