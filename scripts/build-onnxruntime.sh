#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$(pwd -P)"
src="$root/third_party/onnxruntime"
build="$root/.build/neural/onnxruntime"
prefix="$root/.build/neural/stage/onnxruntime"
test "$(gcc -dumpmachine | cut -d- -f1)" = aarch64 || { echo "Run inside AArch64 Sailfish SDK" >&2; exit 1; }
test "$(git -C "$src" rev-parse HEAD)" = 33ca9628233dc8f002435e868d4c2e9f82766ca1
test -z "$(git -C "$src" status --porcelain --untracked-files=normal)"
# Direct CMake build avoids build.sh's implicit submodule updates.
# Upstream FetchContent may download additional dependencies using its manifest.
cmake -S "$src/cmake" -B "$build" -G Ninja \
 -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$prefix" \
 -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
 -Donnxruntime_BUILD_SHARED_LIB=ON -Donnxruntime_BUILD_UNIT_TESTS=OFF \
 -Donnxruntime_ENABLE_PYTHON=OFF -Donnxruntime_USE_CUDA=OFF \
 -Donnxruntime_USE_TENSORRT=OFF -Donnxruntime_USE_XNNPACK=OFF \
 -Donnxruntime_USE_DNNL=OFF -Donnxruntime_USE_ACL=OFF
cmake --build "$build" --parallel "${CURRENT_BUILD_JOBS:-2}"
cmake --install "$build"
test -e "$prefix/lib/libonnxruntime.so"
readelf -h "$prefix/lib/libonnxruntime.so"
sha256sum "$prefix/lib/libonnxruntime.so"
echo "ONNX Runtime staged; native link check is a separate step."
