# Sources and licenses

`LICENSE` contains the MIT license for original contributions by Daniel Knoop.
It does not replace the licenses of adapted files.

| Files | License and source |
| --- | --- |
| `components/m5paper_power/` | MIT, original board power adapter |
| `components/m5paper_ui/` | MIT, original complete-frame scheduler |
| `components/m5paper_display/` except register header | MIT, original ESPHome adapter based on the M5EPD protocol |
| `components/m5paper_display/it8951_defines.h` | MIT, Copyright M5Stack; M5EPD `ef1be61debdd8a93873b081f54363945c00c4056` |
| `components/gt911/**/*.cpp`, `components/gt911/**/*.h` | GPLv3, ESPHome `2026.6.4`, local modifications identified in source |
| `components/pcf8563/*.cpp`, `components/pcf8563/*.h` | GPLv3, ESPHome `2026.6.4`, local modifications identified in source |
| Python files adapted from ESPHome | MIT under the ESPHome license |
| Original tests, tools, documentation and example | MIT |

The complete ESPHome GPLv3 and MIT license texts are in
[LICENSES/ESPHome-LICENSE.txt](LICENSES/ESPHome-LICENSE.txt). The M5Stack MIT
license is in [LICENSES/M5Stack-MIT.txt](LICENSES/M5Stack-MIT.txt).
Modifications to GPLv3 files remain GPLv3 as a whole. Original contributions
are MIT only to the extent that the author holds the rights.

[sources.json](sources.json) lists upstream revisions, upstream checksums and
local checksums. `tools/verify_sources.py` checks the local inventory; its
`--upstream` option also checks the pinned upstream files. The historical
dashboard and its unrelated component fork chain are not included.

Each component has its own README with direct upstream links and a description
of local changes. `upstream` entries identify copied/adapted code or protocol
references; separate `design_references` entries identify manufacturer hardware
information consulted for original code. Both kinds of reference are pinned
and checked by `--upstream`.

Firmware combining these components contains GPLv3 code. Distribution must
meet the applicable GPLv3 source requirements, including modifications and
build scripts needed to reproduce it. ESPHome, Arduino, ESP-IDF and other
dependencies retain their own licenses. This source inventory is not a full
license inventory for a compiled firmware release. No firmware binaries are
distributed by this repository.
