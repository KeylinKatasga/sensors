#include "task.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <vector>

#include <opencv2/calib.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/imgproc.hpp>

namespace calibration::camera::double_camera {
namespace {

void write_matrix(std::ostream &output, const char *name, const cv::Mat &matrix)
{
        output << name << " = [";
        const cv::Mat row = matrix.reshape(1, 1);
        for (int index = 0; index < row.cols; ++index) {
                if (index != 0)
                        output << ", ";
                output << row.at<double>(0, index);
        }
        output << "]\n";
}

} // namespace

Result calibrate(const std::filesystem::path &left_directory,
                 const std::filesystem::path &right_directory,
                 const single::Board &board)
{
        std::vector<std::filesystem::path> left_paths;
        for (const auto &entry : std::filesystem::directory_iterator(left_directory)) {
                if (!entry.is_regular_file() ||
                    !std::filesystem::exists(right_directory / entry.path().filename()))
                        continue;
                const auto extension = entry.path().extension().string();
                if (extension == ".png" || extension == ".jpg" ||
                    extension == ".jpeg" || extension == ".bmp" || extension == ".tiff")
                        left_paths.push_back(entry.path());
        }
        std::sort(left_paths.begin(), left_paths.end());

        std::vector<cv::Point3f> board_points;
        board_points.reserve(board.rows * board.columns);
        for (int row = 0; row < board.rows; ++row)
                for (int column = 0; column < board.columns; ++column)
                        board_points.emplace_back(
                                static_cast<float>(column * board.square_width_m),
                                static_cast<float>(row * board.square_height_m), 0.0F);

        std::vector<std::vector<cv::Point3f>> object_points;
        std::vector<std::vector<cv::Point2f>> left_points;
        std::vector<std::vector<cv::Point2f>> right_points;
        cv::Size image_size;
        const cv::Size pattern_size(board.columns, board.rows);
        for (const auto &left_path : left_paths) {
                const auto right_path = right_directory / left_path.filename();
                const cv::Mat left = cv::imread(left_path.string(), cv::IMREAD_GRAYSCALE);
                const cv::Mat right = cv::imread(right_path.string(), cv::IMREAD_GRAYSCALE);
                if (left.empty() || right.empty())
                        continue;
                if (left.size() != right.size() ||
                    (!image_size.empty() && left.size() != image_size))
                        throw std::runtime_error("stereo image sizes differ");
                image_size = left.size();

                std::vector<cv::Point2f> left_corners;
                std::vector<cv::Point2f> right_corners;
                if (!cv::findChessboardCorners(left, pattern_size, left_corners) ||
                    !cv::findChessboardCorners(right, pattern_size, right_corners))
                        continue;
                const cv::TermCriteria criteria(
                        cv::TermCriteria::EPS + cv::TermCriteria::COUNT, 30, 0.001);
                cv::cornerSubPix(left, left_corners, {11, 11}, {-1, -1}, criteria);
                cv::cornerSubPix(right, right_corners, {11, 11}, {-1, -1}, criteria);
                object_points.push_back(board_points);
                left_points.push_back(std::move(left_corners));
                right_points.push_back(std::move(right_corners));
        }
        if (object_points.empty())
                throw std::runtime_error("no matched stereo checkerboard observations");

        Result result;
        result.image_size = image_size;
        result.pair_count = static_cast<int>(object_points.size());
        std::vector<cv::Mat> rotations;
        std::vector<cv::Mat> translations;
        cv::calibrateCamera(object_points, left_points, image_size,
                            result.left_camera_matrix,
                            result.left_distortion_coefficients,
                            rotations, translations);
        cv::calibrateCamera(object_points, right_points, image_size,
                            result.right_camera_matrix,
                            result.right_distortion_coefficients,
                            rotations, translations);
        cv::Mat essential;
        cv::Mat fundamental;
        result.stereo_reprojection_error = cv::stereoCalibrate(
                object_points, left_points, right_points,
                result.left_camera_matrix, result.left_distortion_coefficients,
                result.right_camera_matrix, result.right_distortion_coefficients,
                image_size, result.rotation_left_to_right,
                result.translation_left_to_right_m, essential, fundamental,
                cv::CALIB_FIX_INTRINSIC);
        result.baseline_m = cv::norm(result.translation_left_to_right_m);
        return result;
}

void save_result(const Result &result, const std::filesystem::path &output_path)
{
        std::ofstream output(output_path);
        if (!output)
                throw std::runtime_error("cannot open stereo calibration result file");
        output << std::setprecision(17)
               << "[STEREO]\n"
               << "WIDTH = " << result.image_size.width << '\n'
               << "HEIGHT = " << result.image_size.height << '\n'
               << "PAIR_COUNT = " << result.pair_count << '\n'
               << "REPROJECTION_RMS_PX = " << result.stereo_reprojection_error << '\n'
               << "BASELINE_M = " << result.baseline_m << '\n';
        write_matrix(output, "R_LEFT_TO_RIGHT", result.rotation_left_to_right);
        write_matrix(output, "T_LEFT_TO_RIGHT_M", result.translation_left_to_right_m);
        output << "\n[LEFT_CAMERA]\n";
        write_matrix(output, "INTRINSICS", result.left_camera_matrix);
        write_matrix(output, "DISTORTION", result.left_distortion_coefficients);
        output << "\n[RIGHT_CAMERA]\n";
        write_matrix(output, "INTRINSICS", result.right_camera_matrix);
        write_matrix(output, "DISTORTION", result.right_distortion_coefficients);
}

} // namespace calibration::camera::double_camera
