// SPDX-License-Identifier: MIT
#pragma once
#include "esphome/core/component.h"
namespace esphome::time {
class RealTimeClock : public Component {
 public:
  static inline ESPTime system_time{};
  static ESPTime utcnow() { return system_time; }
  int synchronizations{0};
 protected:
  void synchronize_epoch_(uint32_t) { ++synchronizations; }
};
}
