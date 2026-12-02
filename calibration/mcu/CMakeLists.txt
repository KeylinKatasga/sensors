add_library(sensors_mcu STATIC
        serial/src/serial.cc
        serial/src/impl/unix.cc)
target_include_directories(sensors_mcu PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}/serial/include")
