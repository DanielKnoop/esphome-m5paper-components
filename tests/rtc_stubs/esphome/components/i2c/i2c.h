// SPDX-License-Identifier: MIT
#pragma once
#include <array>
#include <cstring>
#include <cstdint>
namespace esphome::i2c {
class I2CDevice {
 public:
  std::array<uint8_t, 16> registers{};
  bool read_success{true}, write_success{true};
  int writes{0};
  bool read_bytes(uint8_t address, uint8_t *data, size_t size) {
    if (!read_success || address + size > registers.size()) return false;
    std::memcpy(data, registers.data() + address, size);
    return true;
  }
  bool write_bytes(uint8_t address, const uint8_t *data, size_t size) {
    if (!write_success || address + size > registers.size()) return false;
    ++writes;
    std::memcpy(registers.data() + address, data, size);
    return true;
  }
};
}
