#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$(pwd -P)"
stage="$root/.build/neural/stage"
ort="$stage/onnxruntime"
sp="$stage/sentencepiece"
test "$(gcc -dumpmachine | cut -d- -f1)" = aarch64
header="$(find "$ort/include" -name onnxruntime_cxx_api.h -print -quit)"
test -n "$header"
mkdir -p .build/neural/probes
g++ -std=c++17 -O2 -DCURRENT_WITH_E5 -I"$(dirname "$header")" -I"$sp/include" \
 tests/e5_native_probe.cpp src/e5encoder.cpp "$sp/lib/libsentencepiece.a" \
 -L"$ort/lib" -lonnxruntime -pthread -ldl -o .build/neural/probes/e5-native
readelf -h .build/neural/probes/e5-native
readelf -d .build/neural/probes/e5-native
echo "Built only; run on physical Jolla, not SDK QEMU."
