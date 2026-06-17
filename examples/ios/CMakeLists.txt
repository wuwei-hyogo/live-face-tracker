cmake_minimum_required(VERSION 3.22)

project(LiveFaceTrackerIOSDemo LANGUAGES CXX OBJCXX)

if(NOT IOS)
    message(FATAL_ERROR "Configure this demo with the iOS toolchain, for example cmake -S examples/ios -B build/ios-demo -G Xcode -DCMAKE_TOOLCHAIN_FILE=../../cmake/ios.toolchain.cmake -DOpenCV_DIR=/path/to/opencv")
endif()

set(LIVE_FACE_TRACKER_BUILD_DESKTOP OFF CACHE BOOL "" FORCE)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/../.. live_face_tracker_core_build)

add_executable(LiveFaceTrackerIOSDemo MACOSX_BUNDLE
    src/AppDelegate.mm
    src/ViewController.mm
    src/main.mm
)

target_include_directories(LiveFaceTrackerIOSDemo PRIVATE src)
target_link_libraries(LiveFaceTrackerIOSDemo
    PRIVATE
        live_face_tracker_core
        "-framework UIKit"
        "-framework AVFoundation"
        "-framework CoreVideo"
        "-framework CoreMedia"
        "-framework QuartzCore"
)

set_target_properties(LiveFaceTrackerIOSDemo PROPERTIES
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_LIST_DIR}/Info.plist"
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "org.livefacetracker.iosdemo"
    XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED "NO"
)
