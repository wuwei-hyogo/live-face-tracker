# 使用说明

Live Face Tracker 运行后会打开一个桌面摄像头窗口。

## 在当前 Windows 工作区运行

```powershell
.\build-msvc\Release\live_face_tracker.exe --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

## 参数

```text
--camera <index>     打开的摄像头编号。默认：0
--cascade <path>     haarcascade_frontalface_default.xml 的路径
--scale <value>      检测缩放比例，范围 0.25-1.0。默认：0.5
--no-motion          关闭活动物体检测框
--help               显示帮助
```

## 示例

使用第二个摄像头：

```powershell
.\build-msvc\Release\live_face_tracker.exe --camera 1 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

提高检测精度：

```powershell
.\build-msvc\Release\live_face_tracker.exe --scale 0.75 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

关闭活动物体检测：

```powershell
.\build-msvc\Release\live_face_tracker.exe --no-motion --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

## 控制

- 按 `q` 退出。
- 按 `Esc` 退出。

## 检测效果

绿色框表示人脸。

橙色框表示运动区域。运动检测基于背景减除法，启动前几帧可能会有少量噪声，等待几秒后会更稳定。
