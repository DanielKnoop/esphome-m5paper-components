# ESPHome components for the original M5Paper

Hardware components for **M5Stack M5Paper K049** (ESP32, IT8951, GT911 and
BM8563). Tested with **ESPHome 2026.6.4**, Python 3.13 and the Arduino framework.
Other M5Paper models, frameworks and ESPHome versions have not been validated.

| Component | Purpose |
| --- | --- |
| `m5paper_display` | IT8951 adapter with 4-bit framebuffer, A2 updates and periodic INIT/GC16 cleaning |
| `m5paper_power` | Holds the board's main and auxiliary power pins across deep sleep |
| `gt911` | ESPHome GT911 driver with input-only interrupt support, RTC pin restoration and stale-touch handling |
| `pcf8563` | ESPHome RTC driver adapted for BM8563 weekday and invalid-clock handling |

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

Original contributions are MIT where the author holds the rights. Adapted
ESPHome C++ files remain GPLv3; the combined firmware is not exclusively MIT.
See [LICENSES.md](LICENSES.md) for file-level attribution and complete license
texts. [sources.json](sources.json) pins upstream sources and checksums.
`python3 tools/verify_sources.py --upstream` also verifies those upstream bytes.
