#!/usr/bin/env bash
set -euo pipefail
repo_root=$(cd "$(dirname "$0")/.." && pwd)
binary="$repo_root/build/mac-simulator/nova-simulator"
[[ -x "$binary" ]] || "$repo_root/tools/build_simulator.sh"
exec "$binary" "$@"
