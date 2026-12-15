#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$(pwd -P)"
test "$(gcc -dumpmachine | cut -d- -f1)" = aarch64
mkdir -p "$root/.build/neural/gui-control"
cd "$root/.build/neural/gui-control"
qmake -qt=5 "$root/harbour-current.pro" CONFIG-=current_e5 CONFIG+=release DEFINES+=CURRENT_DEV_CONTROL
make -j2
test -x harbour-current
readelf -d harbour-current | tee dynamic.txt
if grep -Ei 'NEEDED.*(onnxruntime|sentencepiece)' dynamic.txt; then
 echo "FAIL: unexpected neural dependency"; exit 1
fi
cp harbour-current "$root/.build/neural/app-build/harbour-current-control"
echo "PASS: GUI control built without neural linkage"
