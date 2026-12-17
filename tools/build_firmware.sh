#!/usr/bin/env bash
set -euo pipefail

workspace_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
fqbn="esp32:esp32:esp32s3:UploadSpeed=460800,USBMode=hwcdc,CDCOnBoot=cdc,CPUFreq=240,FlashMode=qio,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,PSRAM=opi"

arduino-cli compile \
  --fqbn "$fqbn" \
  --warnings all \
  --build-property "compiler.c.extra_flags=-DLV_CONF_INCLUDE_SIMPLE" \
  --build-property "compiler.cpp.extra_flags=-DLV_CONF_INCLUDE_SIMPLE" \
  --build-path "$workspace_dir/build/firmware" \
  "$workspace_dir/firmware/ES3C40PLvglGauge"
