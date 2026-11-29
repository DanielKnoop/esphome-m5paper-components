// SPDX-License-Identifier: MIT
#include "components/m5paper_ui/m5paper_ui.h"
#include <cassert>
#include <iostream>
using namespace esphome;
int main() {
  m5paper_display::M5PaperDisplay display;
  m5paper_ui::M5PaperUi ui;
  ui.set_display(&display);
  simulated_millis = 0;
  ui.request_update();
  simulated_millis = 90;
  ui.request_update();
  simulated_millis = 189;
  ui.loop();
  assert(display.updates == 0);
  simulated_millis = 190;
  ui.loop();
  assert(display.updates == 1 && !ui.pending());
  // Rate limiting starts after the blocking waveform, not before it.
  ui.request_update();
  simulated_millis = 939;
  ui.loop();
  assert(display.updates == 1);
  simulated_millis = 940;
  ui.loop();
  assert(display.updates == 2);
  // Continuous changes cannot postpone the frame forever.
  for (int i = 0; i < 21; ++i) {
    simulated_millis = 2000 + i * 50;
    ui.request_update(); ui.loop();
  }
  assert(display.updates == 3);
  // Sleep flush bypasses debounce; repeated flushes do not repeat a frame.
  ui.request_update(); ui.flush(); ui.flush();
  assert(display.updates == 4 && ui.get_render_count() == 4 && !ui.pending());
  // Uptime rollover preserves the elapsed-time checks.
  m5paper_ui::M5PaperUi rollover;
  rollover.set_display(&display);
  simulated_millis = UINT32_MAX - 50;
  rollover.request_update();
  simulated_millis = 48; rollover.loop();
  assert(display.updates == 4);
  simulated_millis = 49; rollover.loop();
  assert(display.updates == 5);
  std::cout << "UI frame coalescing, waveform rate limit, bounded delay, sleep flush and uptime rollover passed\n";
}
