#!/usr/bin/env bash
set -euo pipefail

if [[ "$(uname -s)" != "Darwin" ]]; then
  echo "iOS builds require macOS with Xcode installed." >&2
  exit 1
fi

if [[ -z "${OpenCV_DIR:-}" ]]; then
  echo "OpenCV_DIR must point to OpenCV's iOS OpenCVConfig.cmake directory." >&2
  echo "Example: export OpenCV_DIR=/path/to/opencv2.framework" >&2
  exit 1
fi

cmake --preset ios-arm64 -DOpenCV_DIR="${OpenCV_DIR}"
cmake --build --preset ios-arm64-release
