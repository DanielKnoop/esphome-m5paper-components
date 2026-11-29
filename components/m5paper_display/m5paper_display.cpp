// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Daniel Knoop
// Protocol basis: M5Stack/M5EPD ef1be61debdd8a93873b081f54363945c00c4056
// src/M5EPD_Driver.cpp and src/utility/IT8951_Defines.h (MIT, Copyright M5Stack).
// New ESPHome adapter; no source imported from the m5paper_esphome fork chain.
#include "m5paper_display.h"
#include "it8951_defines.h"
#include "refresh_budget.h"
#include "esphome/core/application.h"
#include "esphome/core/log.h"
#include <driver/gpio.h>
#include <esp_attr.h>
#include <esp_system.h>

namespace esphome::m5paper_display {

static const char *const TAG = "m5paper_display";
// M5EPD's begin() uses this controller buffer address for the original M5Paper.
static constexpr uint16_t MEMORY_LOW = 0x36E0;
static constexpr uint16_t MEMORY_HIGH = 0x0012;
// Trust the retained image only after a completed transfer, waveform and sleep.
// An interrupted/failed refresh must not be followed by A2 against unknown RAM.
static RTC_DATA_ATTR bool panel_state_valid = false;
static RTC_DATA_ATTR RefreshBudget refresh_budget;
// Retained over deep sleep, without periodic flash writes. Readable through
// HA even when the failing render happened before the API was connected.
enum class Stage : uint8_t { NONE, INITIALIZE, RUN, INIT_TRANSFER, INIT_REFRESH, IMAGE_TRANSFER, IMAGE_REFRESH, SLEEP };
static RTC_DATA_ATTR uint32_t failed_updates = 0;
static RTC_DATA_ATTR uint32_t recovered_updates = 0;
static RTC_DATA_ATTR uint32_t boot_count = 0;
static RTC_DATA_ATTR Stage last_error = Stage::NONE;
static Stage stage = Stage::NONE;

uint32_t M5PaperDisplay::get_failed_updates() const { return failed_updates; }
uint32_t M5PaperDisplay::get_recovered_updates() const { return recovered_updates; }
uint32_t M5PaperDisplay::get_boot_count() const { return boot_count; }
const char *M5PaperDisplay::get_last_error() const {
  switch (last_error) {
    case Stage::INITIALIZE: return "controller initialization";
    case Stage::RUN: return "controller wake / idle";
    case Stage::INIT_TRANSFER: return "white buffer transfer";
    case Stage::INIT_REFRESH: return "INIT waveform";
    case Stage::IMAGE_TRANSFER: return "page buffer transfer";
    case Stage::IMAGE_REFRESH: return "page waveform";
    case Stage::SLEEP: return "controller sleep";
    default: return "none";
  }
}

bool M5PaperDisplay::ready_() {
  const uint32_t start = millis();
  while (!busy_pin_->digital_read()) {
    if (millis() - start >= 3000) {
      ESP_LOGE(TAG, "HRDY timeout");
      return false;
    }
    App.feed_wdt();
    delay(1);
  }
  return true;
}

bool M5PaperDisplay::send_(uint16_t prefix, uint16_t word) {
  if (!ready_())
    return false;
  enable();
  write_byte16(prefix);
  const bool ok = ready_();
  if (ok)
    write_byte16(word);
  disable();  // Always release CS, including timeout paths.
  return ok;
}

bool M5PaperDisplay::arguments_(uint16_t cmd, const uint16_t *values, size_t count) {
  if (!command_(cmd))
    return false;
  for (size_t i = 0; i < count; ++i) {
    if (!word_(values[i]))
      return false;
  }
  return true;
}

bool M5PaperDisplay::register_(uint16_t address, uint16_t value) {
  const uint16_t args[] = {address, value};
  return arguments_(IT8951_TCON_REG_WR, args, 2);
}

bool M5PaperDisplay::idle_() {
  const uint32_t start = millis();
  do {
    if (!command_(IT8951_TCON_REG_RD) || !word_(IT8951_LUTAFSR) || !ready_())
      return false;
    enable();
    write_byte16(0x1000);
    bool ok = ready_();
    uint8_t data[2] = {};
    if (ok) {
      write_byte16(0);  // IT8951 read dummy word.
      ok = ready_();
      if (ok)
        read_array(data, sizeof(data));
    }
    disable();
    if (!ok)
      return false;
    if (data[0] == 0 && data[1] == 0)
      return true;
    App.feed_wdt();
    delay(1);
  } while (millis() - start < 5000);
  ESP_LOGE(TAG, "Waveform engine timeout");
  return false;
}

bool M5PaperDisplay::initialize_controller_(bool reset) {
  stage = Stage::INITIALIZE;
  if (reset) {
    // GPIO23 is a held power rail: release the hold before power-cycling.
    gpio_hold_dis(static_cast<gpio_num_t>(reset_pin_->get_pin()));
    reset_pin_->digital_write(false);
    delay(100);
    reset_pin_->digital_write(true);
    // GPIO23 powers the controller; wait for its firmware after cold power-on.
    for (int i = 0; i < 100; ++i) {
      App.feed_wdt();
      delay(10);
    }
  }
  gpio_hold_en(static_cast<gpio_num_t>(reset_pin_->get_pin()));
  gpio_deep_sleep_hold_en();
  const uint16_t vcom[] = {1, 2300};
  return command_(IT8951_TCON_SYS_RUN) && register_(IT8951_I80CPCR, 1) &&
         arguments_(IT8951_I80_CMD_VCOM, vcom, 2);
}

void M5PaperDisplay::setup() {
  ++boot_count;
  const uint32_t start = millis();
  const bool retained = esp_reset_reason() == ESP_RST_DEEPSLEEP && panel_state_valid;
  if (!retained) refresh_budget = RefreshBudget{};
  panel_state_valid = false;
  spi_setup();
  busy_pin_->setup();
  reset_pin_->setup();
  reset_pin_->digital_write(true);
  // Release any previous pad hold only after its output register is HIGH.
  gpio_hold_dis(static_cast<gpio_num_t>(reset_pin_->get_pin()));
  bool ok = initialize_controller_(!retained);
  if (!ok && retained) {
    // A stale retained flag must not permanently disable the component.
    refresh_budget = RefreshBudget{};
    ++failed_updates;
    last_error = stage;
    ok = initialize_controller_(true);
    if (ok) ++recovered_updates;
  }
  if (!ok) {
    if (!retained) ++failed_updates;
    last_error = stage;
    mark_failed();
    return;
  }
  // init_internal_ invokes our constant-time clear(), not a pixel-wise fill.
  init_internal_(FrameBuffer::BYTES);
  if (buffer_ == nullptr) {
    mark_failed();
    return;
  }
  initialized_ = true;
  setup_total_ms_ = millis() - start;
}

uint8_t M5PaperDisplay::shade_(Color color) {
  return (54U * color.r + 183U * color.g + 19U * color.b) >> 12;
}

void M5PaperDisplay::draw_absolute_pixel_internal(int x, int y, Color color) {
  if (buffer_ != nullptr)
    FrameBuffer(buffer_).pixel(x, y, shade_(color));
}

void M5PaperDisplay::clear() { fill(Color::WHITE); }

void M5PaperDisplay::fill(Color color) {
  if (get_clipping().is_set()) {
    display::Display::fill(color);
    return;
  }
  if (buffer_ != nullptr)
    FrameBuffer(buffer_).fill(shade_(color));
}

void M5PaperDisplay::fast_fill_rect(int x, int y, int w, int h, bool ink) {
  if (buffer_ == nullptr)
    return;
  if (get_clipping().is_set()) {
    filled_rectangle(x, y, w, h, ink ? Color::BLACK : Color::WHITE);
    return;
  }
  FrameBuffer(buffer_).rectangle(x, y, w, h, ink ? 0 : 15, static_cast<int>(get_rotation()));
  App.feed_wdt();
}

bool M5PaperDisplay::transfer_(bool white) {
  const uint16_t area[] = {
      (IT8951_LDIMG_B_ENDIAN << 8) | (IT8951_4BPP << 4), 0, 0, FrameBuffer::WIDTH, FrameBuffer::HEIGHT};
  if (!register_(IT8951_LISAR + 2, MEMORY_HIGH) || !register_(IT8951_LISAR, MEMORY_LOW) ||
      !arguments_(IT8951_TCON_LD_IMG_AREA, area, 5) || !ready_())
    return false;
  enable();
  write_byte16(0x0000);
  const bool ok = ready_();
  if (ok) {
    // INIT must not destroy a framebuffer painted by an external renderer
    // such as LVGL: unlike a lambda, it is not repainted by do_update_().
    uint8_t white_chunk[512];
    if (white) std::fill_n(white_chunk, sizeof(white_chunk), 0xFF);
    for (size_t offset = 0; offset < FrameBuffer::BYTES; offset += 512) {
      const size_t count = std::min<size_t>(512, FrameBuffer::BYTES - offset);
      write_array(white ? white_chunk : buffer_ + offset, count);
      App.feed_wdt();
    }
  }
  disable();
  return ok && command_(IT8951_TCON_LD_IMG_END);
}

bool M5PaperDisplay::refresh_(uint16_t mode) {
  const uint16_t args[] = {0, 0, FrameBuffer::WIDTH, FrameBuffer::HEIGHT, mode, MEMORY_LOW, MEMORY_HIGH};
  return idle_() && arguments_(IT8951_I80_CMD_DPY_BUF_AREA, args, 7) && idle_();
}

bool M5PaperDisplay::render_attempt_(bool full) {
  const uint32_t start = millis();
  stage = Stage::RUN;
  bool ok = command_(IT8951_TCON_SYS_RUN) && idle_();
  if (ok && full) {
    stage = Stage::INIT_TRANSFER;
    ok = transfer_(true);
    if (ok) {
      stage = Stage::INIT_REFRESH;
      ok = refresh_(0);  // INIT removes accumulated ghosting.
    }
  }
  const uint32_t render_start = millis();
  if (ok)
    do_update_();
  const uint32_t render_ms = millis() - render_start;
  if (ok) {
    stage = Stage::IMAGE_TRANSFER;
    ok = transfer_();
  }
  if (ok) {
    stage = Stage::IMAGE_REFRESH;
    ok = refresh_(full ? 2 : 7);  // GC16 or A2.
  }
  // Do not put the controller to sleep until its waveform has finished.
  if (ok) {
    stage = Stage::SLEEP;
    ok = command_(IT8951_TCON_SLEEP);
  }
  ESP_LOGI(TAG, "update: full=%s render=%ums total=%ums success=%s", YESNO(full),
           static_cast<unsigned>(render_ms), static_cast<unsigned>(millis() - start), YESNO(ok));
  return ok;
}

void M5PaperDisplay::render_(bool full) {
  last_update_ok_ = false;
  if (!initialized_ || is_failed())
    return;
  full = refresh_budget.full_required(full);
  panel_state_valid = false;
  bool ok = render_attempt_(full);
  refresh_budget.finished(full, ok);
  if (!ok) {
    // INIT can already have erased the panel. Do not simply leave a white
    // screen for the caller to freeze in deep sleep. One power-cycle and
    // complete redraw also clears an interrupted SPI command sequence.
    ESP_LOGE(TAG, "Display update failed; power-cycling controller and retrying full refresh once");
    ++failed_updates;
    last_error = stage;
    full = true;
    ok = initialize_controller_(true) && render_attempt_(true);
    refresh_budget.finished(full, ok);
    if (ok) {
      ++recovered_updates;
    } else {
      last_error = stage;
    }
  }
  last_update_ok_ = ok;
  panel_state_valid = ok;
  if (ok)
    status_clear_warning();
  else
    status_set_warning();
}

void M5PaperDisplay::update() { render_(false); }
void M5PaperDisplay::full_refresh() { render_(true); }

void M5PaperDisplay::dump_config() {
  LOG_DISPLAY("", "M5Paper IT8951 (M5EPD protocol)", this);
  LOG_PIN("  Controller power: ", reset_pin_);
  LOG_PIN("  HRDY: ", busy_pin_);
}

}  // namespace esphome::m5paper_display
