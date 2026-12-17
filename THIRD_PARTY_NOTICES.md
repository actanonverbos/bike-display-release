# Third-party dependency and asset notices

This repository does not vendor dependency source. Its firmware build downloads:

| Dependency | Pinned version | Upstream licence | Use |
|---|---:|---|---|
| Arduino core for ESP32 | 3.2.0 | LGPL-2.1-or-later | Board core and ESP32 APIs |
| LVGL | 9.6.0 | MIT (LVGL core) | Embedded UI library and bundled Montserrat fonts |
| SDL2 | 2.x (2.32.10 locally verified) | zlib | Native Mac simulator display and pointer input |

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

The Mac simulator links a system-installed SDL2 rather than vendoring it. A
source-only checkout therefore contains no SDL code. Preserve SDL's zlib notice
with any redistributed simulator binary; the local evidence build used 2.32.10,
while hosted CI records the exact Homebrew-resolved 2.x version in its log.

## Deliberately excluded assets

- Honda name/logo artwork and generated logo bitmaps: excluded; no trademark or
  artwork redistribution rights were assumed.
- Glyph bitmaps generated from a macOS system font: excluded and replaced with
  project-owned procedural abstract symbols.
- Manufacturer CAD, photographs, raw/private captures and generated build output:
  excluded.
- Internal business, price, sourcing and compatibility research: excluded.

## Isolated LCDWIKI provenance gate

The board pin mapping is factual and is documented on LCDWIKI's official ES3C40P
page. The panel register sequence in
`firmware/ES3C40PLvglGauge/lcdwiki_st7796_init.h` matches LCDWIKI's official
`ST7796_Init.txt`, retrieved on 17 December 2026. The official text file and
product page contain no explicit software licence grant. LCDWIKI describes its
site as open source, but that statement is not a licence.

The affected sequence is isolated in that one file and explicitly excluded from
any proposed first-party licence. Public release of that file requires written
permission/licence from LCDWIKI or replacement by a separately licensed,
panel-verified implementation. The remainder of the direct SPI/DMA transport is
separate in `st7796_panel.cpp`. Do not represent the isolated sequence as
first-party code.

## Authoritative sources checked

- [LCDWIKI ES3C40P product, pin and download page](https://www.lcdwiki.com/4.0inch_ESP32-S3_Display)
- [LCDWIKI official ST7796 initialization text](https://www.lcdwiki.com/res/ES3C40P/ST7796_Init.txt)
- [Arduino ESP32 upstream licence](https://github.com/espressif/arduino-esp32/blob/3.2.0/LICENSE.md)
- [Arduino ESP32 3.2.0 package metadata](https://github.com/espressif/arduino-esp32/blob/3.2.0/package.json)
- [ESP32 Arduino library builder](https://github.com/espressif/esp32-arduino-lib-builder)
- [ESP-IDF copyright and third-party overview](https://github.com/espressif/esp-idf/blob/v5.4/docs/en/COPYRIGHT.rst)
- [LVGL core licence](https://github.com/lvgl/lvgl/blob/v9.6.0/LICENCE.txt)
- [SDL licence](https://github.com/libsdl-org/SDL/blob/release-2.32.10/LICENSE.txt)
