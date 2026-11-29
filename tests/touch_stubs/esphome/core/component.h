// SPDX-License-Identifier: MIT
#pragma once
#include <cstdint>
namespace esphome {
class Component {
 public:
  virtual ~Component() = default;
  virtual void setup() {}
  virtual void dump_config() {}
  virtual bool can_proceed() { return true; }
  void mark_failed(const char *) { failed = true; }
  void status_set_warning(const char *) {}
  template<class F> void set_timeout(unsigned, F f) { f(); }
  bool failed{false};
};
}
