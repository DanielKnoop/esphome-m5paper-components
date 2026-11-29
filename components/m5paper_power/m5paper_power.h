// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Daniel Knoop
// New adapter based on M5Stack's documented Paper power pins (see README.md).
#pragma once
#include "esphome/core/component.h"
#include "esphome/core/gpio.h"
#include <driver/gpio.h>

namespace esphome::m5paper_power {

class M5PaperPower : public Component {
 public:
  void set_main_power_pin(InternalGPIOPin *pin) { main_ = pin; }
  void set_aux_power_pin(InternalGPIOPin *pin) { aux_ = pin; }
  float get_setup_priority() const override { return setup_priority::BUS; }
  void setup() override {
    // Keep both rails at the previously tested level across ESP32 deep sleep.
    // GPIO5 is the auxiliary rail, not a battery-voltage sensor.
    for (auto *pin : {main_, aux_}) {
      pin->setup();
      pin->digital_write(true);
      const auto number = static_cast<gpio_num_t>(pin->get_pin());
      gpio_hold_dis(number);
      gpio_hold_en(number);
    }
    gpio_deep_sleep_hold_en();
  }

 protected:
  InternalGPIOPin *main_{nullptr};
  InternalGPIOPin *aux_{nullptr};
};

}  // namespace esphome::m5paper_power
