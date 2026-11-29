# PCF8563 / M5Paper BM8563 RTC

Locally adapted **ESPHome PCF8563** driver, used with the compatible clock
register layout of the original M5Paper K049's BM8563. Tested with ESPHome
**2026.11.1** and the ESP32 Arduino framework.

## Origin

The source is the official
[esphome/esphome PCF8563 component at `2026.6.4`](https://github.com/esphome/esphome/tree/2026.6.4/esphome/components/pcf8563),
particularly [pcf8563.cpp](https://github.com/esphome/esphome/blob/2026.6.4/esphome/components/pcf8563/pcf8563.cpp)
and [pcf8563.h](https://github.com/esphome/esphome/blob/2026.6.4/esphome/components/pcf8563/pcf8563.h).
It replaced the earlier BM8563 implementation inherited through a separate
fork chain whose complete licensing could not be established.

The earlier BM8563 fork code was not used for this replacement. Per-file
upstream revisions, original checksums and local checksums are recorded in
[sources.json](../../sources.json).

## Local changes

- Convert RTC weekdays 0–6 to ESPHome weekdays 1–7, and back when writing.
- Reject halted clocks and clocks with the voltage-low validity flag set.
- Refresh the register image before writing; clear STOP and voltage-low
  flags when writing valid time while preserving unrelated register fields.
- Keep upstream attribution and mark locally modified files.

Configure `time: platform: pcf8563` and use `pcf8563.read_time` /
`pcf8563.write_time` as shown in the [standalone example](../../examples/basic.yaml).
This adaptation covers clock reading and writing; RTC alarm-based wake is
not provided by this component.

## License and verification

Under the [ESPHome `2026.6.4` license](https://github.com/esphome/esphome/blob/2026.6.4/LICENSE),
the adapted **C++ files remain GPLv3** and the **Python files are MIT**. Local
MIT contributions do not relicense the adapted C++ files as a whole. Complete
license texts and attribution are in [LICENSES.md](../../LICENSES.md).

Host tests exercise weekdays, invalid-clock flags, register preservation and
I2C failures. Power-loss and long-term hardware testing limits are documented
in the [repository README](../../README.md#validation).
