cmake_minimum_required(VERSION 3.22)

project(live_face_tracker_android_demo LANGUAGES CXX)

if(NOT OpenCV_DIR)
    message(FATAL_ERROR "Pass -DOpenCV_DIR=/path/to/OpenCV-android-sdk/sdk/native/jni")
endif()

set(LIVE_FACE_TRACKER_BUILD_DESKTOP OFF CACHE BOOL "" FORCE)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/../../../../../.. live_face_tracker_core_build)

add_library(live_face_tracker_jni SHARED
    native-lib.cpp
)

target_link_libraries(live_face_tracker_jni
    PRIVATE
        live_face_tracker_core
        log
)
