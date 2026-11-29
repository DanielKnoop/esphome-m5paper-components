// SPDX-License-Identifier: MIT
#include "components/gt911/touchscreen/gt911_touchscreen.h"
#include <esp_sleep.h>
#include <cassert>
#include <iostream>
using namespace esphome;
class Touch : public gt911::GT911Touchscreen {
 public:
  void edge() {
    // An RTC-muxed pin cannot deliver a digital hardware interrupt.
    if (interrupt_pin != nullptr && !interrupt_pin->rtc_mux) update_touches();
  }
};
int main() {
  for (int cause : {ESP_SLEEP_WAKEUP_UNDEFINED, ESP_SLEEP_WAKEUP_EXT0,
                    ESP_SLEEP_WAKEUP_EXT1, ESP_SLEEP_WAKEUP_TIMER}) {
    wake_cause = cause;
    InternalGPIOPin irq;
    Touch touch;
    touch.set_interrupt_pin(&irq);
    touch.registers[0x804D] = 1; // falling-edge GT911 configuration
    touch.registers[0x8049] = 2;
    touch.registers[0x804B] = 3;
    touch.setup();
    assert(!touch.failed && touch.can_proceed());
    assert(irq.setup_calls == 1 && !irq.rtc_mux);
    touch.registers[0x814E] = 0x81;
    touch.registers[0x814F] = 0;
    touch.registers[0x8150] = 123;
    touch.registers[0x8152] = 234;
    touch.edge();
    assert(touch.points.size() == 1);
    assert(touch.points[0].x == 123 && touch.points[0].y == 234);
    assert(touch.registers[0x814E] == 0);
  }
  std::cout << "GT911 actual driver: RTC mux restoration and touch delivery after all wake sources passed\n";
}
