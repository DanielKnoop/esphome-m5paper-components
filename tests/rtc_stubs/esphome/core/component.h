// SPDX-License-Identifier: MIT
// Minimal host stand-ins: tests compile the actual vendored RTC implementation.
#pragma once
#include <cstdint>

namespace esphome {
class Component {
 public:
  virtual ~Component() = default;
  virtual void setup() {}
  virtual void update() {}
  virtual void dump_config() {}
  void mark_failed() { failed_ = true; }
  bool is_failed() const { return failed_; }
 private:
  bool failed_{false};
};
template<typename... Ts> class Action { public: virtual void play(const Ts &...x) = 0; };
template<class T> class Parented { protected: T *parent_{}; };
struct ESPTime {
  uint8_t second{}, minute{}, hour{}, day_of_week{}, day_of_month{}, day_of_year{}, month{};
  uint16_t year{};
  uint32_t timestamp{};
  static inline int last_recalc_weekday = -1;
  void recalc_timestamp_utc(bool) { timestamp = 1; last_recalc_weekday = day_of_week; }
  bool is_valid(bool = true, bool = true) const {
    return year >= 2019 && month >= 1 && month <= 12 && day_of_month >= 1 && day_of_month <= 31 &&
           day_of_week >= 1 && day_of_week <= 7 && hour < 24 && minute < 60 && second < 60;
  }
};
}  // namespace esphome
