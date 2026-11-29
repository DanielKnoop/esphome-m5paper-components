// SPDX-License-Identifier: MIT
#pragma once
#include <cstdint>
namespace esphome {
inline uint16_t encode_uint16(uint8_t hi, uint8_t lo) { return (hi << 8) | lo; }
}
