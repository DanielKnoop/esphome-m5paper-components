// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Daniel Knoop
#pragma once
#include "esphome/core/component.h"
#include "esphome/core/automation.h"
#include "esphome/components/m5paper_display/m5paper_display.h"

namespace esphome::m5paper_ui {

// Receives complete LVGL frames through on_draw_end. Partial LVGL buffer
// flushes never start a physical waveform. The synchronous display driver
// owns its transport recovery; this scheduler does not retry indefinitely.
class M5PaperUi : public Component {
 public:
  void set_display(m5paper_display::M5PaperDisplay *display) { display_ = display; }
  void set_debounce(uint32_t ms) { debounce_ms_ = ms; }
  void set_min_interval(uint32_t ms) { min_interval_ms_ = ms; }
  void set_max_delay(uint32_t ms) { max_delay_ms_ = ms; }
  void request_update() {
    const uint32_t now = millis();
    if (!pending_) first_request_ms_ = now;
    last_request_ms_ = now;
    pending_ = true;
  }
  void loop() override {
    if (!pending_) return;
    const uint32_t now = millis();
    if (has_updated_ && now - last_update_ms_ < min_interval_ms_) return;
    if (now - last_request_ms_ >= debounce_ms_ || now - first_request_ms_ >= max_delay_ms_) flush();
  }
  void flush() {
    if (!pending_ || display_ == nullptr) return;
    pending_ = false;
    display_->update();
    last_update_ms_ = millis();
    has_updated_ = true;
    ++render_count_;
  }
  bool pending() const { return pending_; }
  uint32_t get_render_count() const { return render_count_; }

 protected:
  m5paper_display::M5PaperDisplay *display_{nullptr};
  uint32_t debounce_ms_{100}, min_interval_ms_{250}, max_delay_ms_{1000};
  uint32_t first_request_ms_{0}, last_request_ms_{0}, last_update_ms_{0}, render_count_{0};
  bool pending_{false}, has_updated_{false};
};

template<typename... Ts> class RequestUpdateAction : public Action<Ts...>, public Parented<M5PaperUi> {
 public:
  void play(const Ts &...x) override { this->parent_->request_update(); }
};
template<typename... Ts> class FlushAction : public Action<Ts...>, public Parented<M5PaperUi> {
 public:
  void play(const Ts &...x) override { this->parent_->flush(); }
};
}  // namespace esphome::m5paper_ui
