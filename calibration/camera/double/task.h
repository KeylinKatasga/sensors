#ifndef SENSORS_CALIBRATION_CAMERA_DOUBLE_TASK_H
#define SENSORS_CALIBRATION_CAMERA_DOUBLE_TASK_H

#include <filesystem>
#include <opencv2/core.hpp>
#include <vector>

#include "../single/task.h"

namespace calibration::camera::double_camera {

// 左右图像按同名文件配对，须同步拍摄同一棋盘格。
struct Observation {
        std::vector<cv::Point3f> object_points;
        std::vector<cv::Point2f> left_points;
        std::vector<cv::Point2f> right_points;
};

struct Result {
        cv::Mat left_camera_matrix;
        cv::Mat left_distortion_coefficients;
        cv::Mat right_camera_matrix;
        cv::Mat right_distortion_coefficients;
        cv::Mat rotation_left_to_right;
        cv::Mat translation_left_to_right_m;
        cv::Size image_size;
        int pair_count{};
        double baseline_m{};
        double stereo_reprojection_error{};
};

Result calibrate(const std::filesystem::path &left_directory,
                 const std::filesystem::path &right_directory,
                 const single::Board &board);
void save_result(const Result &result, const std::filesystem::path &output_path);

} // namespace calibration::camera::double_camera

#endif
