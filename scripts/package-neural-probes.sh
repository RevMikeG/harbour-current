#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$(pwd -P)"
out="$root/.build/neural/device-test"
mkdir -p "$out/lib"
for name in basic sp ort; do
    install -m 755 "$root/.build/neural/probes/isolation/$name" "$out/$name"
done
ort="$root/.build/neural/stage/onnxruntime/lib"
cp -a "$ort"/libonnxruntime.so* "$out/lib/"
cp -a "$ort"/libonnxruntime_providers_shared.so "$out/lib/"
cat > "$out/run-tests.sh" <<'EOF'
#!/usr/bin/env bash
set -u
cd "$(dirname "$0")"
ulimit -c 0
unset LD_PRELOAD
failed=0
for name in basic sp ort; do
    echo "=== DEVICE PROBE: $name ==="
    if (if [ "$name" = ort ]; then export LD_LIBRARY_PATH="$PWD/lib"; fi; "./$name"); then
        echo "PASS: $name"
    else
        rc=$?
        echo "FAIL: $name (exit $rc)"
        failed=1
    fi
done
exit "$failed"
EOF
tar -C "$out" -czf "$root/.build/neural/current-neural-device-test.tar.gz" basic sp ort lib run-tests.sh
sha256sum "$root/.build/neural/current-neural-device-test.tar.gz"
