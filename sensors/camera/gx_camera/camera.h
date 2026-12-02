#ifndef SENSORS_GX_CAMERA_H
#define SENSORS_GX_CAMERA_H

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>

/// @brief 相机接口

/*
相机借口，携带本系统所带的最小信息
1.相机像素格式即CFA分布模式PixelFormat
2.帧信息包括
        数据
        长度
        宽高
        时间戳
*/
enum class PixelFormat {
    Unknown,
    BayerRG8,
    BayerGR8,
    BayerGB8,
    BayerBG8,
    Yuv420Planar,
};

struct Frame {
        const std::uint8_t* data{};
        std::size_t data_size{};

        std::uint32_t width{};
        std::uint32_t height{};
        std::uint64_t frame_id{};
        std::uint64_t timestamp_us{};
        PixelFormat pixel_format{PixelFormat::Unknown};
    };

// camera.h：只有通用抽象
class Camera {
public:
        explicit Camera(std::filesystem::path config_path);
        ~Camera();

        int PullUp();
        int Start();
        int GetFrame(Frame& frame, std::uint32_t timeout_ms = 1000);
        int Stop();
        void Close();

private:
        class Impl;
        std::unique_ptr<Impl> impl_;
};

#endif