// SPDX-License-Identifier: MIT
#include "components/m5paper_display/framebuffer.h"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

using esphome::m5paper_display::FrameBuffer;

int main() {
  constexpr int GUARD = 32;
  std::vector<uint8_t> storage(FrameBuffer::BYTES + 2 * GUARD, 0xA5);
  auto *data = storage.data() + GUARD;
  FrameBuffer frame(data);
  std::mt19937 rng(20261122);
  size_t cases = 0;
  for (int rotation : {0, 90, 180, 270}) {
    const int lw = rotation % 180 ? FrameBuffer::HEIGHT : FrameBuffer::WIDTH;
    const int lh = rotation % 180 ? FrameBuffer::WIDTH : FrameBuffer::HEIGHT;
    for (int trial = 0; trial < 110; ++trial) {
      for (size_t i = 0; i < FrameBuffer::BYTES; ++i)
        data[i] = rng();
      std::vector<uint8_t> before(data, data + FrameBuffer::BYTES);
      int x = int(rng() % (lw + 40)) - 20;
      int y = int(rng() % (lh + 40)) - 20;
      int w = int(rng() % (lw + 40)) - 10;
      int h = int(rng() % (lh + 40)) - 10;
      if (trial == 0) { x = 0; y = 0; w = lw; h = lh; }
      if (trial == 1) { x = lw - 1; y = lh - 1; w = 1; h = 1; }
      if (trial == 2) { x = -1; y = -1; w = 2; h = 2; }
      if (trial == 3) { x = INT_MIN; y = INT_MIN; w = INT_MAX; h = INT_MAX; }
      if (trial == 4) { x = 10; y = 10; w = INT_MAX; h = INT_MAX; }
      if (trial == 5) { x = INT_MAX; y = INT_MAX; w = INT_MAX; h = INT_MAX; }
      if (trial == 6) { x = 1; y = 1; w = 1; h = 1; }
      if (trial == 7) { x = 0; y = 0; w = 0; h = lh; }
      const uint8_t shade = rng() & 15;
      frame.rectangle(x, y, w, h, shade, rotation);
      // Inverse mapping: determine what logical pixel each physical nibble
      // represents. Compare every pixel, including neighbors outside the rect.
      for (int py = 0; py < FrameBuffer::HEIGHT; ++py) {
        for (int px = 0; px < FrameBuffer::WIDTH; ++px) {
          int lx, ly;
          switch (rotation) {
            case 90: lx = py; ly = FrameBuffer::WIDTH - px - 1; break;
            case 180: lx = FrameBuffer::WIDTH - px - 1; ly = FrameBuffer::HEIGHT - py - 1; break;
            case 270: lx = FrameBuffer::HEIGHT - py - 1; ly = px; break;
            default: lx = px; ly = py;
          }
          const bool covered = w > 0 && h > 0 && lx >= x && ly >= y &&
                               int64_t(lx) < int64_t(x) + w && int64_t(ly) < int64_t(y) + h;
          const size_t index = py * (FrameBuffer::WIDTH / 2) + px / 2;
          const int shift = px % 2 ? 0 : 4;
          const int expected = covered ? shade : ((before[index] >> shift) & 15);
          assert(((data[index] >> shift) & 15) == expected);
        }
      }
      ++cases;
    }
  }
  for (int shade = 0; shade < 16; ++shade) {
    frame.fill(shade);
    for (size_t i = 0; i < FrameBuffer::BYTES; ++i)
      assert(data[i] == shade * 17);
  }
  frame.fill(15);
  frame.pixel(0, 0, 0);
  frame.pixel(959, 539, 2);
  assert(data[0] == 0x0F && data[FrameBuffer::BYTES - 1] == 0xF2);
  const std::vector<uint8_t> before(data, data + FrameBuffer::BYTES);
  for (auto xy : {std::pair{-1, 0}, {0, -1}, {960, 0}, {0, 540}, {INT_MAX, INT_MIN}})
    frame.pixel(xy.first, xy.second, 0);
  assert(std::equal(before.begin(), before.end(), data));
  for (int i = 0; i < GUARD; ++i)
    assert(storage[i] == 0xA5 && storage[GUARD + FrameBuffer::BYTES + i] == 0xA5);
  std::cout << cases << " rectangle cases, all shades, bounds and guard bytes passed\n";
}
