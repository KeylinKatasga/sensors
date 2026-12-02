//
// Created by wpie on 23-7-18.
// Refactored: stripped threading/trigger logic, kept only config + init.
//

#include "gx_camera.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>

/// Set camera exposure and gain params
void GxCamera::LoadExposureGainParam(bool AutoExposure,
                                     bool AutoGain,
                                     double ExposureTime,
                                     double AutoExposureTimeMin,
                                     double AutoExposureTimeMax,
                                     double Gain,
                                     double AutoGainMin,
                                     double AutoGainMax,
                                     int64_t GrayValue) {
    exposure_gain_.use_auto_exposure = AutoExposure;
    exposure_gain_.use_auto_gain = AutoGain;
    exposure_gain_.exposure_time = ExposureTime;
    exposure_gain_.auto_exposure_time_min = AutoExposureTimeMin;
    exposure_gain_.auto_exposure_time_max = AutoExposureTimeMax;
    exposure_gain_.gain = Gain;
    exposure_gain_.auto_gain_min = AutoGainMin;
    exposure_gain_.auto_gain_max = AutoGainMax;
    exposure_gain_.gray_value = GrayValue;
}

GX_STATUS GxCamera::SetExposureGain() {
    GX_STATUS status;

    if (exposure_gain_.use_auto_exposure) {
        status = GXSetEnum(device_handle_, GX_ENUM_EXPOSURE_AUTO, GX_EXPOSURE_AUTO_CONTINUOUS);
        GX_VERIFY(status)
        status = GXSetFloat(device_handle_, GX_FLOAT_AUTO_EXPOSURE_TIME_MAX, exposure_gain_.auto_exposure_time_max);
        GX_VERIFY(status)
        status = GXSetFloat(device_handle_, GX_FLOAT_AUTO_EXPOSURE_TIME_MIN, exposure_gain_.auto_exposure_time_min);
        GX_VERIFY(status)
    } else {
        status = GXSetEnum(device_handle_, GX_ENUM_EXPOSURE_MODE, GX_EXPOSURE_MODE_TIMED);
        GX_VERIFY(status)
        status = GXSetEnum(device_handle_, GX_ENUM_EXPOSURE_AUTO, GX_EXPOSURE_AUTO_OFF);
        GX_VERIFY(status)
        status = GXSetFloat(device_handle_, GX_FLOAT_EXPOSURE_TIME, exposure_gain_.exposure_time);
        GX_VERIFY(status)
    }

    if (exposure_gain_.use_auto_gain) {
        status = GXSetEnum(device_handle_, GX_ENUM_GAIN_AUTO, GX_GAIN_AUTO_CONTINUOUS);
        GX_VERIFY(status)
        status = GXSetFloat(device_handle_, GX_FLOAT_AUTO_GAIN_MAX, exposure_gain_.auto_gain_max);
        GX_VERIFY(status)
        status = GXSetFloat(device_handle_, GX_FLOAT_AUTO_GAIN_MIN, exposure_gain_.auto_gain_min);
        GX_VERIFY(status)
    } else {
        status = GXSetEnum(device_handle_, GX_ENUM_GAIN_AUTO, GX_GAIN_AUTO_OFF);
        GX_VERIFY(status)
        status = GXSetEnum(device_handle_, GX_ENUM_GAIN_SELECTOR, GX_GAIN_SELECTOR_ALL);
        GX_VERIFY(status)
        status = GXSetFloat(device_handle_, GX_FLOAT_GAIN, exposure_gain_.gain);
        GX_VERIFY(status)
    }

    status = GXSetInt(device_handle_, GX_INT_GRAY_VALUE, exposure_gain_.gray_value);
    GX_VERIFY(status)

    return GX_STATUS_SUCCESS;
}

void GxCamera::LoadRoiParam(int64_t Width, int64_t Height, int64_t OffsetX, int64_t OffsetY) {
    roi_.width = Width;
    roi_.height = Height;
    roi_.offset_x = OffsetX;
    roi_.offset_y = OffsetY;
}

