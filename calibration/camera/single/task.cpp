#include "task.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include <opencv2/calib.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/imgproc.hpp>
#include <toml.hpp>

namespace calibration::camera::single {

Board load_board(const std::filesystem::path &config_path, std::string_view mode)
{
        const auto config = toml::parse(config_path.string());
        const auto &camera = toml::find(config, "CALIBRATION", "CAMERA");
        const auto &task = toml::find(camera, std::string(mode));
        const Board board{
                static_cast<int>(toml::find<std::int64_t>(task, "ROWS")),
                static_cast<int>(toml::find<std::int64_t>(task, "COLUMNS")),
                toml::find<double>(task, "SQUARE_WIDTH_M"),
                toml::find<double>(task, "SQUARE_HEIGHT_M")};
        if (board.rows < 2 || board.columns < 2 ||
            board.square_width_m <= 0.0 || board.square_height_m <= 0.0)
                throw std::invalid_argument("invalid checkerboard configuration");
        return board;
}

Result calibrate(const std::filesystem::path &image_directory, const Board &board)
{
        std::vector<std::filesystem::path> image_paths;
        for (const auto &entry : std::filesystem::directory_iterator(image_directory)) {
                if (!entry.is_regular_file())
                        continue;
                const auto extension = entry.path().extension().string();
                if (extension == ".png" || extension == ".jpg" ||
                    extension == ".jpeg" || extension == ".bmp" || extension == ".tiff")
                        image_paths.push_back(entry.path());
        }
        std::sort(image_paths.begin(), image_paths.end());

        const cv::Size pattern_size(board.columns, board.rows);
        std::vector<cv::Point3f> board_points;
        board_points.reserve(board.rows * board.columns);
        for (int row = 0; row < board.rows; ++row)
                for (int column = 0; column < board.columns; ++column)
                        board_points.emplace_back(
                                static_cast<float>(column * board.square_width_m),
                                static_cast<float>(row * board.square_height_m), 0.0F);

        std::vector<std::vector<cv::Point3f>> object_points;
        std::vector<std::vector<cv::Point2f>> image_points;
        cv::Size image_size;
        for (const auto &path : image_paths) {
                const cv::Mat gray = cv::imread(path.string(), cv::IMREAD_GRAYSCALE);
                if (gray.empty())
                        continue;
                if (image_size.empty())
                        image_size = gray.size();
                if (gray.size() != image_size)
                        throw std::runtime_error("calibration images have different sizes");

                std::vector<cv::Point2f> corners;
                if (!cv::findChessboardCorners(gray, pattern_size, corners))
                        continue;
                cv::cornerSubPix(gray, corners, {11, 11}, {-1, -1},
                                {cv::TermCriteria::EPS + cv::TermCriteria::COUNT, 30, 0.001});
                object_points.push_back(board_points);
                image_points.push_back(std::move(corners));
        }
        if (image_points.empty())
                throw std::runtime_error("no checkerboard corners found");

        Result result;
        result.image_size = image_size;
        result.image_count = static_cast<int>(image_points.size());
        std::vector<cv::Mat> rotations;
        std::vector<cv::Mat> translations;
        result.reprojection_error = cv::calibrateCamera(
                object_points, image_points, image_size,
                result.camera_matrix, result.distortion_coefficients,
                rotations, translations);
        return result;
}

void save_result(const Result &result, const std::filesystem::path &output_path)
{
        std::ofstream output(output_path);
        output << std::setprecision(17);
        if (!output)
                throw std::runtime_error("cannot open calibration result file");
        output << "[CAMERA]\n"
               << "WIDTH = " << result.image_size.width << '\n'
               << "HEIGHT = " << result.image_size.height << '\n'
               << "IMAGE_COUNT = " << result.image_count << '\n'
               << "REPROJECTION_RMS_PX = " << result.reprojection_error << '\n';
        output << "INTRINSICS = [";
        for (int row = 0; row < 3; ++row)
                for (int column = 0; column < 3; ++column) {
                        if (row != 0 || column != 0)
                                output << ", ";
                        output << result.camera_matrix.at<double>(row, column);
                }
        output << "]\nDISTORTION = [";
        const cv::Mat distortion = result.distortion_coefficients.reshape(1, 1);
        for (int index = 0; index < distortion.cols; ++index) {
                if (index != 0)
                        output << ", ";
                output << distortion.at<double>(0, index);
        }
        output << "]\n";
}

} // namespace calibration::camera::single
