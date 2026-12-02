#include "processor.h"
#include "../../../tools/parameter/include/paramloader.h"

Processor::Config Processor::config_{};

//config function
void Processor::load_config(
	const std::filesystem::path &config_path)//加载图像处理参数
{
	auto &params = ParamLoader::GetInstance(config_path);
	std::string color;

	color = params.GetParam<std::string>(
		"PROCESSOR", "ENEMY_COLOR");

	config_.enemy_color = color == "BLUE"//加载地方颜色/后续如果是mcu读数则加载成auto
		? EnemyColor::Blue
		: EnemyColor::Red;

	config_.dilate_kernel_size = params.GetParam<int>(
		"PROCESSOR", "BGR", "MORPHOLOGY",
		"DILATE_KERNEL_SIZE");

	if (config_.enemy_color == EnemyColor::Blue) {
		config_.color_channel = 0;
		config_.opposite_channel = 2;

		config_.gray_threshold = params.GetParam<int>(
			"PROCESSOR", "BGR", "BLUE", "GRAY_THRESHOLD");

		config_.color_difference_threshold =
			params.GetParam<int>(
				"PROCESSOR", "BGR", "BLUE",
				"COLOR_DIFFERENCE_THRESHOLD");
	} else {
		config_.color_channel = 2;
		config_.opposite_channel = 0;

		config_.gray_threshold = params.GetParam<int>(
			"PROCESSOR", "BGR", "RED", "GRAY_THRESHOLD");

		config_.color_difference_threshold =
			params.GetParam<int>(
				"PROCESSOR", "BGR", "RED",
				"COLOR_DIFFERENCE_THRESHOLD");
	}

	config_.dilate_kernel = cv::getStructuringElement(
		cv::MORPH_RECT,
		cv::Size(
			config_.dilate_kernel_size,
			config_.dilate_kernel_size));
}

//transform function
cv::Mat Processor::bayer_to_bgr(const Frame &frame , cv::Mat &bgr) {//图像格式转换
        cv::Mat bayer(
                static_cast<int>(frame.height),
                static_cast<int>(frame.width),
                CV_8UC1,
                const_cast<std::uint8_t *>(frame.data));
	bgr.create(
                static_cast<int>(frame.height),
                static_cast<int>(frame.width),
                CV_8UC3);
	cv::cvtColor(bayer, bgr, bayer_to_bgr_code(frame.pixel_format));
	return bgr;
}

cv::Mat Processor::bayer_to_rgb(const Frame &frame, cv::Mat &rgb)
{
        cv::Mat bayer(
                static_cast<int>(frame.height),
                static_cast<int>(frame.width),
                CV_8UC1,
                const_cast<std::uint8_t *>(frame.data));

        rgb.create(
                static_cast<int>(frame.height),
                static_cast<int>(frame.width),
                CV_8UC3);

        cv::cvtColor(
                bayer, rgb, bayer_to_rgb_code(frame.pixel_format));

        return rgb;
}


cv::Mat Processor::bgr_to_rgb(const cv::Mat &bgr){
		cv::Mat rgb;
        cv::cvtColor(
                bgr,
                rgb,
                cv::COLOR_BGR2RGB);

        return rgb;
}

