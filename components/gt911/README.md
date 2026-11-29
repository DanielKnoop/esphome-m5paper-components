# GT911 touchscreen

Locally adapted **ESPHome GT911** driver for the original M5Paper K049.
Tested with ESPHome **2026.11.1** and the ESP32 Arduino framework.

## Origin

The code was taken directly from the official
[esphome/esphome GT911 component at `2026.6.4`](https://github.com/esphome/esphome/tree/2026.6.4/esphome/components/gt911).
The adapted implementation is based on the upstream
[touchscreen driver](https://github.com/esphome/esphome/blob/2026.6.4/esphome/components/gt911/touchscreen/gt911_touchscreen.cpp)
and [configuration schema](https://github.com/esphome/esphome/blob/2026.6.4/esphome/components/gt911/touchscreen/__init__.py).
Each inherited file is identified in [sources.json](../../sources.json), with
its upstream revision, original checksum and current local checksum.

## Local changes

- Accept an input-only internal interrupt pin, allowing the M5Paper's GPIO36.
- Fully initialize the internal interrupt pin after deep sleep, restoring
  its digital GPIO function after use as an RTC wake input.
- Flush stale touch data on wheel-button wake (`EXT0`) before attaching the
  interrupt. Touch wake (`EXT1`) preserves the waking touch data.
- Keep upstream attribution and identify local modifications in file headers.

GPIO36 can be shared with EXT1 wake through `allow_other_uses: true`. See the
[standalone example](../../examples/basic.yaml) for configuration. The stale-
touch handling is specific to this board's wake arrangement; confirm the
behavior before using the component on different hardware.

## License and verification

Under the [ESPHome `2026.6.4` license](https://github.com/esphome/esphome/blob/2026.6.4/LICENSE),
the adapted **C++ files remain GPLv3** and the **Python files are MIT**. Original
local contributions do not change the license of the inherited files. Complete
license texts are provided through [LICENSES.md](../../LICENSES.md).

Host tests compile the actual driver and model RTC GPIO restoration and touch
delivery for different wake causes. Manual touch and wheel wake were verified on hardware. Longer reliability
tests remain open; see the [validation record](../../docs/validation.md).
