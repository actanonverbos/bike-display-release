# Getting started

This guide starts with the paths that do not need a motorcycle or physical
display. Every example is synthetic and stays on the local computer.

## Requirements

- Git
- Python 3.10 or newer
- Node.js 20 or newer for the controller tests
- A C++17 compiler for the native catalogue tests
- A modern browser

Arduino CLI is only required for the optional firmware compile.

## 1. Clone and inspect

```sh
git clone https://github.com/actanonverbos/bike-display-release.git
cd bike-display-release
```

Check the project status before doing anything with hardware:

```sh
python3 tools/check_release.py
bash tools/test_host.sh
```

These commands do not open Bluetooth, serial or a vehicle connection.

## 2. Run the manual controller

```sh
python3 -m http.server 8080 --bind 127.0.0.1
```

Open <http://127.0.0.1:8080/laptop-controller/>. The browser page exposes manual
synthetic RPM and speed controls. It may offer a serial selector for an
authorized bench display, but selecting a port is unnecessary for the demo.

## 3. Run offline replay

The repository contains small synthetic fixtures for testing normalization and
unavailable states:

```sh
python3 -m tools.safe_replay replay tools/safe_replay/fixtures/synthetic-notifications.jsonl
python3 -m tools.safe_replay bridge-preview tools/safe_replay/fixtures/synthetic-normalized.json
```

Offline replay never decodes these fixtures as real vehicle captures.

## 4. Compile the firmware

Install the official Arduino CLI, then the pinned dependencies:

```sh
arduino-cli config init
arduino-cli config add board_manager.additional_urls \
  https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32@3.2.0
arduino-cli lib install "lvgl@9.6.0"
bash tools/build_firmware.sh
```

Compilation writes ignored local build output. It does not flash a board. This
repository intentionally provides no upload script.

## What this does not do

- It does not connect Nova to a motorcycle.
- It does not discover or map OBD-style, K-line or CAN signals.
- It does not establish compatibility with any model or year.
- It does not make the current enclosure or electronics road-ready.

The first live-data milestone is a separately authorized, read-only laptop
capture with an exact bike and independent reference. See
[the roadmap](ROADMAP.md).
