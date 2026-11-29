# M5Paper power

Small ESPHome power adapter for the original **M5Paper K049**. It holds the
main and auxiliary power enables HIGH, including across ESP32 deep sleep.

## Origin

This is an **original adapter**, written from the manufacturer's board pin
definitions. There is no inherited component implementation in these files.
The earlier power adapter from the ESPHome fork chain was replaced because
its licensing could not be established.

The pinned hardware reference is
[M5Stack/M5EPD `M5EPD.h`](https://github.com/m5stack/M5EPD/blob/ef1be61debdd8a93873b081f54363945c00c4056/src/M5EPD.h)
at commit `ef1be61debdd8a93873b081f54363945c00c4056`:

| Board signal | GPIO | Responsibility |
| --- | --- | --- |
| `M5EPD_MAIN_PWR_PIN` | 2 | Main power, held by this component |
| `M5EPD_EXT_PWR_EN_PIN` | 5 | Auxiliary power, held by this component |
| `M5EPD_EPD_PWR_EN_PIN` | 23 | Display controller power, managed by `m5paper_display` |

This manufacturer file is recorded as a **design reference**, separately from
copied/adapted upstream code, in [sources.json](../../sources.json).

## Configuration

```yaml
m5paper_power:
  main_power_pin: GPIO2
  aux_power_pin: GPIO5
```

Tested with ESPHome **2026.11.1**, ESP32 and the Arduino framework. The component
does not measure battery voltage or provide a shutdown action. Sleep current
and battery life have not been measured; the auxiliary rail remains enabled.
See the [complete example](../../examples/basic.yaml) for board wiring.

## License

The adapter is **MIT** under this repository's [LICENSE](../../LICENSE).
The manufacturer's pinned reference also carries an
[MIT license](https://github.com/m5stack/M5EPD/blob/ef1be61debdd8a93873b081f54363945c00c4056/LICENSE).
See [LICENSES.md](../../LICENSES.md) for the repository's file-level attribution.
