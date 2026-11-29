// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Daniel Knoop
#pragma once
#include <cstdint>
namespace esphome::m5paper_display {
// Shared by retained RTC storage and the active driver. Ten successful A2
// updates is an initial conservative budget; panel measurements may tune it.
struct RefreshBudget {
  static constexpr uint32_t LIMIT = 10;
  uint32_t successful_a2{0};
  bool needs_full{true};
  bool full_required(bool requested) const { return requested || needs_full || successful_a2 >= LIMIT; }
  void finished(bool full, bool ok) {
    needs_full = !ok;
    if (ok) successful_a2 = full ? 0 : successful_a2 + 1;
  }
};
}
