# Reproducible setup

## Host-only checks

The host suite uses only the Node.js, Python and C++ standard toolchains. It does
not access Bluetooth, USB serial or a vehicle.

```sh
bash tools/test_host.sh
python3 tools/check_release.py
```

## Firmware compile

Install the official Arduino CLI, then install only these verified dependencies:

```sh
arduino-cli config init
arduino-cli config add board_manager.additional_urls \
  https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32@3.2.0
arduino-cli lib install "lvgl@9.6.0"
bash tools/build_firmware.sh
```

The firmware uses ESP32 core APIs directly for the display and touch ports. It
does not require the older `GFX Library for Arduino` diagnostic dependency.

Compilation only creates local binary files; it does not install anything on a
board. This candidate deliberately includes no upload script. Generated `build/`
output stays local and untracked.

## Local controller

From the repository root, start a local server:

```sh
python3 -m http.server 8080 --bind 127.0.0.1
```

Then open <http://127.0.0.1:8080/laptop-controller/> in a Web Serial-capable
browser. If port 8080 is already in use, stop the existing local server or replace
`8080` with another unused port in both the command and URL. Serial port selection
is only needed for a separately authorized bench device. The controls are
simulation/manual inputs; they are not proof of vehicle telemetry.
