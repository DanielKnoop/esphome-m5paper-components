// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Daniel Knoop
#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace esphome::m5paper_display {

// Native IT8951 order: two pixels per byte, left pixel in the high nibble.
// This helper has no ESPHome/Arduino dependencies so bounds and rotation can
// be verified on a host computer without driving the panel.
class FrameBuffer {
 public:
  static constexpr int WIDTH = 960;
  static constexpr int HEIGHT = 540;
  static constexpr size_t BYTES = WIDTH * HEIGHT / 2;

  explicit FrameBuffer(uint8_t *data) : data_(data) {}

  void fill(uint8_t shade) {
    shade &= 15;
    std::memset(data_, shade * 17, BYTES);
  }

  void pixel(int x, int y, uint8_t shade) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
      return;
    auto &value = data_[y * (WIDTH / 2) + x / 2];
    const uint8_t shift = (x & 1) ? 0 : 4;
    value = (value & ~(15 << shift)) | ((shade & 15) << shift);
  }

  void rectangle(int x, int y, int w, int h, uint8_t shade, int rotation) {
    if (w <= 0 || h <= 0)
      return;
    const bool sideways = rotation == 90 || rotation == 270;
    const int logical_width = sideways ? HEIGHT : WIDTH;
    const int logical_height = sideways ? WIDTH : HEIGHT;
    const int x0 = std::max(0, x);
    const int y0 = std::max(0, y);
    const int x1 = std::min<int64_t>(logical_width, int64_t(x) + w);
    const int y1 = std::min<int64_t>(logical_height, int64_t(y) + h);
    if (x0 >= x1 || y0 >= y1)
      return;
    int nx = x0, ny = y0, nw = x1 - x0, nh = y1 - y0;
    switch (rotation) {
      case 0: break;
      case 90:
        nx = WIDTH - y1; ny = x0; nw = y1 - y0; nh = x1 - x0;
        break;
      case 180:
        nx = WIDTH - x1; ny = HEIGHT - y1;
        break;
      case 270:
        nx = y0; ny = HEIGHT - x1; nw = y1 - y0; nh = x1 - x0;
        break;
      default: return;
    }
    shade &= 15;
    for (int row = ny; row < ny + nh; ++row) {
      int start = nx;
      const int end = nx + nw;
      if (start & 1)
        pixel(start++, row, shade);
      const int pairs = (end - start) / 2;
      std::memset(data_ + row * (WIDTH / 2) + start / 2, shade * 17, pairs);
      start += pairs * 2;
      if (start < end)
        pixel(start, row, shade);
    }
  }

 protected:
  uint8_t *data_;
};

}  // namespace esphome::m5paper_display
