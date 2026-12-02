cmake_minimum_required(VERSION 3.16)
project(sensors LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT OpenCV_DIR AND NOT CMAKE_PREFIX_PATH)
        list(PREPEND CMAKE_PREFIX_PATH "$ENV{HOME}/.local/opencv-5.1.0-calib")
endif()
find_package(OpenCV 5 REQUIRED COMPONENTS core imgproc imgcodecs objdetect calib)
find_library(GXIAPI_LIBRARY NAMES gxiapi REQUIRED)

add_subdirectory(tools/parameter)
add_subdirectory(sensors/camera/gx_camera)
add_subdirectory(calibration/mcu)
add_subdirectory(calibration)
