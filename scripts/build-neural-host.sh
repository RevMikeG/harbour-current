#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
case "${1:-}" in
 sentencepiece) revision=17d7580d6407802f85855d2cc9190634e2c95624 ;;
 onnxruntime) revision=33ca9628233dc8f002435e868d4c2e9f82766ca1 ;;
 *) echo "Usage: bash scripts/build-neural-host.sh sentencepiece|onnxruntime" >&2; exit 2 ;;
esac
dependency="$1"
src="third_party/$dependency"
test "$(git -C "$src" rev-parse HEAD)" = "$revision"
test "$(git -C "$src" status --porcelain --untracked-files=normal)" = ""
test "$(git ls-tree HEAD "$src" | awk '{print $3}')" = "$revision"
echo "Verified clean $dependency source at $revision"
sfdk config target=SailfishOS-5.1.0.11-aarch64
sfdk build-shell env CURRENT_VERIFIED_REVISION="$revision" CURRENT_BUILD_JOBS="${CURRENT_BUILD_JOBS:-2}" bash "scripts/build-$dependency.sh"
