# 故障排查

## CMake 找不到 OpenCV

错误：

```text
Could not find a package configuration file provided by "OpenCV"
```

解决：

将 `OpenCV_DIR` 指向包含 `OpenCVConfig.cmake` 的目录。

当前工作区可直接使用：

```powershell
cmake --preset windows-msvc-opencv
```

## 摄像头无法打开

错误：

```text
Failed to open camera index 0.
```

尝试其他摄像头编号：

```powershell
.\build-msvc\Release\live_face_tracker.exe --camera 1 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

也请确认摄像头没有被其他应用占用。

## 人脸模型无法加载

错误：

```text
Failed to load face cascade model.
```

显式指定模型路径：

```powershell
.\build-msvc\Release\live_face_tracker.exe --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

## Windows 提示缺少 DLL

重新使用 preset 构建，项目会复制 OpenCV 运行时 DLL：

```powershell
cmake --build --preset windows-msvc-opencv-release
```

## 运动检测框太多

背景模型启动时需要几帧稳定。

可以尝试：

- 让摄像头保持静止几秒。
- 改善光照。
- 如果只需要人脸框，使用 `--no-motion`。
