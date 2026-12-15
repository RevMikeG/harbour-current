#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$(pwd -P)"
out="$root/.build/neural/e5-device-test"
mkdir -p "$out/lib"
install -m 755 .build/neural/probes/e5-native "$out/e5-native"
cp -a .build/neural/stage/onnxruntime/lib/libonnxruntime.so* "$out/lib/"
cp -a .build/neural/stage/onnxruntime/lib/libonnxruntime_providers_shared.so "$out/lib/"
cp .build/neural/model/model.onnx .build/neural/model/sentencepiece.bpe.model "$out/"
(cd "$out"; sha256sum model.onnx sentencepiece.bpe.model > SHA256SUMS)
cat > "$out/run-e5.sh" <<'EOF'
#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
sha256sum -c SHA256SUMS
ulimit -c 0
unset LD_PRELOAD
export LD_LIBRARY_PATH="$PWD/lib"
./e5-native model.onnx sentencepiece.bpe.model
EOF
tar -C "$out" -czf .build/neural/current-e5-device-test.tar.gz e5-native lib model.onnx sentencepiece.bpe.model SHA256SUMS run-e5.sh
sha256sum .build/neural/current-e5-device-test.tar.gz
