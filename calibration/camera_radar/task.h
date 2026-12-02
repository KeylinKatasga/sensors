#ifndef SENSORS_CALIBRATION_CAMERA_RADAR_TASK_H
#define SENSORS_CALIBRATION_CAMERA_RADAR_TASK_H

#include <opencv2/core.hpp>
#include <cstdint>

namespace calibration::camera_radar {

// 两侧时间戳需要先映射到同一时钟基准；雷达点单位为米。
struct Observation {
        std::uint64_t camera_timestamp_us{};
        std::uint64_t radar_timestamp_us{};
        cv::Point2f image_point;
        cv::Point3d radar_point_m;
};

struct Result {
        cv::Mat rotation_radar_to_camera;
        cv::Mat translation_radar_to_camera_m;
};

} // namespace calibration::camera_radar

#endif
