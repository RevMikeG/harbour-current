#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$(pwd -P)"
stage="$root/.build/neural/stage"
sp="$stage/sentencepiece"
ort="$stage/onnxruntime"
test "$(gcc -dumpmachine | cut -d- -f1)" = aarch64
test -s "$sp/lib/libsentencepiece.a"
test -s "$sp/include/sentencepiece_processor.h"
test -e "$ort/lib/libonnxruntime.so"
header="$(find "$ort/include" -name onnxruntime_cxx_api.h -print -quit)"
test -n "$header"
bash scripts/audit-neural-inputs.sh "$ort" "$sp"
mkdir -p "$root/.build/neural/probes"
probe="$root/.build/neural/probes/neural-link"
g++ -std=c++17 -O2 -I"$(dirname "$header")" -I"$sp/include" \
 tests/neural_link_probe.cpp "$sp/lib/libsentencepiece.a" \
 -L"$ort/lib" -lonnxruntime -pthread -ldl -o "$probe"
readelf -h "$probe"
readelf -d "$probe"
ulimit -c 0
failed=0
for mode in sp ort all; do
    echo "=== PROBE: $mode ==="
    if LD_LIBRARY_PATH="$ort/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" "$probe" "$mode"; then
        echo "PASS: $mode"
    else
        rc=$?
        echo "FAIL: $mode (exit $rc)"
        failed=1
    fi
done
test "$failed" = 0
echo "Native SDK link and initialization probe passed; model inference not tested."
