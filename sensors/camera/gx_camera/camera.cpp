#include "camera.h"

#include "gx_camera.h"
#include "../../../tools/parameter/include/paramloader.h"

#include <string>
#include <utility>

class Camera::Impl {
public:
        std::filesystem::path config_path;
        std::string camera_sn;
        GxCamera gx;
};

PixelFormat ToPixelFormat(std::uint32_t format) {
        switch (format) {
            case GX_PIXEL_FORMAT_BAYER_RG8: return PixelFormat::BayerRG8;
            case GX_PIXEL_FORMAT_BAYER_GR8: return PixelFormat::BayerGR8;
            case GX_PIXEL_FORMAT_BAYER_GB8: return PixelFormat::BayerGB8;
            case GX_PIXEL_FORMAT_BAYER_BG8: return PixelFormat::BayerBG8;
            default: return PixelFormat::Unknown;
        }
}

Camera::Camera(std::filesystem::path path)
    : impl_(std::make_unique<Impl>()) {
            impl_->config_path = std::move(path);
}

Camera::~Camera() { Close(); }

int Camera::PullUp() {
        auto& params = ParamLoader::GetInstance(impl_->config_path);
        auto& gx = impl_->gx;

	impl_->camera_sn = params.GetParam<std::string>(
		"CAMERA", "MAIN_CAMERA_SN");
        gx.LoadCameraSN(impl_->camera_sn.empty()
                                ? nullptr : impl_->camera_sn.c_str());

        gx.LoadExposureGainParam(
		params.GetParam<bool>("CAMERA", "AUTO_EXPOSURE"),
		params.GetParam<bool>("CAMERA", "AUTO_GAIN"),
		params.GetParam<double>("CAMERA", "EXPOSURE_TIME"),
		params.GetParam<double>("CAMERA", "AUTO_EXPOSURE_TIME_MIN"),
		params.GetParam<double>("CAMERA", "AUTO_EXPOSURE_TIME_MAX"),
		params.GetParam<double>("CAMERA", "GAIN"),
		params.GetParam<double>("CAMERA", "AUTO_GAIN_MIN"),
		params.GetParam<double>("CAMERA", "AUTO_GAIN_MAX"),
		params.GetParam<std::int64_t>("CAMERA", "GRAY_VALUE"));

        gx.LoadRoiParam(
		params.GetParam<std::int64_t>(
			"CAMERA", "IMAGE_SIZE", "WIDTH"),
		params.GetParam<std::int64_t>(
			"CAMERA", "IMAGE_SIZE", "HEIGHT"),
		params.GetParam<std::int64_t>(
			"CAMERA", "IMAGE_SIZE", "OFFSET_X"),
		params.GetParam<std::int64_t>(
			"CAMERA", "IMAGE_SIZE", "OFFSET_Y"));

        return gx.InitWithParam();
}

int Camera::Start() { return impl_->gx.Run(); }

int Camera::GetFrame(Frame& frame, std::uint32_t timeout_ms) {
        GX_FRAME_DATA raw{};
        const int status = impl_->gx.Receive(raw, timeout_ms);
        if (status != GX_STATUS_SUCCESS) return status;

        frame = {
                .data = static_cast<const std::uint8_t*>(raw.pImgBuf),
                .data_size = raw.nImgSize,
                .width = raw.nWidth,
                .height = raw.nHeight,
                .frame_id = raw.nFrameID,
                .timestamp_us = raw.nTimestamp,
                .pixel_format = ToPixelFormat(raw.nPixelFormat),
        };
        return status;
}

int Camera::Stop() { return impl_->gx.Stop(); }
void Camera::Close() { impl_->gx.Close(); }
