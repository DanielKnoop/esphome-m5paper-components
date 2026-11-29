// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Daniel Knoop
// IT8951 protocol adapted from M5Stack/M5EPD, see README.md and LICENSES/M5Stack-MIT.txt.
#pragma once

#include "esphome/components/display/display_buffer.h"
#include "esphome/components/spi/spi.h"
#include "esphome/core/automation.h"
#include "framebuffer.h"

namespace esphome::m5paper_display {

class M5PaperDisplay : public display::DisplayBuffer,
                      public spi::SPIDevice<spi::BIT_ORDER_MSB_FIRST, spi::CLOCK_POLARITY_LOW,
                                            spi::CLOCK_PHASE_LEADING, spi::DATA_RATE_20MHZ> {
 public:
  void setup() override;
  void update() override;
  void full_refresh();
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::PROCESSOR; }
  display::DisplayType get_display_type() override { return display::DISPLAY_TYPE_GRAYSCALE; }
  void set_reset_pin(InternalGPIOPin *pin) { reset_pin_ = pin; }
  void set_busy_pin(InternalGPIOPin *pin) { busy_pin_ = pin; }
  void clear() override;
  void fill(Color color) override;
  void fast_fill_rect(int x, int y, int w, int h, bool ink);
  uint32_t get_setup_total_ms() const { return setup_total_ms_; }
  bool last_update_ok() const { return last_update_ok_; }
  uint32_t get_failed_updates() const;
  uint32_t get_recovered_updates() const;
  uint32_t get_boot_count() const;
  const char *get_last_error() const;

 protected:
  int get_width_internal() override { return FrameBuffer::WIDTH; }
  int get_height_internal() override { return FrameBuffer::HEIGHT; }
  void draw_absolute_pixel_internal(int x, int y, Color color) override;
  bool ready_();
  bool send_(uint16_t prefix, uint16_t word);
  bool command_(uint16_t word) { return send_(0x6000, word); }
  bool word_(uint16_t word) { return send_(0x0000, word); }
  bool arguments_(uint16_t command, const uint16_t *values, size_t count);
  bool register_(uint16_t address, uint16_t value);
  bool idle_();
  bool transfer_(bool white = false);
  bool refresh_(uint16_t mode);
  bool initialize_controller_(bool reset);
  bool render_attempt_(bool full);
  void render_(bool full);
  static uint8_t shade_(Color color);

  InternalGPIOPin *reset_pin_{nullptr};
  InternalGPIOPin *busy_pin_{nullptr};
  uint32_t setup_total_ms_{0};
  bool initialized_{false};
  bool last_update_ok_{false};
};

template<typename... Ts> class FullRefreshAction : public Action<Ts...>, public Parented<M5PaperDisplay> {
 public:
  void play(const Ts &...x) override { this->parent_->full_refresh(); }
};

}  // namespace esphome::m5paper_display