GX_STATUS GxCamera::SetRoi() {
    GX_STATUS status;
    int64_t w, h, sw, sh;
    status = GXGetInt(device_handle_, GX_INT_WIDTH_MAX, &w);
    GX_VERIFY(status)
    status = GXGetInt(device_handle_, GX_INT_HEIGHT_MAX, &h);
    GX_VERIFY(status)
    status = GXGetInt(device_handle_, GX_INT_SENSOR_WIDTH, &sw);
    GX_VERIFY(status)
    status = GXGetInt(device_handle_, GX_INT_SENSOR_HEIGHT, &sh);
    GX_VERIFY(status)

    int64_t last_width, last_height;
    status = GXGetInt(device_handle_, GX_INT_WIDTH, &last_width);
    GX_VERIFY(status)
    status = GXGetInt(device_handle_, GX_INT_HEIGHT, &last_height);
    GX_VERIFY(status)

    if (last_width < roi_.width) {
        status = GXSetInt(device_handle_, GX_INT_OFFSET_X, roi_.offset_x);
        GX_VERIFY(status)
        status = GXSetInt(device_handle_, GX_INT_WIDTH, roi_.width);
        GX_VERIFY(status)
    } else {
        status = GXSetInt(device_handle_, GX_INT_WIDTH, roi_.width);
        GX_VERIFY(status)
        status = GXSetInt(device_handle_, GX_INT_OFFSET_X, roi_.offset_x);
        GX_VERIFY(status)
    }
    if (last_height < roi_.height) {
        status = GXSetInt(device_handle_, GX_INT_OFFSET_Y, roi_.offset_y);
        GX_VERIFY(status)
        status = GXSetInt(device_handle_, GX_INT_HEIGHT, roi_.height);
        GX_VERIFY(status)
    } else {
        status = GXSetInt(device_handle_, GX_INT_HEIGHT, roi_.height);
        GX_VERIFY(status)
        status = GXSetInt(device_handle_, GX_INT_OFFSET_Y, roi_.offset_y);
        GX_VERIFY(status)
    }
    return GX_STATUS_SUCCESS;
}

void GxCamera::LoadWhiteBalanceParam(bool WhiteBalanceOn, GX_AWB_LAMP_HOUSE_ENTRY lightSource,
                                     double r, double g, double b) {
    white_balance_.use_white_balance = WhiteBalanceOn;
    white_balance_.light_source = lightSource;
    white_balance_.r_ratio = r;
    white_balance_.g_ratio = g;
    white_balance_.b_ratio = b;
}

GX_STATUS GxCamera::SetWhiteBalance() {
    GX_STATUS status;

    if (white_balance_.use_white_balance) {
        status = GXSetEnum(device_handle_, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_RED);
        GX_VERIFY(status)
        status = GXSetInt(device_handle_, GX_INT_AWBROI_OFFSETX, 0);
        GX_VERIFY(status)
        status = GXSetInt(device_handle_, GX_INT_AWBROI_OFFSETY, 0);
        GX_VERIFY(status)
        status = GXSetInt(device_handle_, GX_INT_AWBROI_WIDTH, roi_.width);
        GX_VERIFY(status)
        status = GXSetInt(device_handle_, GX_INT_AWBROI_HEIGHT, roi_.height);
        GX_VERIFY(status)
        status = GXSetEnum(device_handle_, GX_ENUM_AWB_LAMP_HOUSE, white_balance_.light_source);
        GX_VERIFY(status)
        status = GXSetEnum(device_handle_, GX_ENUM_BALANCE_WHITE_AUTO, GX_BALANCE_WHITE_AUTO_CONTINUOUS);
        GX_VERIFY(status)
    } else {
        // manual white balance: set per-channel gain ratios
        status = GXSetEnum(device_handle_, GX_ENUM_BALANCE_WHITE_AUTO, GX_BALANCE_WHITE_AUTO_OFF);
        GX_VERIFY(status)
        status = GXSetEnum(device_handle_, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_RED);
        GX_VERIFY(status)
        status = GXSetFloat(device_handle_, GX_FLOAT_BALANCE_RATIO, white_balance_.r_ratio);
        GX_VERIFY(status)
        status = GXSetEnum(device_handle_, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_GREEN);
        GX_VERIFY(status)
        status = GXSetFloat(device_handle_, GX_FLOAT_BALANCE_RATIO, white_balance_.g_ratio);
        GX_VERIFY(status)
        status = GXSetEnum(device_handle_, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_BLUE);
        GX_VERIFY(status)
        status = GXSetFloat(device_handle_, GX_FLOAT_BALANCE_RATIO, white_balance_.b_ratio);
        GX_VERIFY(status)
    }

    return GX_STATUS_SUCCESS;
}

