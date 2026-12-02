add_library(sensors_calibration INTERFACE)
target_include_directories(sensors_calibration INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(sensors_calibration INTERFACE ${OpenCV_LIBS})

add_subdirectory(camera)
