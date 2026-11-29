# M5Paper display

ESPHome display adapter for the original **M5Paper K049** and its IT8951
controller. Tested with ESPHome **2026.11.1**, ESP32 and the Arduino framework.

## Origin

This adapter was newly written for ESPHome using the protocol documented by
the manufacturer's **M5Stack/M5EPD** library at commit
[`ef1be61debdd8a93873b081f54363945c00c4056`](https://github.com/m5stack/M5EPD/tree/ef1be61debdd8a93873b081f54363945c00c4056):

| Reference | How it is used |
| --- | --- |
| [M5EPD_Driver.cpp](https://github.com/m5stack/M5EPD/blob/ef1be61debdd8a93873b081f54363945c00c4056/src/M5EPD_Driver.cpp) | Protocol reference for commands, controller RAM address and VCOM |
| [IT8951_Defines.h](https://github.com/m5stack/M5EPD/blob/ef1be61debdd8a93873b081f54363945c00c4056/src/utility/IT8951_Defines.h) | Copied into `it8951_defines.h`, with source and license notices |

The ESPHome adapter, framebuffer helpers, refresh budget and recovery logic
are original code. The earlier ESPHome display-fork chain was replaced because
licensing of all its inherited contributions could not be established.

## Behavior

- Four-bit framebuffer, rotation-aware drawing and optimized rectangle fills.
- A2 updates; after ten successful A2 updates, INIT followed by GC16 cleaning.
- Retained refresh budget and panel-validity state across deep sleep.
- Bounded transport waits, SPI chip-select release on errors, and one
  controller power-cycle/full-redraw attempt after an update failure.
- RTC-memory diagnostic counters and last error phase.
- White INIT data is streamed separately, preserving the framebuffer painted
  by LVGL during both cleaning and controller recovery.

`reset_pin` is GPIO23, the controller's **power-enable** pin. Fixed controller
RAM address `0x001236E0` and VCOM 2300 mV target this board. The complete wiring
and display lambda are in the [standalone example](../../examples/basic.yaml).

## License and verification

The adapter and copied register definitions are **MIT**, with M5Stack's notices
preserved. See the [pinned upstream license](https://github.com/m5stack/M5EPD/blob/ef1be61debdd8a93873b081f54363945c00c4056/LICENSE),
[file-level attribution](../../LICENSES.md) and [source/checksum inventory](../../sources.json).

Host tests exercise framebuffer geometry, retained budgeting, failed transfers,
waveform timeouts and recovery after INIT. Hardware and long-term testing limits
are recorded in the [repository README](../../README.md#validation).
