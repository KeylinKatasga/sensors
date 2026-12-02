//
// Created by wpie on 23-7-18.
// Refactored to follow continuous-acquisition pattern.
//

#ifndef GXCAMERA_TEST_GXCAMERA_H
#define GXCAMERA_TEST_GXCAMERA_H

#include <cstdint>
#include <vector>
#include "inc/DxImageProc.h"
#include "inc/GxIAPI.h"

// Show error message
#define GX_VERIFY(emStatus)              \
    if (emStatus != GX_STATUS_SUCCESS) { \
        GetErrorString(emStatus);        \
        return emStatus == 0 ? 0 : 1;    \
    }

#define GX_VERIFY_WITH_UNINIT(emStatus)  \
    if (emStatus != GX_STATUS_SUCCESS) { \
        GetErrorString(emStatus);        \
        GXCloseLib();                    \
        return emStatus == 0 ? 0 : 1;    \
    }

class GxCamera {
public:
    GxCamera() = default;
    ~GxCamera() = default;

    // Configuration
    void LoadCameraSN(const char* CameraSN);
    void LoadExposureGainParam(bool AutoExposure,
                               bool AutoGain,
                               double ExposureTime,
                               double AutoExposureTimeMin,
                               double AutoExposureTimeMax,
                               double Gain,
                               double AutoGainMin,
                               double AutoGainMax,
                               int64_t GrayValue);
    void LoadRoiParam(int64_t Width, int64_t Height, int64_t OffsetX, int64_t OffsetY);
    void LoadWhiteBalanceParam(bool WhiteBalanceOn, GX_AWB_LAMP_HOUSE_ENTRY lightSource,
                                double r = 1.5, double g = 1.0, double b = 1.8);

    int InitWithParam();
    static void GetErrorString(GX_STATUS);

    //use
    int Run();
    int Receive(GX_FRAME_DATA& frame, std::uint32_t timeout_ms);
    int Stop();
    void Close();

    bool library_initialized_ = false;
    bool running_ = false;
    //

    // Accessors
    GX_DEV_HANDLE GetDeviceHandle() const { return device_handle_; }
    int64_t GetWidth() const { return roi_.width; }
    int64_t GetHeight() const { return roi_.height; }

    struct Frame {
        std::uint64_t last_frame_id_ = 0;
        std::uint64_t last_timestamp_ = 0;
        std::int32_t last_width_ = 0;
        std::int32_t last_height_ = 0;
    };

    struct Roi {
        int64_t width = 640;
        int64_t height = 480;
        int64_t offset_x = 80;
        int64_t offset_y = 60;
    };

    struct ExposureGain {
        bool use_auto_exposure = true;
        bool use_auto_gain = true;
        double exposure_time = 2000;
        double auto_exposure_time_max = 10000;
        double auto_exposure_time_min = 500;
        double gain = 6;
        double auto_gain_max = 10;
        double auto_gain_min = 5;
        int64_t gray_value = 200;
    };

    struct WhiteBalance {
        bool use_white_balance = false;
        GX_AWB_LAMP_HOUSE_ENTRY light_source = GX_AWB_LAMP_HOUSE_ADAPTIVE;
        double r_ratio = 1.5;   // manual red channel gain
        double g_ratio = 1.0;   // manual green channel gain
        double b_ratio = 1.8;   // manual blue channel gain
    };

    Roi roi_;
    ExposureGain exposure_gain_;
    WhiteBalance white_balance_;

private:
    private:
    GX_STATUS SetRoi();
    GX_STATUS SetExposureGain();
    GX_STATUS SetWhiteBalance();


    std::vector<std::uint8_t> image_buffer_;
    GX_DEV_HANDLE device_handle_ = nullptr;
    char* device_sn_ = nullptr;

};

#endif  // GXCAMERA_TEST_GXCAMERA_H
