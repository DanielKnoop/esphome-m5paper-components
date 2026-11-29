# Validation of the LVGL path

Version **0.2.0**, ESPHome **2026.11.1**, original M5Paper K049, Arduino
framework. Results below describe the checks performed on 29 November 2026.

| Check | Result |
| --- | --- |
| Lambda and LVGL example builds | Passed |
| Application build in Home Assistant Device Builder | Passed |
| Encrypted OTA from Home Assistant | Passed |
| Five host suites with ASan/UBSan | Passed |
| Local source inventory and pinned upstream references | 22 local files and 13 references verified |
| LVGL counter, two-page navigation and back button | Confirmed on hardware |
| Explicit INIT/GC16 cleaning restores the external framebuffer | Confirmed on hardware |
| Application navigation with multiple room pages | Confirmed on hardware |
| Timer wake after an observed sleep phase | Confirmed through reported wake cause |
| Manual touch wake | Confirmed through reported wake cause `touch` |
| Manual wheel-button wake | Confirmed through reported wake cause `wheel` |

No display errors were reported during these checks. Hardware observations
do not replace the host failure-injection tests or establish long-term
reliability. Battery life, sleep current, extended offline operation and long
series of sleep/wake cycles remain unmeasured or unverified.

The full-clean regression checks the actual transmitted white INIT data and
the preserved externally rendered image. Recovery tests inject an interrupted
transfer after INIT and require a controller power-cycle to succeed. The UI
scheduler tests cover complete-frame coalescing, rate limiting after blocking
updates, bounded postponement, sleep flushing and uptime rollover.

The initial ADC sample is explicitly requested during boot. Battery protection
does not depend on the phase of the periodic 30-second ADC poller.

The standalone example and public project contain no application entities or
credentials. Hardware testing also used a separate private application;
its configuration and history are not distributed by this repository.
