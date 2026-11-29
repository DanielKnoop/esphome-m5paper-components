# Using Home Assistant's ESPHome Device Builder

The LVGL package targets **ESPHome 2026.11.1**, the original M5Paper K049 and
the Arduino framework. Builds run in the Device Builder add-on; a development
checkout or a compiler on a separate computer is not needed.

## Existing or newly created device

Create a device through the normal Device Builder wizard, or edit its existing
configuration. Keep the generated device name, Wi-Fi, encrypted API and OTA
settings. Add:

```yaml
packages:
  m5paper:
    url: https://github.com/DanielKnoop/esphome-m5paper-components
    ref: v0.2.0
    files:
      - packages/m5paper-lvgl.yaml
      - packages/demo-pages.yaml
```

The package supplies the board, power, display, touchscreen, RTC, LVGL,
inactivity handling and battery protection. The demo supplies two pages with
a counter, navigation and a full-clean button. Your Wi-Fi/API/OTA settings and
HA entities stay in your own device configuration and secrets.

Choose **Install → Wirelessly** to build on Home Assistant and upload OTA.
Keep the device awake with the **Stay awake** switch while updating. A cold
start provides a five-minute maintenance grace period by default.

The Device Builder editor edits YAML. This package does not add a visual
drag-and-drop editor. Layout changes require a new build and upload.

## Your own pages

Remove `packages/demo-pages.yaml` from the package list, then define `lvgl:
pages:` in your device's YAML using normal ESPHome LVGL buttons, labels,
containers and actions. Keep the base package's `on_draw_end` callback so that
complete frames pass through the E-Paper scheduler. Bind HA states and actions
using standard ESPHome components and automations.

Use IDs with `!extend` to change package components, for example:

```yaml
switch:
  - id: !extend m5paper_stay_awake
    name: Stay awake
```

Supported substitutions include:

| Substitution | Default | Purpose |
| --- | --- | --- |
| `name` | `m5paper` | ESPHome node name |
| `friendly_name` | `M5Paper` | Device label |
| `m5paper_idle_timeout` | `45s` | Inactivity before sleep |
| `m5paper_sleep_duration` | `15min` | Timer wake interval |
| `m5paper_cold_start_grace_ms` | `300000` | Initial maintenance grace, milliseconds |
| `m5paper_timezone` | `UTC` | RTC timezone |
| `m5paper_components_source` | GitHub v0.2.0 tag | Component source; use a fixed commit for deployed devices |

Touch and wheel input restart the inactivity timer. A low or missing initial
battery measurement causes protective sleep. The battery percentage is an
approximation derived from voltage. The default package keeps every wake
interactive for the configured inactivity period; applications may add data-
synchronization conditions before invoking `m5paper_force_sleep` on timer wake.
Extend the `m5paper_before_sleep` script to update a final status message; the
runtime waits for that script before pausing LVGL and flushing the last frame.

## Adoption and reproducibility

[project.yaml](../project.yaml) supplies project metadata and `dashboard_import`
for adoption into Device Builder. It contains generic fallback provisioning
settings; keep Device Builder's generated per-device API/OTA credentials when
taking control. No private application or credentials are distributed.

For a deployed device, pin both the package ref and `m5paper_components_source`
to the same reviewed commit. A package pinned to a commit must not silently
load components from a moving branch.

The previous ESPHome 2026.6.4 component version remains available at commit
[`93ed82c`](https://github.com/DanielKnoop/esphome-m5paper-components/tree/93ed82cd83c84e1859fcfef77ec8ee460d9d6100).
