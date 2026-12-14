#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$(pwd -P)"
src="$root/third_party/sentencepiece"
build="$root/.build/neural/sentencepiece"
prefix="$root/.build/neural/stage/sentencepiece"
test "$(gcc -dumpmachine | cut -d- -f1)" = aarch64 || { echo "Run inside AArch64 Sailfish SDK" >&2; exit 1; }
# The SDK does not necessarily contain Git; the host wrapper checks the source.
if command -v git >/dev/null 2>&1; then
    test "$(git -C "$src" rev-parse HEAD)" = 17d7580d6407802f85855d2cc9190634e2c95624
    test -z "$(git -C "$src" status --porcelain --untracked-files=normal)"
else
    test "${CURRENT_VERIFIED_REVISION:-}" = 17d7580d6407802f85855d2cc9190634e2c95624 || { echo "Run bash scripts/build-neural-host.sh sentencepiece on the host first" >&2; exit 1; }
fi
test -f "$src/CMakeLists.txt"
cmake -S "$src" -B "$build" -G Ninja \
 -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$prefix" \
 -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
 -DSPM_ENABLE_SHARED=OFF -DSPM_ENABLE_TCMALLOC=OFF -DSPM_ENABLE_NFKC_COMPILE=OFF \
 -DSPM_BUILD_TEST=OFF
cmake --build "$build" --parallel "${CURRENT_BUILD_JOBS:-2}"
cmake --install "$build"
test -s "$prefix/lib/libsentencepiece.a"
test -s "$prefix/include/sentencepiece_processor.h"
sha256sum "$prefix/lib/libsentencepiece.a"
echo "SentencePiece staged; native link check is a separate step."
