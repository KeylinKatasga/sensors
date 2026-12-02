#include "task.h"

#include <filesystem>
#include <iostream>
#include <string>

#include <toml.hpp>

int main(int argc, char **argv)
{
        const std::filesystem::path config_path =
                argc > 1 ? argv[1] : "config/Calibration.toml";
        const auto config = toml::parse(config_path.string());
        const auto &settings = toml::find(config, "CALIBRATION", "CAMERA", "DOUBLE");
        const auto left_directory = toml::find<std::string>(settings, "LEFT_IMAGE_DIRECTORY");
        const auto right_directory = toml::find<std::string>(settings, "RIGHT_IMAGE_DIRECTORY");
        const auto output_file = toml::find<std::string>(settings, "OUTPUT_FILE");
        const auto board = calibration::camera::single::load_board(config_path, "DOUBLE");
        const auto result = calibration::camera::double_camera::calibrate(
                left_directory, right_directory, board);
        calibration::camera::double_camera::save_result(result, output_file);
        std::cout << "pairs=" << result.pair_count
                  << " rms_px=" << result.stereo_reprojection_error
                  << " baseline_m=" << result.baseline_m
                  << " output=" << output_file << '\n';
}
