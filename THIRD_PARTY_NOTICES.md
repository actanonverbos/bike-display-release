# Third-party dependency and asset notices

This repository does not vendor dependency source. Its firmware build downloads:

| Dependency | Pinned version | Upstream licence | Use |
|---|---:|---|---|
| Arduino core for ESP32 | 3.2.0 | LGPL-2.1-or-later | Board core and ESP32 APIs |
| LVGL | 9.6.0 | MIT (LVGL core) | Embedded UI library and bundled Montserrat fonts |
| Adafruit ST7796S driver | commit `d568339f957380ceb05dda57f6712c2704a6394f` | MIT | Basis of the panel initialization sequence |

The ESP32 board package also links precompiled libraries produced from ESP-IDF
5.4 (`2f7dcd862a`) and component dependencies. ESP-IDF's original code is
principally Apache-2.0, while included components use additional licences (for
example Newlib's BSD terms). The exact linked binary therefore cannot be covered
by the top-level Arduino package label alone.

For a source-only repository, CI downloads these dependencies from their upstream
packages and does not commit them here. Before distributing a compiled firmware
binary, generate a component-level bill of materials/notices from the exact build,
include the applicable licence and attribution texts, and satisfy the Arduino
core's LGPL requirements for prominent notice, licence copy, corresponding
library source and user relinking/modification. Preserve Apache NOTICE material
where present. Those obligations remain independent of the first-party licence.

GitHub Actions uses commit-pinned official `actions/checkout`,
`actions/setup-python` and `arduino/setup-arduino-cli`. They are CI tooling, not
copied into the firmware source.

## Deliberately excluded assets

- Honda name/logo artwork and generated logo bitmaps: excluded; no trademark or
  artwork redistribution rights were assumed.
- Glyph bitmaps generated from a macOS system font: excluded and replaced with
  project-owned procedural abstract symbols.
- Manufacturer CAD, photographs, raw/private captures and generated build output:
  excluded.
- Internal business, price, sourcing and compatibility research: excluded.

## ST7796S panel initialization

The board pin mapping is factual and is documented on LCDWIKI's official ES3C40P
page. LCDWIKI's downloadable initialization text does not state a software
licence, so its register sequence is not included in this repository.

`firmware/ES3C40PLvglGauge/st7796s_init.h` is adapted from Adafruit's
MIT-licensed `Adafruit_ST7796S.cpp` at the exact commit recorded above. Nova's
adaptation keeps Adafruit's controller setup and the inversion and rotation
commands that its driver sends immediately afterwards. The upstream copyright
and MIT terms are preserved in the source and in
`LICENSES/Adafruit-ST7796S-MIT.txt`.

The replacement has host command-contract and firmware compile coverage. It
must still be exercised on the physical ES3C40P before the project claims that
this exact panel is verified with the replacement sequence.

## Authoritative sources checked

- [LCDWIKI ES3C40P product, pin and download page](https://www.lcdwiki.com/4.0inch_ESP32-S3_Display)
- [LCDWIKI official ST7796 initialization text](https://www.lcdwiki.com/res/ES3C40P/ST7796_Init.txt)
- [Adafruit ST7796S source at the pinned commit](https://github.com/adafruit/Adafruit-ST7735-Library/blob/d568339f957380ceb05dda57f6712c2704a6394f/Adafruit_ST7796S.cpp)
- [Arduino ESP32 upstream licence](https://github.com/espressif/arduino-esp32/blob/3.2.0/LICENSE.md)
- [Arduino ESP32 3.2.0 package metadata](https://github.com/espressif/arduino-esp32/blob/3.2.0/package.json)
- [ESP32 Arduino library builder](https://github.com/espressif/esp32-arduino-lib-builder)
- [ESP-IDF copyright and third-party overview](https://github.com/espressif/esp-idf/blob/v5.4/docs/en/COPYRIGHT.rst)
- [LVGL core licence](https://github.com/lvgl/lvgl/blob/v9.6.0/LICENCE.txt)
