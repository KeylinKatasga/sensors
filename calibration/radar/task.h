#ifndef SENSORS_CALIBRATION_RADAR_TASK_H
#define SENSORS_CALIBRATION_RADAR_TASK_H

#include <cstdint>
#include <vector>

namespace calibration::radar {

// 原始量测和真实距离须对应同一反射目标；角度、距离的单位由设备接口约定。
struct RangeObservation {
        std::uint64_t timestamp_us{};
        double measured_distance_m{};
        double reference_distance_m{};
};

struct Result {
        double distance_scale{1.0};
        double distance_bias_m{};
};

} // namespace calibration::radar

#endif
