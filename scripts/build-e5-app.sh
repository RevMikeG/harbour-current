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
build="$root/.build/neural/process-app-build"
mkdir -p "$build"
cd "$build"
qmake -qt=5 "$root/harbour-current.pro" CONFIG+=current_e5 CONFIG+=release
make -j2
test -x harbour-current
readelf -d harbour-current > gui-dynamic.txt
if grep -Ei 'NEEDED.*(onnxruntime|sentencepiece)' gui-dynamic.txt; then
 echo "FAIL: unexpected neural GUI dependency";exit 1
fi
g++ -std=c++17 -O2 -fPIC -DCURRENT_WITH_E5 -I"$(dirname "$header")" -I"$sp/include" \
 "$root/src/neuralhelper.cpp" "$root/src/e5encoder.cpp" "$root/src/embeddingcache.cpp" \
 "$sp/lib/libsentencepiece.a" -L"$ort/lib" -lonnxruntime -pthread -ldl \
 $(pkg-config --cflags --libs Qt5Core Qt5Sql) -o current-neural-helper
readelf -d current-neural-helper > helper-dynamic.txt
grep 'NEEDED.*libonnxruntime.so.1' helper-dynamic.txt
g++ -std=c++17 -O2 -fPIC -shared \
 -DCURRENT_WITH_E5 -DCURRENT_NEURAL_LIBRARY \
 -I"$(dirname "$header")" -I"$sp/include" \
 "$root/src/neuralhelper.cpp" \
 "$root/src/e5encoder.cpp" \
 "$root/src/embeddingcache.cpp" \
 "$sp/lib/libsentencepiece.a" \
 -L"$ort/lib" -lonnxruntime -pthread -ldl \
 $(pkg-config --cflags --libs Qt5Core Qt5Sql) \
 -Wl,-rpath,'$ORIGIN' \
 -Wl,-soname,libcurrent-neural.so -Wl,-z,defs \
 -o libcurrent-neural.so

readelf -d libcurrent-neural.so > worker-dynamic.txt
grep 'NEEDED.*libonnxruntime.so.1' worker-dynamic.txt
nm -D libcurrent-neural.so | grep ' current_neural_main$'

echo "PASS: GUI independent of ONNX Runtime; private worker library linked"
