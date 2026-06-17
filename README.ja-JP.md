# Live Face Tracker

言語: [English](README.md) | [中文](README.zh-CN.md) | [日本語](README.ja-JP.md)

Live Face Tracker は、C++17 と OpenCV で作られたデスクトップ向けデモです。ローカルカメラを開き、動く物体と顔をリアルタイムに検出し、対象に追従する矩形を描画します。

アプリケーションは OpenCV の Haar cascade モデルで顔を検出し、背景差分で動く領域を検出します。検出結果は各フレーム上に表示されます。

## 機能

- リアルタイムのカメラプレビュー
- 顔検出と追従する矩形表示
- 動く物体の矩形表示
- 複数の顔を同時に検出
- カメラ番号と検出スケールを指定可能
- フレームはローカル処理のみ。アップロードや保存は行いません
- CMake ベースで Windows、Linux、macOS に対応
- Android と iOS 向けのコアライブラリビルドに対応

## クイックスタート

このワークスペースは Windows と `C:\opencv\opencv` の OpenCV パスで設定済みです。

```powershell
cmake --preset windows-msvc-opencv
cmake --build --preset windows-msvc-opencv-release
.\build-msvc\Release\live_face_tracker.exe --cascade C:\opencv\opencv\build\etc\haarcascades\haarcascade_frontalface_default.xml
```

終了するには `q` または `Esc` を押します。

## ドキュメント

- [インストール](docs/ja-JP/INSTALL.md)
- [クロスプラットフォームビルド](docs/ja-JP/CROSS_PLATFORM.md)
- [モバイル Demo](docs/ja-JP/MOBILE_DEMOS.md)
- [使い方](docs/ja-JP/USAGE.md)
- [アーキテクチャ](docs/ja-JP/ARCHITECTURE.md)
- [トラブルシューティング](docs/ja-JP/TROUBLESHOOTING.md)
- [プライバシー](docs/ja-JP/PRIVACY.md)
- [Contributing](CONTRIBUTING.md)
- [Security](SECURITY.md)
- [Changelog](CHANGELOG.md)

## 必要環境

- C++17 コンパイラ
- CMake 3.16+
- `core`、`imgproc`、`objdetect`、`video`、`videoio`、`highgui` を含む OpenCV 4.x
- OpenCV が扱えるカメラ

## コマンドオプション

```text
--camera <index>     使用するカメラ番号。既定値: 0
--cascade <path>     haarcascade_frontalface_default.xml のパス
--scale <value>      検出スケール。0.25-1.0。既定値: 0.5
--no-motion          動く物体の検出矩形を無効化
--help               ヘルプを表示
```

## プロジェクトの状態

これは学習、プロトタイピング、拡張を目的とした初期段階のオープンソースデモです。本番向けの生体認証システムではありません。

## ライセンス

BSD Zero Clause License。詳細は [LICENSE](LICENSE) を参照してください。
