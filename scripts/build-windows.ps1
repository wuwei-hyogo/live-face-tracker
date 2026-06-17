param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Release"
)

$ErrorActionPreference = "Stop"

cmake --preset windows-msvc-opencv
cmake --build --preset windows-msvc-opencv-release --config $Configuration