void GxCamera::LoadCameraSN(const char* CameraSN) {
    device_sn_ = const_cast<char*>(CameraSN);
}

int GxCamera::InitWithParam() {
    printf("GxCamera Initializing......\n\n");

    GX_STATUS status;
    uint32_t ui32DeviceNum = 0;

    status = GXInitLib();
    GX_VERIFY(status)
    library_initialized_ = true;
    if (device_sn_ == nullptr) {
        status = GXUpdateDeviceList(&ui32DeviceNum, 1000);
        GX_VERIFY(status)

        if (ui32DeviceNum <= 0) {
            printf("<No device found>\n");
            GXCloseLib();
            return status;
        }

        status = GXOpenDeviceByIndex(1, &device_handle_);
        GX_VERIFY_WITH_UNINIT(status)
    } else {
        GX_OPEN_PARAM stOpenParam;
        stOpenParam.accessMode = GX_ACCESS_EXCLUSIVE;
        stOpenParam.openMode = GX_OPEN_SN;
        stOpenParam.pszContent = device_sn_;

        status = GXOpenDevice(&stOpenParam, &device_handle_);
        GX_VERIFY_WITH_UNINIT(status)
    }

    printf("***********************************************\n");
    std::cout << "GxCamera start running" << std::endl;

    size_t nSize = 0;
    status = GXGetStringLength(device_handle_, GX_STRING_DEVICE_MODEL_NAME, &nSize);
    GX_VERIFY_WITH_UNINIT(status)
    char* pszModelName = new char[nSize];
    status = GXGetString(device_handle_, GX_STRING_DEVICE_MODEL_NAME, pszModelName, &nSize);
    if (status != GX_STATUS_SUCCESS) {
        delete[] pszModelName;
        pszModelName = nullptr;
        GX_VERIFY_WITH_UNINIT(status)
    }
    printf("<Model Name : %s>\n", pszModelName);
    delete[] pszModelName;
    pszModelName = nullptr;

    status = GXGetStringLength(device_handle_, GX_STRING_DEVICE_SERIAL_NUMBER, &nSize);
    GX_VERIFY_WITH_UNINIT(status)
    char* pszSerialNumber = new char[nSize];
    status = GXGetString(device_handle_, GX_STRING_DEVICE_SERIAL_NUMBER, pszSerialNumber, &nSize);
    if (status != GX_STATUS_SUCCESS) {
        delete[] pszSerialNumber;
        pszSerialNumber = nullptr;
        GX_VERIFY_WITH_UNINIT(status)
    }
    printf("<USBHID Number : %s>\n", pszSerialNumber);
    delete[] pszSerialNumber;
    pszSerialNumber = nullptr;

    status = GXGetStringLength(device_handle_, GX_STRING_DEVICE_VERSION, &nSize);
    GX_VERIFY_WITH_UNINIT(status)
    char* pszDeviceVersion = new char[nSize];
    status = GXGetString(device_handle_, GX_STRING_DEVICE_VERSION, pszDeviceVersion, &nSize);
    if (status != GX_STATUS_SUCCESS) {
        delete[] pszDeviceVersion;
        pszDeviceVersion = nullptr;
        GX_VERIFY(status)
    }
    printf("<Device Version : %s>\n", pszDeviceVersion);
    delete[] pszDeviceVersion;
    pszDeviceVersion = nullptr;
    printf("***********************************************\n");

    bool bColorFilter_;
    status = GXIsImplemented(device_handle_, GX_ENUM_PIXEL_COLOR_FILTER, &bColorFilter_);
    GX_VERIFY_WITH_UNINIT(status)

    if (!bColorFilter_) {
        printf("<This app only support color cameras! App Exit!>\n");
        GXCloseDevice(device_handle_);
        device_handle_ = nullptr;
        GXCloseLib();
        return 0;
    }

    status = SetRoi();
    GX_VERIFY_WITH_UNINIT(status)
    status = SetExposureGain();
    GX_VERIFY_WITH_UNINIT(status)
    status = SetWhiteBalance();
    GX_VERIFY_WITH_UNINIT(status)

    int64_t payload_size = 0;
    status = GXGetInt(device_handle_, GX_INT_PAYLOAD_SIZE, &payload_size);
    GX_VERIFY_WITH_UNINIT(status)
    if (payload_size <= 0 ||
        payload_size > std::numeric_limits<std::int32_t>::max()) {
        return 1;
    }
    image_buffer_.resize(static_cast<std::size_t>(payload_size));

    return GX_STATUS_SUCCESS;
}






