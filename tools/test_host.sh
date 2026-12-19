#!/usr/bin/env bash
set -euo pipefail

workspace_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$workspace_dir/build/host"
mkdir -p "$build_dir/pattern-preview"
firmware="$workspace_dir/firmware/ES3C40PLvglGauge"
flags=(-std=c++17 -Wall -Wextra -Werror -fsanitize=address,undefined -I "$firmware")

"${CXX:-c++}" "${flags[@]}" "$workspace_dir/tests/patterns_test.cpp" \
  "$firmware/pattern_raster.cpp" "$firmware/pattern_native.cpp" \
  "$firmware/pattern_main.cpp" "$firmware/pattern_scenes.cpp" \
  -o "$build_dir/pattern-tests"
"$build_dir/pattern-tests" "$build_dir/pattern-preview"
"${CXX:-c++}" "${flags[@]}" "$workspace_dir/tests/rpm_scale_test.cpp" \
  -o "$build_dir/rpm-scale-tests"
"$build_dir/rpm-scale-tests"
"${CXX:-c++}" "${flags[@]}" "$workspace_dir/tests/st7796s_init_test.cpp" \
  -o "$build_dir/st7796s-init-tests"
"$build_dir/st7796s-init-tests"
"${CXX:-c++}" "${flags[@]}" "$workspace_dir/tests/radar_native_test.cpp" \
  "$firmware/radar_native.cpp" -o "$build_dir/radar-native-tests"
"$build_dir/radar-native-tests" "$build_dir/pattern-preview/RADAR-native.ppm"
"${CXX:-c++}" "${flags[@]}" "$workspace_dir/tests/native_patterns_test.cpp" \
  "$firmware/pattern_raster.cpp" "$firmware/pattern_native.cpp" \
  "$firmware/pattern_main.cpp" "$firmware/pattern_scenes.cpp" \
  -o "$build_dir/native-patterns-tests"
"$build_dir/native-patterns-tests" "$build_dir/pattern-preview"
node --check "$workspace_dir/laptop-controller/controller.js"
node --test "$workspace_dir/tests/controller.test.cjs"
python3 -m unittest discover -s "$workspace_dir/tests" -p 'test_*.py' -v
