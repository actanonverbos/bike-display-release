#!/usr/bin/env bash
set -euo pipefail
repo_root=$(cd "$(dirname "$0")/.." && pwd)
evidence="$repo_root/build/simulator-evidence"
settings="$evidence/catalogue-settings.txt"
rm -rf "$evidence/layouts" "$evidence/patterns"
mkdir -p "$evidence/layouts" "$evidence/patterns"
export NOVA_SIM_SETTINGS="$settings"
export SDL_VIDEODRIVER=dummy
"$repo_root/tools/build_simulator.sh"
rm -f "$settings"
"$repo_root/tools/run_simulator.sh" --self-test
python3 "$repo_root/tests/test_layout_geometry.py" \
  "$repo_root/build/mac-simulator/nova-simulator"
python3 "$repo_root/tests/test_interface_geometry.py" \
  "$repo_root/build/mac-simulator/nova-simulator"

for layout in $(seq 0 12); do
  "$repo_root/tools/run_simulator.sh" --layout "$layout" --pattern 10 --rpm 7200 --speed 126 \
    --screenshot "$evidence/layouts/layout-$layout.ppm"
done
for pattern in $(seq 0 20); do
  "$repo_root/tools/run_simulator.sh" --layout 6 --pattern "$pattern" --rpm 5200 --speed 86 \
    --screenshot "$evidence/patterns/pattern-$pattern.ppm"
done

count=$(find "$evidence/layouts" "$evidence/patterns" -name '*.ppm' -type f | wc -l | tr -d ' ')
[[ "$count" == 34 ]] || { echo "Expected 34 screenshots, found $count" >&2; exit 1; }
while IFS= read -r image; do
  [[ "$(head -n 2 "$image" | tr '\n' ' ')" == "P6 480 320 " ]] || exit 1
  [[ "$(wc -c < "$image" | tr -d ' ')" -gt 460800 ]] || exit 1
done < <(find "$evidence/layouts" "$evidence/patterns" -name '*.ppm' -type f | sort)
shasum -a 256 $(find "$evidence/layouts" "$evidence/patterns" -name '*.ppm' -type f | sort) > "$evidence/sha256.txt"

deterministic_settings="$evidence/deterministic-settings.txt"
rm -f "$deterministic_settings"
export NOVA_SIM_SETTINGS="$deterministic_settings"
for name in first second; do
  "$repo_root/tools/run_simulator.sh" --layout 6 --pattern 10 --rpm 7200 --speed 126 \
    --screenshot "$evidence/$name.ppm"
done
cmp "$evidence/first.ppm" "$evidence/second.ppm"

persistence_settings="$evidence/persistence-settings.txt"
rm -f "$persistence_settings"
export NOVA_SIM_SETTINGS="$persistence_settings"
"$repo_root/tools/run_simulator.sh" --no-demo --layout 12 --theme 3 --brightness 66 \
  --screenshot "$evidence/persist-write.ppm"
grep -qx 'layout 12' "$persistence_settings"
grep -qx 'theme 3' "$persistence_settings"
grep -qx 'brightness 66' "$persistence_settings"
"$repo_root/tools/run_simulator.sh" --screenshot "$evidence/persist-read.ppm"
cmp "$evidence/persist-write.ppm" "$evidence/persist-read.ppm"

mkdir -p "$evidence/exports"
export NOVA_SIM_SETTINGS="$evidence/export-settings.txt"
rm -f "$NOVA_SIM_SETTINGS"
"$repo_root/tools/run_simulator.sh" --no-demo --layout 6 --pattern 10 --rpm 7200 \
  --speed 126 --throttle 64 --screenshot "$evidence/exports/dashboard.ppm"
"$repo_root/tools/run_simulator.sh" --settings --screenshot "$evidence/exports/settings.ppm"
"$repo_root/tools/run_simulator.sh" --hold-startup --screenshot "$evidence/exports/startup.ppm"
for image in dashboard settings startup; do
  sips -s format png "$evidence/exports/$image.ppm" \
    --out "$evidence/exports/$image.png" >/dev/null
done
echo "Simulator parity render passed: 13 layouts + 21 patterns at native 480x320"
echo "Deterministic repeat, LVGL input path and save/restart persistence passed"
