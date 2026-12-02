#ifndef SENSORS_CALIBRATION_HAND_EYE_TASK_H
#define SENSORS_CALIBRATION_HAND_EYE_TASK_H

#include <opencv2/core.hpp>
#include <cstdint>

namespace calibration::hand_eye {

// 同一采样时刻的云台/IMU 位姿与标定板相机位姿；平移统一使用米。
struct Observation {
        std::uint64_t timestamp_us{};
        cv::Mat rotation_base_to_gimbal;
        cv::Mat translation_base_to_gimbal_m;
        cv::Mat rotation_target_to_camera;
        cv::Mat translation_target_to_camera_m;
};

struct Result {
        cv::Mat rotation_camera_to_gimbal;
        cv::Mat translation_camera_to_gimbal_m;
};

} // namespace calibration::hand_eye

#endif
