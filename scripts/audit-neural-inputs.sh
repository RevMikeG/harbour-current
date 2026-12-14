#!/usr/bin/env bash
# Run inside the target SDK. Read-only inventory; no downloads or installation.
set -euo pipefail
if [ "$#" -lt 2 ]; then
    echo "Usage: bash scripts/audit-neural-inputs.sh ORT_ROOT SENTENCEPIECE_ROOT [MODEL_ROOT]" >&2
    exit 2
fi
for tool in gcc g++ readelf ar sha256sum find; do command -v "$tool" >/dev/null; done
echo "=== SDK ==="
gcc -dumpmachine
g++ --version | head -n 1
getconf GNU_LIBC_VERSION || true
for root in "$@"; do
    test -d "$root"
    echo "=== INPUT: $(basename "$root") ==="
    find "$root" -type f \( -name 'libonnxruntime*.a' -o -name 'libonnxruntime*.so*' -o -name 'libsentencepiece*.a' -o -name 'libsentencepiece*.so*' -o -name 'onnxruntime_cxx_api.h' -o -name 'sentencepiece_processor.h' -o -name '*.onnx' -o -name '*.onnx_data' -o -name '*.model' -o -name 'tokenizer.json' \) -print0 | while IFS= read -r -d '' f; do
        sha256sum "$f"
        case "$f" in
            *.a) ar t "$f" | wc -l; readelf -h "$f" | awk '/Machine:/{print $0}' | sort -u ;;
            *.so|*.so.*) readelf -h "$f" | grep 'Machine:'; readelf -d "$f" | grep NEEDED || true; readelf --version-info "$f" | grep -oE 'GLIBC_[0-9.]+|GLIBCXX_[0-9.]+' | sort -Vu || true ;;
        esac
    done
done
echo "Inventory only: no ABI, link, model or Harbour pass asserted."
