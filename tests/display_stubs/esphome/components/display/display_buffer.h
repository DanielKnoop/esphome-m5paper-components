// SPDX-License-Identifier: MIT
#pragma once
#include "esphome/core/component.h"
#include <algorithm>
namespace esphome {
struct Color {
  uint8_t r, g, b;
  static const Color BLACK, WHITE;
};
inline const Color Color::BLACK{0, 0, 0}, Color::WHITE{255, 255, 255};
namespace display {
enum DisplayType { DISPLAY_TYPE_GRAYSCALE };
class Display : public Component {
 public:
  virtual void fill(Color) {}
  void filled_rectangle(int, int, int, int, Color) {}
};
class DisplayBuffer : public Display {
 public:
  ~DisplayBuffer() { free(buffer_); }
  virtual DisplayType get_display_type() = 0;
  virtual void clear() {}
  bool external_writer{false};
  struct Clipping { bool is_set() { return false; } };
  Clipping get_clipping() { return {}; }
  int get_rotation() { return 0; }
 protected:
  virtual int get_width_internal() = 0;
  virtual int get_height_internal() = 0;
  virtual void draw_absolute_pixel_internal(int, int, Color) = 0;
  void init_internal_(size_t size) { buffer_ = static_cast<uint8_t *>(malloc(size)); clear(); }
  void do_update_() { if (!external_writer) fill(Color::BLACK); }
  uint8_t *buffer_{nullptr};
};
}
}
