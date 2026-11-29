// SPDX-License-Identifier: MIT
#pragma once
#include "esphome/core/component.h"
namespace esphome::m5paper_display {
class M5PaperDisplay {
 public:
  unsigned updates{0};
  void update() { ++updates; delay(500); }
};
}
