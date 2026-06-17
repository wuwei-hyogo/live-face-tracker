cmake_minimum_required(VERSION 3.16)

project(live_face_tracker
    VERSION 0.1.0
    DESCRIPTION "Real-time camera face detection and tracking demo built with C++ and OpenCV"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(LIVE_FACE_TRACKER_BUILD_DESKTOP "Build the desktop camera preview executable" ON)

if(ANDROID OR IOS)
    set(LIVE_FACE_TRACKER_BUILD_DESKTOP OFF CACHE BOOL "Build the desktop camera preview executable" FORCE)
endif()

set(_opencv_components core imgproc objdetect video)

if(LIVE_FACE_TRACKER_BUILD_DESKTOP)
    list(APPEND _opencv_components videoio highgui)
endif()

find_package(OpenCV REQUIRED COMPONENTS ${_opencv_components})

add_library(live_face_tracker_core
    src/tracker.cpp
)

target_link_libraries(live_face_tracker_core PUBLIC ${OpenCV_LIBS})
target_include_directories(live_face_tracker_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${OpenCV_INCLUDE_DIRS}
)

if(LIVE_FACE_TRACKER_BUILD_DESKTOP)
    add_executable(live_face_tracker
        src/main.cpp
    )

    target_link_libraries(live_face_tracker PRIVATE live_face_tracker_core)

    if(WIN32 AND OpenCV_DIR)
    get_filename_component(_opencv_lib_dir "${OpenCV_DIR}" ABSOLUTE)
    get_filename_component(_opencv_vc_dir "${_opencv_lib_dir}" DIRECTORY)
    set(_opencv_bin_dir "${_opencv_vc_dir}/bin")

        if(EXISTS "${_opencv_bin_dir}")
            add_custom_command(TARGET live_face_tracker POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_directory
                    "${_opencv_bin_dir}"
                    "$<TARGET_FILE_DIR:live_face_tracker>"
                COMMENT "Copying OpenCV runtime DLLs"
            )
        endif()
    endif()
endif()

if(MSVC)
    target_compile_options(live_face_tracker_core PRIVATE /W4)
    if(TARGET live_face_tracker)
        target_compile_options(live_face_tracker PRIVATE /W4)
    endif()
else()
    target_compile_options(live_face_tracker_core PRIVATE -Wall -Wextra -pedantic)
    if(TARGET live_face_tracker)
        target_compile_options(live_face_tracker PRIVATE -Wall -Wextra -pedantic)
    endif()
endif()

install(TARGETS live_face_tracker_core
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

if(TARGET live_face_tracker)
    install(TARGETS live_face_tracker RUNTIME DESTINATION bin)
endif()

install(DIRECTORY include/ DESTINATION include)
