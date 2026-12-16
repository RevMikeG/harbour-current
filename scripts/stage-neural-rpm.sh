#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
sfdk config target=SailfishOS-5.1.0.11-aarch64
sfdk build-shell bash scripts/build-e5-app.sh
mkdir -p neural-stage/lib neural-stage/licenses
rm -f neural-stage/current-neural-helper
chmod 755 neural-stage neural-stage/lib neural-stage/licenses
install -m644 \
 .build/neural/process-app-build/libcurrent-neural.so \
 neural-stage/lib/libcurrent-neural.so
cp -a .build/neural/stage/onnxruntime/lib/libonnxruntime.so* neural-stage/lib/
cp -a .build/neural/stage/onnxruntime/lib/libonnxruntime_providers_shared.so neural-stage/lib/
install -m644 third_party/onnxruntime/LICENSE neural-stage/licenses/onnxruntime-LICENSE
install -m644 third_party/onnxruntime/ThirdPartyNotices.txt neural-stage/licenses/onnxruntime-ThirdPartyNotices.txt
install -m644 third_party/sentencepiece/LICENSE neural-stage/licenses/sentencepiece-LICENSE
for f in third_party/sentencepiece/NOTICE third_party/sentencepiece/third_party/absl/LICENSE third_party/sentencepiece/third_party/protobuf/LICENSE; do
 if test -f "$f"; then install -m644 "$f" "neural-stage/licenses/$(echo "$f" | tr / _)"; fi
done
rm -f neural-stage/lib/libonnxruntime.so
find neural-stage/lib -type f -exec chmod 644 {} +
find neural-stage/licenses -type f -exec chmod 644 {} +

echo "PASS: private runtime staging (not a complete licence audit)"

# Stage additional dependency licence notices.
test -d docs/licensing/native-dependencies

mkdir -p neural-stage/licenses/native-dependencies

cp -a docs/licensing/native-dependencies/. \
    neural-stage/licenses/native-dependencies/

find neural-stage/licenses -type d -exec chmod 755 {} +
find neural-stage/licenses -type f -exec chmod 644 {} +

echo "PASS: Additional dependency licence notices staged"
