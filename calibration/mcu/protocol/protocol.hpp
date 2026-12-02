#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <vector>

#include <serial/serial.h>
#include "crc.h"

#define PROTOCOL struct __attribute__((packed))

namespace rm2027::protocol {

template<typename T>
concept Message =
    std::is_trivially_copyable_v<T> &&
    std::is_standard_layout_v<T> &&
    (sizeof(T) <= std::numeric_limits<std::uint8_t>::max());//定义message

class Protocol {
 public:
  template<Message T>
  static std::vector<std::uint8_t> encode(const T& message) {//encode 自动生成完整帧
    std::vector<std::uint8_t> frame(sizeof(T) + 4);

    frame[0] = kFrameHead;
    frame[1] = static_cast<std::uint8_t>(sizeof(T));
    std::memcpy(frame.data() + 2, &message, sizeof(T));

    const auto crc = crc16(
        std::span<const std::uint8_t>{frame.data() + 2, sizeof(T)});
    frame[sizeof(T) + 2] = crc[0];
    frame[sizeof(T) + 3] = crc[1];

    return frame;
  }

  template<Message T>
  static void send(serial::Serial& serial, const T& message) {
    const auto frame = encode(message);
    if (serial.write(frame) != frame.size()) {
      throw std::runtime_error("incomplete serial frame write");
    }
  }//调用encode，生成完成后转移给serial发送

  template<Message T>
  static std::optional<T> decode(std::span<const std::uint8_t> frame) {
    if (frame.size() != sizeof(T) + 4 ||
        frame[0] != kFrameHead ||
        frame[1] != sizeof(T)) {
      return std::nullopt;
    }//decode，解码，对于接受信息而言，把帧头和crc拆离和验证/拆解失败就返回错误

    const auto payload = frame.subspan(2, sizeof(T));
    const auto expected_crc = crc16(payload);

    if (frame[sizeof(T) + 2] != expected_crc[0] ||
        frame[sizeof(T) + 3] != expected_crc[1]) {
      return std::nullopt;
    }

    T message{};
    std::memcpy(&message, payload.data(), sizeof(T));
    return message;
  }

  template<Message T>
  static std::optional<T> receive(serial::Serial& serial) {//反复检测帧头，因此串口刚启动时即使从半帧中间开始读，
    //                                                      也能重新找到帧头。CRC 错误会返回 nullopt；业务层通常继续下一次 receive 即可
    std::uint8_t byte{};

    do {
      read_exact(serial, &byte, 1);
    } while (byte != kFrameHead);

    read_exact(serial, &byte, 1);
    const auto payload_size = static_cast<std::size_t>(byte);

    std::vector<std::uint8_t> frame(payload_size + 4);
    frame[0] = kFrameHead;
    frame[1] = byte;
    read_exact(serial, frame.data() + 2, payload_size + 2);

    return decode<T>(frame);
  }

 private:
  static void read_exact(
      serial::Serial& serial,
      std::uint8_t* data,
      std::size_t size) {
    std::size_t offset = 0;

    while (offset < size) {
      const auto read_size = serial.read(data + offset, size - offset);
      if (read_size == 0) {
        throw std::runtime_error("serial read timeout");
      }
      offset += read_size;
    }
  }
};

}  // namespace rm2027::protocol