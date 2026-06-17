#!/usr/bin/env bash
set -euo pipefail

if [[ -z "${ANDROID_NDK_HOME:-}" ]]; then
  echo "ANDROID_NDK_HOME must point to the Android NDK directory." >&2
  exit 1
fi

if [[ -z "${OpenCV_DIR:-}" ]]; then
  echo "OpenCV_DIR must point to OpenCV's Android OpenCVConfig.cmake directory." >&2
  echo "Example: export OpenCV_DIR=/path/to/OpenCV-android-sdk/sdk/native/jni" >&2
  exit 1
fi

cmake --preset android-arm64 -DOpenCV_DIR="${OpenCV_DIR}"
cmake --build --preset android-arm64
