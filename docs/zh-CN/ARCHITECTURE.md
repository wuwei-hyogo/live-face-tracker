# 架构说明

可复用检测逻辑位于 `src/tracker.cpp` 和 `include/live_face_tracker/tracker.hpp`。桌面摄像头程序位于 `src/main.cpp`。

## 处理流程

```text
摄像头帧
  -> 缩放用于人脸检测
  -> 转换为灰度图
  -> 直方图均衡化
  -> Haar 级联人脸检测
  -> 背景减除检测运动区域
  -> 绘制框和标签
  -> 显示画面
```

## 主要模块

`live_face_tracker_core`

CMake 核心库目标，供桌面、Android 和 iOS 构建使用。

`live_face_tracker`

桌面可执行程序目标。Android 和 iOS 构建会自动关闭该目标。

`AppOptions`

保存命令行参数，例如摄像头编号、级联模型路径、检测缩放比例和运动检测开关。

`parse_args`

解析命令行参数。

`resolve_cascade_path`

查找 Haar 级联模型。优先使用 `--cascade` 指定路径，然后尝试常见 OpenCV 示例路径。

`draw_face_box`

绘制绿色人脸框和标签。

`draw_motion_boxes`

根据轮廓结果绘制运动区域框。

`main`

初始化 OpenCV、打开摄像头、执行主循环并处理退出。

`Tracker`

加载人脸级联模型，执行人脸和运动检测，并绘制检测框。

## 使用的 OpenCV 模块

- `core`：OpenCV 基础数据结构
- `imgproc`：图像缩放、灰度转换、直方图均衡、阈值、形态学和轮廓
- `objdetect`：Haar 级联人脸检测器
- `video`：背景减除
- `videoio`：摄像头捕获
- `highgui`：窗口显示和键盘输入
