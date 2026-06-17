# トラブルシューティング

## CMake が OpenCV を見つけられない

エラー：

```text
Could not find a package configuration file provided by "OpenCV"
```

対処：

`OpenCV_DIR` を `OpenCVConfig.cmake` があるディレクトリに設定します。

このワークスペースでは次を使えます。

```powershell
cmake --preset windows-msvc-opencv
```

## カメラを開けない

エラー：

```text
Failed to open camera index 0.
```

別のカメラ番号を試してください。

```powershell
.\build-msvc\Release\live_face_tracker.exe --camera 1 --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

他のアプリがカメラを使用していないかも確認してください。

## 顔モデルを読み込めない

エラー：

```text
Failed to load face cascade model.
```

モデルのパスを明示的に指定してください。

```powershell
.\build-msvc\Release\live_face_tracker.exe --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

## Windows で DLL が見つからない

preset で再ビルドしてください。OpenCV の実行時 DLL が出力先にコピーされます。

```powershell
cmake --build --preset windows-msvc-opencv-release
```

## 動体検出の矩形が多すぎる

背景モデルは起動直後に安定するまで少し時間がかかります。

試すこと：

- カメラを数秒静止させる。
- 照明を改善する。
- 顔検出だけが必要なら `--no-motion` を使う。
