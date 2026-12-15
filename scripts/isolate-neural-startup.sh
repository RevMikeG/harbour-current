#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$(pwd -P)"
stage="$root/.build/neural/stage"
sp="$stage/sentencepiece"
ort="$stage/onnxruntime"
out="$root/.build/neural/probes/isolation"
test "$(gcc -dumpmachine | cut -d- -f1)" = aarch64
mkdir -p "$out"
cd "$out"
ulimit -c 0
header="$(find "$ort/include" -name onnxruntime_cxx_api.h -print -quit)"
test -n "$header"
cat > basic.cpp <<'EOF'
#include <cstdio>
int main(){ std::fprintf(stderr,"PASS: basic C++ main\n"); }
EOF
cat > sp.cpp <<'EOF'
#include <sentencepiece_processor.h>
#include <cstdio>
int main(){
 std::fprintf(stderr,"ENTER SentencePiece main\n");
 sentencepiece::SentencePieceProcessor tokenizer;
 std::fprintf(stderr,"PASS: SentencePiece constructed\n");
}
EOF
cat > ort.cpp <<'EOF'
#include <cstdio>
#include <onnxruntime_c_api.h>
int main(){
 std::fprintf(stderr,"ENTER ONNX Runtime main\n");
 const OrtApiBase *base=OrtGetApiBase();
 std::fprintf(stderr,"ONNX Runtime: %s\n",base->GetVersionString());
 const OrtApi *api=base->GetApi(ORT_API_VERSION);
 if(!api){std::fprintf(stderr,"FAIL: API unavailable\n");return 1;}
 OrtEnv *env=nullptr;
 OrtStatus *status=api->CreateEnv(ORT_LOGGING_LEVEL_WARNING,"current-isolation",&env);
 if(status){std::fprintf(stderr,"%s\n",api->GetErrorMessage(status));api->ReleaseStatus(status);return 1;}
 api->ReleaseEnv(env);
 std::fprintf(stderr,"PASS: ONNX Runtime initialized\n");
}
EOF
g++ -std=c++17 basic.cpp -o basic
g++ -std=c++17 -I"$sp/include" sp.cpp "$sp/lib/libsentencepiece.a" -pthread -o sp
g++ -std=c++17 -I"$(dirname "$header")" ort.cpp -L"$ort/lib" -lonnxruntime -pthread -ldl -o ort
failed=0
for name in basic sp ort; do
 echo "=== ISOLATED PROBE: $name ==="
 readelf -d "$name" | grep NEEDED
 if (unset LD_PRELOAD; if [ "$name" = ort ]; then export LD_LIBRARY_PATH="$ort/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"; fi; "./$name"); then
   echo "PASS: $name"
 else
   rc=$?
   echo "FAIL: $name (exit $rc)"
   failed=1
 fi
done
echo "=== ISOLATION COMPLETE ==="
exit "$failed"