cv::Mat Processor::bayer_to_single_channel(const Frame &frame ,Channel channel){
        cv::Mat signal;
	bayer_to_single_channel(frame, signal, channel);
	return signal;   
}
void Processor::bayer_to_single_channel(
	const Frame &frame,
	cv::Mat &signal,
	Channel channel)
{
	cv::Mat bayer(
		static_cast<int>(frame.height),
		static_cast<int>(frame.width),
		CV_8UC1,
		const_cast<std::uint8_t *>(frame.data));
	const std::uint8_t *src{};
	std::uint8_t *dst{};
	int row{};
	int col{};
	int x{};
	int y{};

	switch (channel) {
	case Channel::Red://channel 和format进行匹配，返回正确解析结构
		switch (frame.pixel_format) {
		case PixelFormat::BayerRG8: row = 0, col = 0; break;
		case PixelFormat::BayerGR8: row = 0, col = 1; break;
		case PixelFormat::BayerGB8: row = 1, col = 0; break;
		case PixelFormat::BayerBG8: row = 1, col = 1; break;
		default: signal.release(); return;
		}
		break;

	case Channel::Green:
		switch (frame.pixel_format) {
		case PixelFormat::BayerRG8: row = 0, col = 1; break;
		case PixelFormat::BayerGR8: row = 0, col = 0; break;
		case PixelFormat::BayerGB8: row = 0, col = 0; break;
		case PixelFormat::BayerBG8: row = 0, col = 1; break;
		default: signal.release(); return;
		}
		break;

	case Channel::Blue:
		switch (frame.pixel_format) {
		case PixelFormat::BayerRG8: row = 1, col = 1; break;
		case PixelFormat::BayerGR8: row = 1, col = 0; break;
		case PixelFormat::BayerGB8: row = 0, col = 1; break;
		case PixelFormat::BayerBG8: row = 0, col = 0; break;
		default: signal.release(); return;
		}
		break;
	}

	signal.create(//构造图像，内存固定，避免高速堆开销
		static_cast<int>(frame.height / 2),
		static_cast<int>(frame.width / 2),
		CV_8UC1);

	for (y = 0; y < signal.rows; ++y) {
		src = bayer.ptr<std::uint8_t>(y * 2 + row) + col;
		dst = signal.ptr<std::uint8_t>(y);

		for (x = 0; x < signal.cols; ++x)
			dst[x] = src[x * 2];
	}
}


//
cv::Mat Processor::process_bgr_gray(const cv::Mat &bgr)
{
        cv::Mat gray;
        cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);
        return gray;
}

cv::Mat Processor::process_rgb_gray(const cv::Mat &rgb)
{
        cv::Mat gray;
        cv::cvtColor(rgb, gray, cv::COLOR_RGB2GRAY);
        return gray;
}

/* Handle function. */
cv::Mat Processor::process_bgr_binary(const cv::Mat &bgr)
{
	cv::Mat binary;
	cv::Mat color_binary;
	std::vector<cv::Mat> channels;

	cv::cvtColor(
		bgr,
		binary,
		cv::COLOR_BGR2GRAY);

	cv::split(bgr, channels);

	cv::subtract(
		channels[config_.color_channel],
		channels[config_.opposite_channel],
		color_binary);

	cv::threshold(
		color_binary,
		color_binary,
		config_.color_difference_threshold,
		255,
		cv::THRESH_BINARY);

	cv::threshold(
		binary,
		binary,
		config_.gray_threshold,
		255,
		cv::THRESH_BINARY);

	cv::dilate(
		color_binary,
		color_binary,
		config_.dilate_kernel);

	cv::bitwise_and(
		color_binary,
		binary,
		binary);

	return binary;
}



/* Handle function. */
cv::Mat Processor::process_rgb_binary(const cv::Mat &rgb)
{
	cv::Mat binary;
	cv::Mat color_binary;
	std::vector<cv::Mat> channels;

	cv::cvtColor(
		rgb,
		binary,
		cv::COLOR_BGR2GRAY);

	cv::split(rgb, channels);

	cv::subtract(
		channels[config_.color_channel],
		channels[config_.opposite_channel],
		color_binary);

	cv::threshold(
		color_binary,
		color_binary,
		config_.color_difference_threshold,
		255,
		cv::THRESH_BINARY);

	cv::threshold(
		binary,
		binary,
		config_.gray_threshold,
		255,
		cv::THRESH_BINARY);

	cv::dilate(
		color_binary,
		color_binary,
		config_.dilate_kernel);

	cv::bitwise_and(
		color_binary,
		binary,
		binary);

	return binary;
}


//
//这里拓展了，和后续找个时间把这个给模板化了，不然同样的流程用了两处函数，后续再改吧
