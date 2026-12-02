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
        const auto &settings = toml::find(config, "CALIBRATION", "CAMERA", "SINGLE");
        const auto image_directory = toml::find<std::string>(settings, "IMAGE_DIRECTORY");
        const auto output_file = toml::find<std::string>(settings, "OUTPUT_FILE");
        const auto board = calibration::camera::single::load_board(config_path, "SINGLE");
        const auto result = calibration::camera::single::calibrate(image_directory, board);
        calibration::camera::single::save_result(result, output_file);
        std::cout << "images=" << result.image_count
                  << " rms_px=" << result.reprojection_error
                  << " output=" << output_file << '\n';
}
