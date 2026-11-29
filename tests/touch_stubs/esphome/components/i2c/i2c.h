// SPDX-License-Identifier: MIT
#pragma once
#include <array>
#include <cstdint>
#include <cstring>
namespace esphome::i2c {
enum ErrorCode { ERROR_OK, ERROR_UNKNOWN };
class I2CDevice {
 public:
  std::array<uint8_t, 65536> registers{};
  uint16_t reg{0};
  uint8_t address_{0x5D};
  ErrorCode write(const uint8_t *data, size_t size) {
    reg = (data[0] << 8) | data[1];
    if (size > 2) std::memcpy(registers.data() + reg, data + 2, size - 2);
    return ERROR_OK;
  }
  ErrorCode read(uint8_t *data, size_t size) {
    std::memcpy(data, registers.data() + reg, size);
    return ERROR_OK;
  }
};
}
