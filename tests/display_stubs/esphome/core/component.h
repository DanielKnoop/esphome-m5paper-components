// SPDX-License-Identifier: MIT
#pragma once
#include <cstdint>
#include <cstdlib>
#include "esphome/components/spi/spi.h"
namespace esphome {
inline uint32_t simulated_millis = 0;
inline uint32_t millis() { return simulated_millis; }
inline void delay(uint32_t ms) { simulated_millis += ms; }
namespace setup_priority { constexpr float PROCESSOR = 400; }
class InternalGPIOPin {
 public:
  bool value{true};
  void setup() {}
  bool digital_read() { return value && (spi::bus.fail_at < 0 || spi::bus.operations < spi::bus.fail_at); }
  void digital_write(bool v) {
    if (!v) {
      ++spi::bus.power_cycles;
      if (spi::bus.reset_clears_failure) spi::bus.fail_at = -1;
    }
    value = v;
  }
  int get_pin() { return 23; }
};
class Component {
 public:
  virtual ~Component() = default;
  virtual void setup() {}
  virtual void update() {}
  virtual void loop() {}
  virtual void dump_config() {}
  virtual float get_setup_priority() const { return 0; }
  void mark_failed() { failed = true; }
  bool is_failed() { return failed; }
  void status_clear_warning() { warning = false; }
  void status_set_warning() { warning = true; }
  bool failed{false}, warning{false};
};
}
