# アーキテクチャ

再利用可能な検出ロジックは `src/tracker.cpp` と `include/live_face_tracker/tracker.hpp` にあります。デスクトップカメラアプリは `src/main.cpp` にあります。

## 処理パイプライン

```text
カメラフレーム
  -> 顔検出用にリサイズ
  -> グレースケール変換
  -> ヒストグラム平坦化
  -> Haar cascade による顔検出
  -> 背景差分による動く領域の検出
  -> 矩形とラベルを描画
  -> フレームを表示
```

## 主なコンポーネント

`live_face_tracker_core`

デスクトップ、Android、iOS ビルドで使う CMake のコアライブラリターゲットです。

`live_face_tracker`

デスクトップ実行ファイルターゲットです。Android と iOS では自動的に無効になります。

`AppOptions`

カメラ番号、cascade パス、検出スケール、動体検出の有効状態などのコマンドライン設定を保持します。

`parse_args`

コマンドライン引数を解析します。

`resolve_cascade_path`

Haar cascade モデルを探します。まず `--cascade` で指定されたパスを使い、その後 OpenCV の一般的なサンプルパスを試します。

`draw_face_box`

緑色の顔矩形とラベルを描画します。

`draw_motion_boxes`

輪郭抽出の結果から動く領域の矩形を描画します。

`main`

OpenCV を初期化し、カメラを開き、メインループと終了処理を担当します。

`Tracker`

顔 cascade を読み込み、顔と動体の検出を行い、検出矩形を描画します。

## 使用する OpenCV モジュール

- `core`: OpenCV の基本データ構造
- `imgproc`: リサイズ、グレースケール変換、ヒストグラム平坦化、しきい値処理、モルフォロジー、輪郭
- `objdetect`: Haar cascade 顔検出器
- `video`: 背景差分
- `videoio`: カメラ入力
- `highgui`: ウィンドウ表示とキーボード入力
