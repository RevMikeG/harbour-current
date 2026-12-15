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
build="$root/.build/neural/app-build"
mkdir -p "$build"
cd "$build"
qmake -qt=5 "$root/harbour-current.pro" CONFIG+=current_e5 CONFIG+=release \
 "CURRENT_ORT_INCLUDE=$(dirname "$header")" "CURRENT_SP_INCLUDE=$sp/include" \
 "CURRENT_ORT_LIB=$ort/lib" "CURRENT_SP_LIB=$sp/lib"
make -j2
test -x harbour-current
readelf -d harbour-current
echo "PASS: experimental executable compiled; not executed in SDK"
