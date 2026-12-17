# Nova bike display software release candidate

This private staging repository contains a sanitized software candidate for the
LCDWIKI ES3C40P N16R8 ESP32-S3 prototype: current display firmware, a local USB
controller, and offline-only replay fixtures. It has fresh history and does not
contain internal commercial planning, raw vehicle captures or third-party brand
artwork.

This is development software, not a saleable or vehicle-qualified product. The
factory instrument cluster remains authoritative. Exact-bike data access,
compatibility, protected vehicle power, enclosure sealing, sunlight readability,
thermal/vibration behaviour and road use are unverified.

## Simulation and unavailable data

The firmware starts with an obvious synthetic demo loop. The browser controller
labels its RPM and speed inputs as synthetic/manual test values. The offline
replay tool never opens Bluetooth or serial and never presents captured bytes as
decoded vehicle signals. Its offline normalization path can mark omitted, stale
or unavailable fields, but the current firmware's manual numeric state has no
expiry model: a bench value may remain displayed until another value replaces
it. A future live-telemetry integration must add freshness/unavailable handling
before it can safely drive the display.

There is no live ECU transport or model-specific decoder in this repository.
Do not connect it to a vehicle or infer compatibility from the UI.

## Supported development target

- Board: LCDWIKI ES3C40P N16R8 / ESP32-S3
- Display: 480 x 320 landscape UI on the board's ST7796S panel
- Touch: FT6336U
- Arduino ESP32 core: `3.2.0`
- LVGL: `9.6.0`
- Arduino CLI: CI pins `1.6.0`

The current source tree was locally verified against that pinned toolchain.
Hardware flashing and vehicle connection are outside this release candidate.

## Local checks

With Node.js, Python 3.10+ and a C++17 compiler available:

```sh
bash tools/test_host.sh
python3 tools/check_release.py
```

For the firmware build, install Arduino CLI and the pinned ESP32/LVGL versions
listed in [setup](docs/SETUP.md), then run:

```sh
bash tools/build_firmware.sh
```

The native Mac simulator compiles the same LVGL UI modules without opening any
transport. See [Mac simulator setup](docs/MAC-SIMULATOR.md), then run:

```sh
bash tools/build_simulator.sh
bash tools/test_simulator.sh
```

Run the offline examples without installing Python packages:

```sh
python3 -m tools.safe_replay replay tools/safe_replay/fixtures/synthetic-notifications.jsonl
python3 -m tools.safe_replay bridge-preview tools/safe_replay/fixtures/synthetic-normalized.json
```

## Licence and contributions

No first-party software licence has been granted yet. See
[licence decision](LICENSE-DECISION.md) and [third-party notices](THIRD_PARTY_NOTICES.md).
The repository is closed to unsolicited contributions while provenance and the
public-release boundary are being finalized; see [CONTRIBUTING.md](CONTRIBUTING.md).
