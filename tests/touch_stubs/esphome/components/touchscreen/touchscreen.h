// SPDX-License-Identifier: MIT
#pragma once
#include "esphome/core/component.h"
#include "esphome/core/gpio.h"
#include <vector>
namespace esphome::touchscreen {
class Touchscreen : public Component {
 public:
  struct Point { uint16_t id, x, y; };
  std::vector<Point> points;
 protected:
  virtual void update_touches() = 0;
  void attach_interrupt_(InternalGPIOPin *pin, gpio::InterruptType) { interrupt_pin = pin; }
  void add_raw_touch_position_(uint16_t id, uint16_t x, uint16_t y) { points.push_back({id, x, y}); }
  InternalGPIOPin *interrupt_pin{nullptr};
  bool skip_update_{false}, swap_x_y_{false};
  uint16_t x_raw_max_{0}, y_raw_max_{0};
};
}
