//#incldue<opencv>
//这个文件承担的是从camera/frame_pool获取frame原始的bayer8，然后进行加工的任务
//他应该有多条路径，在我的实际测试当中，opencv转换成RGB对于minipc而言是非常迅速的，
//但是对于RDK/jetson而言，这是一笔不小的开销，所以为了避免这个问题我设计了下面集中加工办法

/*  
转换端
    1.采用opencv 把Bayer转换成RGB
    2.采用opencv 把Bayer转换成NV12，实际查阅sdk并没有bayer2NV12
    3.采用opencv 把Bayer进行通道拆解，这是一个创新点

    4.采用大恒SDK，把bayer转变成RGB，但是我认为速率比不上opencv，所以可以先不实现

    5.YUY直出

处理端口
    分别为传统视觉和神经网络检测服务，使用配置文件toml实现开关，这个交给源文件实现
    头文件只完成定义,相关参数都会放在toml
    RGB方向：
    1.灰度处理
    2.高斯模糊
    3.二值化
    4.侵蚀和补全
    nv12方向：
    只需要做简单内存编排
    然后可以输出给yolo/处理

    神经网络直出bgr/nv12/bayer

*/

#ifndef RM_2027_AUTOAIM_PROCESSOR
#define RM_2027_AUTOAIM_PROCESSOR

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

#include <cstdint>
#include <filesystem>

#include "camera.h"



enum class EnemyColor{
        Red,
        Blue,
};

enum class Channel : std::uint8_t {
	    Red,
	    Green,
	    Blue,
};

class Processor {
public:
        static void load_config(const std::filesystem::path &config_path);

        static cv::Mat bayer_to_bgr(const Frame &frame ,  cv::Mat &bgr);//transitions
        static cv::Mat bayer_to_rgb(const Frame &frame ,  cv::Mat &rgb);//transitions
        static cv::Mat bgr_to_rgb(const cv::Mat &bgr);
        static cv::Mat yuv420p_to_nv12(const Frame &frame,
                                        cv::Mat &nv12);

        static cv::Mat bayer_to_single_channel(const Frame &frame,//bayer single
                                               Channel channel);
        static void bayer_to_single_channel(const Frame &frame,
                                            cv::Mat &signal,
                                            Channel channel);
                                            

        static cv::Mat process_bgr_binary(const cv::Mat &bgr);//handle
        static cv::Mat process_rgb_binary(const cv::Mat &rgb);

        static cv::Mat process_bgr_gray(const cv::Mat &bgr);//handle
        static cv::Mat process_rgb_gray(const cv::Mat &rgb);

        static cv::Mat process_nv12(const cv::Mat &nv12);
        
           
        static constexpr int bayer_to_bgr_code(PixelFormat format)
	{
		switch (format) {
		case PixelFormat::BayerRG8:
                return cv::COLOR_BayerRGGB2BGR;
        case PixelFormat::BayerGR8:
                return cv::COLOR_BayerGRBG2BGR;
        case PixelFormat::BayerGB8:
                return cv::COLOR_BayerGBRG2BGR;
        case PixelFormat::BayerBG8:
                return cv::COLOR_BayerBGGR2BGR;
		default:
		return -1;
		}
	}

        static constexpr int bayer_to_rgb_code(PixelFormat format)
	{
		switch (format) {
        case PixelFormat::BayerRG8:
                return cv::COLOR_BayerRGGB2RGB;
        case PixelFormat::BayerGR8:
                return cv::COLOR_BayerGRBG2RGB;
        case PixelFormat::BayerGB8:
                return cv::COLOR_BayerGBRG2RGB;
        case PixelFormat::BayerBG8:
                return cv::COLOR_BayerBGGR2RGB;
        }
        return -1;
	}

private:
	struct Config {
		EnemyColor enemy_color;

		int color_channel;
		int opposite_channel;

		int gray_threshold;
		int color_difference_threshold;

		int dilate_kernel_size;
		cv::Mat dilate_kernel;
	};

	static Config config_;

};
#endif