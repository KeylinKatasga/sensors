add_library(sensors_gx_camera STATIC camera.cpp gx_camera.cpp processor.cpp)
target_include_directories(sensors_gx_camera PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(sensors_gx_camera PUBLIC
        sensors_parameter "${GXIAPI_LIBRARY}" ${OpenCV_LIBS})
