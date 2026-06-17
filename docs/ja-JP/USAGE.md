# 使い方

Live Face Tracker は、起動するとデスクトップのカメラウィンドウを開きます。

## この Windows ワークスペースで実行

```powershell
.\build-msvc\Release\live_face_tracker.exe --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

## オプション

```text
--camera <index>     使用するカメラ番号。既定値: 0
--cascade <path>     haarcascade_frontalface_default.xml のパス
--scale <value>      検出スケール。0.25-1.0。既定値: 0.5
--no-motion          動く物体の検出矩形を無効化
--help               ヘルプを表示
```

## 例

2 番目のカメラを使う：

```powershell
.\build-msvc\Release\live_face_tracker.exe --camera 1 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

検出精度を上げる：

```powershell
.\build-msvc\Release\live_face_tracker.exe --scale 0.75 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

動く物体の検出を無効にする：

```powershell
.\build-msvc\Release\live_face_tracker.exe --no-motion --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

## 操作

- `q` で終了。
- `Esc` で終了。

## 検出表示

緑色の矩形は顔を示します。

オレンジ色の矩形は動く領域を示します。背景差分を使うため、起動直後の数フレームは少し不安定になることがあります。