int GxCamera::Run() {
    if (device_handle_ == nullptr || running_) {
        return device_handle_ == nullptr ? 1 : 0;
    }

    GX_STATUS status = GXSetEnum(
        device_handle_,
        GX_ENUM_TRIGGER_MODE,
        GX_TRIGGER_MODE_OFF);
    GX_VERIFY(status)

    status = GXSendCommand(device_handle_, GX_COMMAND_ACQUISITION_START);
    GX_VERIFY(status)

    running_ = true;
    return 0;
}

int GxCamera::Receive(GX_FRAME_DATA& frame, std::uint32_t timeout_ms) {
    if (!running_) {
        return 1;
    }

    frame.pImgBuf = image_buffer_.data();
    frame.nImgSize = static_cast<std::int32_t>(image_buffer_.size());
    const GX_STATUS status = GXGetImage(device_handle_, &frame, timeout_ms);
    if (status == GX_STATUS_TIMEOUT) {
        return 2;
    }
    if (status != GX_STATUS_SUCCESS) {
        GetErrorString(status);
        return 1;
    }

    return frame.nStatus == GX_FRAME_STATUS_SUCCESS ? 0 : 3;
}

int GxCamera::Stop() {
    if (!running_) {
        return 0;
    }

    const GX_STATUS status = GXSendCommand(
        device_handle_,
        GX_COMMAND_ACQUISITION_STOP);
    if (status != GX_STATUS_SUCCESS) {
        GetErrorString(status);
        return 1;
    }

    running_ = false;
    return 0;
}

void GxCamera::Close() {
    Stop();

    if (device_handle_ != nullptr) {
        const GX_STATUS status = GXCloseDevice(device_handle_);
        if (status != GX_STATUS_SUCCESS) {
            GetErrorString(status);
        }
        device_handle_ = nullptr;
    }

    if (library_initialized_) {
        const GX_STATUS status = GXCloseLib();
        if (status != GX_STATUS_SUCCESS) {
            GetErrorString(status);
        }
        library_initialized_ = false;
    }
}

void GxCamera::GetErrorString(GX_STATUS emErrorStatus) {
    size_t size = 0;
    GX_STATUS emStatus = GX_STATUS_SUCCESS;

    emStatus = GXGetLastError(&emErrorStatus, nullptr, &size);
    if (emStatus != GX_STATUS_SUCCESS) {
        printf("<Error when calling GXGetLastError>\n");
        return;
    }

    auto error_info = (char*)std::malloc(size);
    emStatus = GXGetLastError(&emErrorStatus, error_info, &size);
    if (emStatus != GX_STATUS_SUCCESS) {
        printf("<Error when calling GXGetLastError>\n");
    } else {
        printf("%s\n", error_info);
    }
    delete[] error_info;
}
