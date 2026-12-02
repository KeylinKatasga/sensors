#ifndef RM_2027_AUTOAIM_MESSAGE
#define RM_2027_AUTOAIM_MESSAGE

#include <cstdint>
#include "serial/serial.h"
#include "protocol/protocol.hpp"

PROTOCOL ReceMessage {
        float imu_yaw{};
        float imu_pitch{};
        float imu_roll{};
        float imu_yaw_vel{};
        float imu_pitch_vel{};
        float imu_roll_vel{};
        float imu_yaw_acc{};
        float imu_pitch_acc{};
        float imu_roll_acc{};
        float imu_quat_w{};
        float imu_quat_x{};
        float imu_quat_y{};
        float imu_quat_z{};
        std::int16_t order{};
        std::int16_t remaining_time_s{};
        std::int8_t sentry_behavior_mode{};
        std::uint8_t colour{};
        std::uint64_t system_time_point_us{};
        float vehicle_x_vel{};
        float vehicle_y_vel{};
};


PROTOCOL SendMessage {
        float yaw{-1.0F};
        float yaw_vel{-1.0F};
        float yaw_acc{-1.0F};
        float pitch{-1.0F};
        float pitch_vel{-1.0F};
        float pitch_acc{-1.0F};
        std::uint8_t enable_lock{};
        std::uint8_t enable_shoot{};
        std::int32_t autoaim_living_waterfall_flag{};
};

#endif //RM_2027_AUTOAIM_MESSAGE