# ESPHome components for the original M5Paper

Hardware components for **M5Stack M5Paper K049** (ESP32, IT8951, GT911 and
BM8563). The LVGL development path uses **ESPHome 2026.11.1**, Python 3.13 and the Arduino framework.
Other M5Paper models, frameworks and ESPHome versions have not been validated.

| Component | Purpose |
| --- | --- |
| [`m5paper_display`](components/m5paper_display/README.md) | IT8951 adapter with 4-bit framebuffer, A2 updates and periodic INIT/GC16 cleaning |
| [`m5paper_power`](components/m5paper_power/README.md) | Holds the board's main and auxiliary power pins across deep sleep |
| [`gt911`](components/gt911/README.md) | ESPHome GT911 driver with input-only interrupt support, RTC pin restoration and stale-touch handling |
| [`pcf8563`](components/pcf8563/README.md) | ESPHome RTC driver adapted for BM8563 weekday and invalid-clock handling |
| [`m5paper_ui`](components/m5paper_ui/README.md) | Coalesces complete LVGL frames and flushes pending frames before sleep |

## Home Assistant Device Builder and LVGL

The [Device Builder guide](docs/device-builder.md) describes the reusable
[hardware/runtime package](packages/m5paper-lvgl.yaml), neutral
[demo pages](packages/demo-pages.yaml) and [adoptable project](project.yaml).
Pages and widgets are ordinary ESPHome LVGL YAML; builds and OTA updates can
run in Home Assistant. The local [LVGL example](examples/lvgl.yaml) is for
development. The earlier lambda-based [example](examples/basic.yaml) is retained.

## Usage

Add the components to your ESPHome configuration:

```yaml
external_components:
  - source: github://DanielKnoop/esphome-m5paper-components@main
    components: [m5paper_display, m5paper_power, gt911, pcf8563]
```

Pin the source to a reviewed commit for reproducible builds. The standalone
[example](examples/basic.yaml) documents the board wiring, draws a test pattern,
marks touches and exercises sleep/wake. It uses a local component path for
development; replace its `external_components` block with the block above when
using the GitHub source. No network account or application entities are required.

GPIO23 is the display controller's power rail despite the ESPHome option name
`reset_pin`. GPIO2 controls main power and GPIO5 auxiliary power. The display
uses a fixed controller RAM address and VCOM of 2300 mV for this board. It is
not a general-purpose IT8951 adapter.

## Display recovery and diagnostics

After ten successful A2 updates, the next update performs INIT and GC16. The
budget survives deep sleep. Detected update failures trigger one power-cycle
and full redraw; persistent failures return without an endless retry loop.
An unresponsive retained controller also falls back to cold initialization.

The display exposes `last_update_ok()`, `get_failed_updates()`,
`get_recovered_updates()`, `get_boot_count()` and `get_last_error()`. Counters and
the last error phase survive deep sleep in RTC memory, without flash writes.
They are not a persistent event log across power loss or arbitrary resets.

## Validation

```sh
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt
python3 tools/test.py
python3 tools/verify_sources.py
.venv/bin/esphome compile examples/basic.yaml
.venv/bin/esphome compile examples/lvgl.yaml
```

Host tests require `clang++` and run the actual C++ implementations with GPIO,
I2C and SPI stand-ins under ASan/UBSan. They cover framebuffer rotations and
clipping, RTC validity, retained refresh budgeting, transport failures,
controller recovery after INIT and RTC interrupt-pin restoration.

Basic display operation, navigation and sleep/wake were exercised on hardware
in an application using these components. The latest recovery changes have
passed host tests, firmware compilation, OTA installation and a successful
hardware display update. Repeated physical touch/wake verification and long-term
reliability testing of these latest changes remain open. Battery life and sleep
current have not been measured. The standalone example is compile-tested;
it has not itself been flashed as part of this verification.

## Sources and licenses

The component READMEs link to the exact upstream files and describe local
changes and licenses. This repository combines two directly adapted official
ESPHome components with two original adapters. The display uses M5Stack's
explicitly MIT-licensed M5EPD protocol reference and register definitions;
the power adapter uses the manufacturer's board pin definitions.

These sources were selected to replace an earlier component-fork chain whose
complete licensing could not be established. The old fork code and its history
are excluded. Copied/adapted sources and hardware design references are
distinguished in the source inventory.

Original contributions are MIT where the author holds the rights. Adapted
ESPHome C++ files remain GPLv3; the combined firmware is not exclusively MIT.
See [LICENSES.md](LICENSES.md) for file-level attribution and complete license
texts. [sources.json](sources.json) pins upstream sources and checksums.
`python3 tools/verify_sources.py --upstream` also verifies those upstream bytes.
