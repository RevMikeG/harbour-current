#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$(pwd -P)"
out="$root/.build/neural/process-e5-app"
mkdir -p "$out/lib" "$out/translations"
install -m755 .build/neural/process-app-build/harbour-current "$out/harbour-current"
install -m755 .build/neural/process-app-build/current-neural-helper "$out/current-neural-helper"
cp -a .build/neural/stage/onnxruntime/lib/libonnxruntime.so* "$out/lib/"
cp -a .build/neural/stage/onnxruntime/lib/libonnxruntime_providers_shared.so "$out/lib/"
cp -a qml "$out/"
for lang in en de; do
 lrelease -idbased "translations/harbour-current-$lang.ts" -qm "$out/translations/harbour-current-$lang.qm"
done
cat > "$out/run-current.sh" <<'EOF'
#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export CURRENT_DEV_ROOT="$PWD"
export XDG_DATA_HOME="$PWD/profile/data"
export XDG_CONFIG_HOME="$PWD/profile/config"
export XDG_CACHE_HOME="$PWD/profile/cache"
mkdir -p "$XDG_DATA_HOME" "$XDG_CONFIG_HOME" "$XDG_CACHE_HOME"
# Only the child receives the private library path.
export QT_LOGGING_TO_CONSOLE=1
export CURRENT_EXPERIMENTAL_E5=1
export CURRENT_E5_MODEL="$HOME/current-e5-test/model.onnx"
export CURRENT_E5_TOKENIZER="$HOME/current-e5-test/sentencepiece.bpe.model"
export CURRENT_E5_REVISION="761b726dd34fb83930e26aab4e9ac3899aa1fa78"
case "${1:-neural}" in
 neural) ;;
 keyword) export CURRENT_EXPERIMENTAL_E5=0 ;;
 missing-model) export CURRENT_E5_MODEL="$PWD/nonexistent-model.onnx" ;;
 *) echo "Usage: bash run-current.sh [neural|keyword|missing-model]"; exit 2 ;;
esac
ulimit -c 0
exec ./harbour-current
EOF
tar -C "$out" -czf .build/neural/current-e5-process-app.tar.gz harbour-current current-neural-helper lib qml translations run-current.sh
tar -tzf .build/neural/current-e5-process-app.tar.gz | grep -x current-neural-helper
sha256sum .build/neural/current-e5-process-app.tar.gz
