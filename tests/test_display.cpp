// SPDX-License-Identifier: MIT
#include "components/m5paper_display/m5paper_display.h"
#include "components/m5paper_display/it8951_defines.h"
#include <esp_system.h>
#include <cassert>
#include <iostream>
#include <type_traits>
using namespace esphome;
using m5paper_display::M5PaperDisplay;
static_assert(!std::is_abstract_v<m5paper_display::FullRefreshAction<bool, void *>>);
class ExternalDisplay : public M5PaperDisplay {
 public:
  const uint8_t *pixels() const { return buffer_; }
};

void setup(M5PaperDisplay &d, InternalGPIOPin &power, InternalGPIOPin &busy) {
  d.set_reset_pin(&power);
  d.set_busy_pin(&busy);
  d.setup();
  assert(!d.is_failed());
}
std::vector<int> modes() {
  // Decode DPY_BUF_AREA's seven prefix/value argument pairs on the fake bus.
  std::vector<int> result;
  const auto &words = spi::bus.words;
  for (size_t i = 0; i + 11 < words.size(); ++i)
    if (words[i] == 0x6000 && words[i + 1] == IT8951_I80_CMD_DPY_BUF_AREA)
      result.push_back(words[i + 11]);
  return result;
}
void update(M5PaperDisplay &d, std::vector<int> expected) {
  spi::bus = {};
  d.update();
  assert(d.last_update_ok() && !spi::bus.selected);
  assert(modes() == expected);
}
int main() {
  InternalGPIOPin power, busy;
  M5PaperDisplay display;
  setup(display, power, busy);
  update(display, {0, 2}); // cold boot: INIT + GC16
  for (int i = 0; i < 10; ++i) update(display, {7});
  update(display, {0, 2}); // continuous operation cleans without reboot
  for (int i = 0; i < 9; ++i) update(display, {7});
  reset_reason = ESP_RST_DEEPSLEEP;
  M5PaperDisplay wake;
  setup(wake, power, busy);
  update(wake, {7});
  update(wake, {0, 2}); // retained count survives a simulated deep sleep
  spi::bus = {};
  wake.full_refresh();
  assert(wake.last_update_ok() && modes() == std::vector<int>({0, 2}));
  update(wake, {7});
  // Inject HRDY failure during command, framebuffer transfer and waveform read.
  // Every failure must release CS and force INIT+GC16 on the next attempt.
  for (int operation : {1, 8, 40, 550}) {
    spi::bus = {};
    spi::bus.fail_at = operation;
    wake.update();
    assert(!wake.last_update_ok() && !spi::bus.selected && wake.warning);
    update(wake, {0, 2});
  }
  spi::bus = {};
  spi::bus.busy_waveform = true;
  wake.update();
  assert(!wake.last_update_ok() && !spi::bus.selected);
  update(wake, {0, 2});
  // A failed update followed by a wake cannot trust retained panel RAM.
  spi::bus = {};
  spi::bus.fail_at = 1;
  wake.update();
  spi::bus = {};
  M5PaperDisplay retry;
  setup(retry, power, busy);
  update(retry, {0, 2});
  // Fail the second image transfer of a full refresh: INIT has already
  // erased the screen, but GC16 has not restored the page. A controller
  // stuck until power-cycle must be recovered within this same update.
  spi::bus = {};
  retry.full_refresh();
  int image_commands = 0, fail_after_init = -1;
  for (size_t i = 0; i < spi::bus.words.size(); ++i) {
    if (i > 0 && spi::bus.words[i - 1] == 0x6000 &&
        spi::bus.words[i] == IT8951_TCON_LD_IMG_AREA && ++image_commands == 2) {
      fail_after_init = spi::bus.word_operations[i];
      break;
    }
  }
  assert(fail_after_init > 0);
  spi::bus = {};
  spi::bus.fail_at = fail_after_init;
  spi::bus.reset_clears_failure = true;
  const auto failures_before = retry.get_failed_updates();
  const auto recovered_before = retry.get_recovered_updates();
  retry.full_refresh();
  assert(retry.last_update_ok() && !retry.warning && !spi::bus.selected);
  assert(spi::bus.power_cycles == 1);
  assert(modes() == std::vector<int>({0, 0, 2}));
  assert(retry.get_failed_updates() == failures_before + 1);
  assert(retry.get_recovered_updates() == recovered_before + 1);
  assert(std::string(retry.get_last_error()) == "page buffer transfer");
  update(retry, {7});
  assert(std::string(retry.get_last_error()) == "page buffer transfer");
  // A retained wake with an unresponsive controller falls back to cold init.
  spi::bus = {};
  spi::bus.fail_at = 1;
  spi::bus.reset_clears_failure = true;
  M5PaperDisplay stale_wake;
  const auto boots_before = retry.get_boot_count();
  setup(stale_wake, power, busy);
  assert(spi::bus.power_cycles == 1);
  assert(stale_wake.get_boot_count() == boots_before + 1);
  assert(stale_wake.get_failed_updates() == failures_before + 2);
  assert(stale_wake.get_recovered_updates() == recovered_before + 2);
  assert(std::string(stale_wake.get_last_error()) == "controller initialization");
  update(stale_wake, {0, 2});
  ExternalDisplay external;
  spi::bus = {};
  setup(external, power, busy);
  external.external_writer = true;
  external.fill(Color::WHITE);
  external.fast_fill_rect(0, 0, 1, 1, true);
  assert(external.pixels()[0] == 0x0F);
  const size_t bytes = m5paper_display::FrameBuffer::BYTES;
  // A full clean sends white independently of the external renderer's image.
  spi::bus = {};
  external.full_refresh();
  assert(external.last_update_ok() && external.pixels()[0] == 0x0F);
  assert(spi::bus.payload.size() == bytes * 2);
  assert(std::all_of(spi::bus.payload.begin(), spi::bus.payload.begin() + bytes,
                     [](uint8_t p) { return p == 0xFF; }));
  assert(spi::bus.payload[bytes] == 0x0F);
  // The same image also survives a reset/retry after INIT has erased the panel.
  spi::bus = {};
  spi::bus.fail_at = fail_after_init;
  spi::bus.reset_clears_failure = true;
  external.full_refresh();
  assert(external.last_update_ok() && external.pixels()[0] == 0x0F);
  assert(spi::bus.payload.back() == 0xFF);
  assert(spi::bus.payload[spi::bus.payload.size() - bytes] == 0x0F);
  std::cout << "Actual display driver: budget, retention, SPI failures and recovery passed\n";
}
