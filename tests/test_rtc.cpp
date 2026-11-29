// SPDX-License-Identifier: MIT
#include "components/pcf8563/pcf8563.h"
#include <cassert>
#include <iostream>
using esphome::pcf8563::PCF8563Component;

class TestRTC : public PCF8563Component {
 public:
  int decoded_weekday() const { return pcf8563_.reg.weekday; }
};

int main() {
  // Register-level fixture: Sunday 2026-11-22, 12:34:56, alarm registers unchanged.
  TestRTC rtc;
  rtc.registers = {0, 0, 0x56, 0x34, 0x12, 0x22, 0, 0x11, 0x26,
                   0x80, 0x81, 0x82, 0x83, 0, 0, 0};
  rtc.setup();
  assert(!rtc.is_failed());
  for (int weekday = 0; weekday < 7; ++weekday) {
    rtc.registers[6] = weekday;
    const int previous = rtc.synchronizations;
    rtc.read_time();
    assert(rtc.synchronizations == previous + 1);
    assert(rtc.decoded_weekday() == weekday);
    assert(esphome::ESPTime::last_recalc_weekday == weekday + 1);
  }
  int previous = rtc.synchronizations;
  rtc.registers[2] |= 0x80;  // Voltage-low flag must reject an otherwise valid date.
  rtc.read_time();
  assert(rtc.synchronizations == previous);
  rtc.registers[2] &= 0x7F;
  rtc.registers[0] |= 0x20;  // STOP flag must also reject it.
  rtc.read_time();
  assert(rtc.synchronizations == previous);

  auto &now = esphome::time::RealTimeClock::system_time;
  now = {.second=56, .minute=34, .hour=12, .day_of_week=1,
         .day_of_month=22, .day_of_year=0, .month=11, .year=2026};
  for (int weekday = 1; weekday <= 7; ++weekday) {
    now.day_of_week = weekday;
    rtc.registers[2] |= 0x80;
    rtc.registers[0] |= 0x20;
    const auto before = rtc.registers;
    rtc.write_time();
    assert(rtc.registers[6] == weekday - 1);
    assert(rtc.registers[2] == 0x56 && rtc.registers[0] == 0);
    for (int i = 9; i < 16; ++i)
      assert(rtc.registers[i] == before[i]);
  }
  const int writes = rtc.writes;
  now.year = 0;
  rtc.write_time();
  assert(rtc.writes == writes);
  now.year = 2026;
  rtc.read_success = false;
  rtc.write_time();
  assert(rtc.writes == writes);
  previous = rtc.synchronizations;
  rtc.read_time();
  assert(rtc.synchronizations == previous);
  TestRTC absent;
  absent.read_success = false;
  absent.setup();
  assert(absent.is_failed());
  std::cout << "RTC raw-register tests: weekdays, VL/STOP, register preservation and I2C failure passed\n";
}
