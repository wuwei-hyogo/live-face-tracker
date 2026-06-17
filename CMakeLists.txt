cmake_minimum_required(VERSION 3.16)

project(live_face_tracker
    VERSION 0.1.0
    DESCRIPTION "Real-time camera face detection and tracking demo built with C++ and OpenCV"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV REQUIRED COMPONENTS core imgproc objdetect video videoio highgui)

add_executable(live_face_tracker
    src/main.cpp
)

target_link_libraries(live_face_tracker PRIVATE ${OpenCV_LIBS})
target_include_directories(live_face_tracker PRIVATE ${OpenCV_INCLUDE_DIRS})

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

if(MSVC)
    target_compile_options(live_face_tracker PRIVATE /W4)
else()
    target_compile_options(live_face_tracker PRIVATE -Wall -Wextra -pedantic)
endif()

install(TARGETS live_face_tracker RUNTIME DESTINATION bin)
