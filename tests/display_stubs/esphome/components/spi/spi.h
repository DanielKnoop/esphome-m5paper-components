// SPDX-License-Identifier: MIT
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>
namespace esphome::spi {
enum { BIT_ORDER_MSB_FIRST, CLOCK_POLARITY_LOW, CLOCK_PHASE_LEADING, DATA_RATE_20MHZ };
struct Bus {
  bool selected{false};
  int fail_at{-1}, operations{0};
  bool busy_waveform{false};
  bool reset_clears_failure{false};
  int power_cycles{0};
  std::vector<uint16_t> words;
  std::vector<int> word_operations;
  std::vector<uint8_t> payload;
  void step() { ++operations; }
};
inline Bus bus;
template<int, int, int, int> class SPIDevice {
 public:
  void spi_setup() {}
  void enable() { bus.selected = true; }
  void disable() { bus.selected = false; }
  void write_byte16(uint16_t w) { bus.step(); bus.words.push_back(w); bus.word_operations.push_back(bus.operations); }
  void write_array(const uint8_t *data, size_t size) {
    bus.step(); bus.payload.insert(bus.payload.end(), data, data + size);
  }
  void read_array(uint8_t *data, size_t count) {
    bus.step(); memset(data, bus.busy_waveform ? 1 : 0, count);
  }
};
}
