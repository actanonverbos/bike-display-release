# Native Mac simulator

This is an internal development and acceptance tool, not a visitor-facing
product feature or a download promoted by the launch website.

The simulator compiles the same LVGL 9.6.0 UI, layout, pattern, settings and
controller-state modules as the ES3C40P firmware. Only display/input, clock,
preferences and hardware allocation are replaced by desktop adapters. It opens
no serial, Bluetooth or vehicle transport and never flashes hardware.

## Requirements

- macOS with the Apple command-line developer tools (`clang`/`clang++`)
- SDL2. The official LVGL macOS integration documentation specifies
  `brew install sdl2`; this machine already had SDL2 2.32.10 installed.
- The firmware-pinned LVGL 9.6.0 Arduino library. By default the build reads
  `~/Documents/Arduino/libraries/lvgl`; set `LVGL_ROOT` to another verified
  9.6.0 source tree if needed.

## Build and run

```sh
tools/build_simulator.sh
tools/run_simulator.sh --zoom 2
```

The build also creates `build/mac-simulator/Nova Gauge Simulator.app` for
Finder launch and native Mac UI acceptance.

The title and console both identify **SIMULATION**. Mouse input is mapped by
LVGL's official SDL input driver to the same 480 x 320 coordinates and event
callbacks used by touch hardware. The backing framebuffer remains 480 x 320;
`--zoom` only applies an integer presentation scale.

Preferences persist under
`~/Library/Application Support/NovaGaugeSimulator/settings.txt`. Set
`NOVA_SIM_SETTINGS` to isolate a test or discardable fixture.

Deterministic native-resolution capture:

```sh
SDL_VIDEODRIVER=dummy tools/run_simulator.sh \
  --layout 6 --pattern 10 --rpm 7200 --speed 126 \
  --screenshot build/simulator-evidence/example.ppm
```

The PPM contains exactly 480 x 320 RGB pixels. The test suite renders every
catalogue entry and records SHA-256 checksums:

```sh
tools/test_simulator.sh
```

That command also verifies a repeat capture byte-for-byte, drives the real SDL
mouse/LVGL event path through Settings, a pattern picker, RPM scale, Demo, Hold
startup and tap-to-return,
and proves a saved layout/theme/brightness survives a new process. Public-safe
PNG exports are written under `build/simulator-evidence/exports/` for the
dashboard, Display settings and held Nova startup.

For private current-device fidelity work, the same build accepts an original
source root without copying its restricted assets into this repository:

```sh
NOVA_FIRMWARE_DIR="/absolute/path/to/original/ES3C40PLvglGauge" \
  NOVA_SIM_BUILD_DIR="$PWD/build/current-device-simulator" \
  tools/build_simulator.sh
```

Always label captures with the selected source root and revision. The sanitized
candidate uses the Nova wordmark and redistributable glyphs; it is not pixel
identical to the private source installed during the 15 December device audit.

For one controlled private oracle state (Performance, Ice Blue, background off,
4,860 RPM, 42 km/h and 86% throttle), the original-source simulator and recorded
device framebuffer matched all 153,600 pixels after conversion to the same BMP
format. That establishes static renderer parity for that exact state, not every
animation phase or physical panel behaviour.

## Physical differences

The simulator validates software framebuffer composition, navigation callbacks,
catalogue coverage and persistence. It cannot validate panel brightness,
viewing angle, outdoor readability, capacitive-touch behaviour, display-bus
timing, enclosure effects or any vehicle transport. The factory instrument
cluster remains authoritative.
