

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace rm2027::protocol {

/*
 * 完整帧格式：
 *
 * 0x3E | payload_length | payload | crc_low | crc_high
 */
inline constexpr std::uint8_t kFrameHead = 0x3E;
inline constexpr std::size_t kFrameHeadSize = 1;
inline constexpr std::size_t kLengthSize = 1;
inline constexpr std::size_t kCrcSize = 2;
inline constexpr std::size_t kFrameOverhead =
    kFrameHeadSize + kLengthSize + kCrcSize;

using Crc = std::array<std::uint8_t, kCrcSize>;

/*
 * CRC-16/Modbus
 *
 * 初始值：0xFFFF
 * 多项式：0xA001
 * 校验范围：payload，不含帧头与长度
 * 线上字节序：低字节在前，高字节在后
 */
inline Crc crc16(std::span<const std::uint8_t> payload) {
  std::uint16_t crc = 0xFFFF;

  for (const auto byte : payload) {
    crc ^= byte;

    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc & 1U)
          ? static_cast<std::uint16_t>((crc >> 1U) ^ 0xA001U)
          : static_cast<std::uint16_t>(crc >> 1U);
    }
  }

  return {
      static_cast<std::uint8_t>(crc & 0xFFU),
      static_cast<std::uint8_t>((crc >> 8U) & 0xFFU),
  };
}

/*
 * 供 Protocol::decode 使用。
 */
inline bool verify_crc(
    std::span<const std::uint8_t> payload,
    const Crc& received_crc) {
  return crc16(payload) == received_crc;
}

}  // namespace rm2027::protocol


/*
    帧头具体内容
*/

/*
    crc具体内容
*/

/*
    和protocol的链接函数/调用函数
*/