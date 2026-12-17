#!/usr/bin/env bash
set -euo pipefail

repo_root=$(cd "$(dirname "$0")/.." && pwd)
firmware_dir=${NOVA_FIRMWARE_DIR:-"$repo_root/firmware/ES3C40PLvglGauge"}
lvgl_root=${LVGL_ROOT:-"$HOME/Documents/Arduino/libraries/lvgl"}
build_dir=${NOVA_SIM_BUILD_DIR:-"$repo_root/build/mac-simulator"}

[[ -f "$lvgl_root/library.properties" ]] || { echo "LVGL 9.6.0 not found at $lvgl_root" >&2; exit 1; }
grep -q '^version=9\.6\.0$' "$lvgl_root/library.properties" || {
  echo "Simulator requires the firmware-pinned LVGL 9.6.0" >&2; exit 1;
}
pkg-config --exists sdl2 || { echo "SDL2 development files are required (official package: brew install sdl2)" >&2; exit 1; }

rm -rf "$build_dir/obj"
mkdir -p "$build_dir/obj"
common=(-I"$repo_root/simulator/hal" -I"$firmware_dir" -I"$repo_root" -I"$lvgl_root"
  -DLV_CONF_PATH='"simulator/lv_conf.h"' -Wall -Wextra -Werror -Wno-unused-function
  -Wno-non-literal-null-conversion -O2)
if [[ "$firmware_dir" != "$repo_root/firmware/ES3C40PLvglGauge" ]]; then
  common+=(-Wno-deprecated-declarations)
fi
read -r -a sdl_cflags <<<"$(pkg-config --cflags sdl2)"
read -r -a sdl_libs <<<"$(pkg-config --libs sdl2)"

objects=()
index=0
compile_c() {
  local source=$1 object="$build_dir/obj/$index.o"; index=$((index + 1))
  clang -std=c11 "${common[@]}" "${sdl_cflags[@]}" -c "$source" -o "$object"
  objects+=("$object")
}
compile_cpp() {
  local source=$1 object="$build_dir/obj/$index.o"; index=$((index + 1))
  clang++ -std=c++17 "${common[@]}" "${sdl_cflags[@]}" -c "$source" -o "$object"
  objects+=("$object")
}

while IFS= read -r source; do compile_c "$source"; done < <(find "$lvgl_root/src" -name '*.c' -type f | sort)
for source in "$firmware_dir"/design_digits_*.c; do compile_c "$source"; done
shared=(dashboard_layouts.cpp dashboard_view.cpp dashboard_widgets.cpp gauge_preferences.cpp
  gauge_ui.cpp matrix_field.cpp nova_mark.cpp pattern_main.cpp pattern_native.cpp pattern_raster.cpp
  pattern_scenes.cpp radar_native.cpp settings_controls.cpp settings_ui.cpp startup_ui.cpp)
for source in "${shared[@]}"; do compile_cpp "$firmware_dir/$source"; done
for source in "$repo_root"/simulator/*.cpp; do compile_cpp "$source"; done

clang++ "${objects[@]}" "${sdl_libs[@]}" -o "$build_dir/nova-simulator"
app="$build_dir/Nova Gauge Simulator.app"
mkdir -p "$app/Contents/MacOS"
cp "$repo_root/simulator/Info.plist" "$app/Contents/Info.plist"
cp "$build_dir/nova-simulator" "$app/Contents/MacOS/nova-simulator"
echo "Built $build_dir/nova-simulator"
echo "App bundle: $app"
echo "Firmware source: $firmware_dir"
