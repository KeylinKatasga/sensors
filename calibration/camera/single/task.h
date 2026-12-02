#ifndef SENSORS_CALIBRATION_CAMERA_SINGLE_TASK_H
#define SENSORS_CALIBRATION_CAMERA_SINGLE_TASK_H

#include <filesystem>
#include <string_view>
#include <opencv2/core.hpp>
#include <vector>

namespace calibration::camera::single {

// 行列数是棋盘格内角点数；格子宽高单位为米。
struct Board {
        int rows{};
        int columns{};
        double square_width_m{};
        double square_height_m{};
};

struct Observation {
        std::vector<cv::Point3f> object_points;
        std::vector<cv::Point2f> image_points;
};

struct Result {
        cv::Mat camera_matrix;
        cv::Mat distortion_coefficients;
        cv::Size image_size;
        int image_count{};
        double reprojection_error{};
};

Board load_board(const std::filesystem::path &config_path, std::string_view mode);
Result calibrate(const std::filesystem::path &image_directory, const Board &board);
void save_result(const Result &result, const std::filesystem::path &output_path);

} // namespace calibration::camera::single

#endif
