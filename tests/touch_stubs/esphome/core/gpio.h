// SPDX-License-Identifier: MIT
#pragma once
namespace esphome {
namespace gpio {
enum Flags { FLAG_INPUT, FLAG_OUTPUT };
enum InterruptType { INTERRUPT_RISING_EDGE, INTERRUPT_FALLING_EDGE };
}
class GPIOPin {
 public:
  virtual ~GPIOPin() = default;
  virtual bool is_internal() { return true; }
  // Model the distinction in the actual ESP32 backend: gpio_config()
  // restores the digital mux; gpio_set_direction() leaves RTC IO selected.
  virtual void setup() { rtc_mux = false; ++setup_calls; }
  void pin_mode(gpio::Flags) {}
  void digital_write(bool) {}
  bool rtc_mux{true};
  int setup_calls{0};
};
class InternalGPIOPin : public GPIOPin {};
}
