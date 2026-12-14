# Native E5 audit — 0.2.0-1

Baseline: a2681199803e336dad167d7acd1d08031d44412e (0.1.7-4, maintainer-reported device regression passed).

## Existing implementation
- src/e5encoder.cpp: native ORT CPU session, SentencePiece XLM-R mapping, query prefix, mean pooling and L2 normalisation, 384 floats. Assumes two int64 graph inputs and last_hidden_state; model contract and tokenizer parity require fixture tests against the exact pinned model.
- src/embeddingworker.cpp: background QThread, max 32 outstanding requests, cancellation flag; stop waits for running inference. Measure shutdown and memory, verify Ort::Env construction/destruction and thread ownership.
- src/embeddingcache.cpp: separate SQLite connection, revision and SHA256 headline key, 384-float vectors. Cache revision must include model/tokenizer/algorithm identity, not merely user-entered revision; validate corruption, pruning and reset semantics.
- src/semantic.h: bounded positive/negative similarity weighting. Similarity threshold and cross-language behavior require calibration; no claim of semantic quality yet.
- harbour-current.pro: experimental CONFIG+=current_e5 uses external include/library paths; normal RPM has no neural dependencies. Experimental path not device validated. Existing qmake link flags assume shared or self-contained libraries; static archive transitive dependencies need a real link test.
- User activation presently via environment variables. Do not enable in ordinary RPM until separately tested.

## Across reuse
Across feature/beta2-ui README and docs/provenance/onnxruntime-1.28.2.md document ONNX Runtime v1.28.2, source revision 33ca9628233dc8f002435e868d4c2e9f82766ca1, distributor archive onnxruntime-linux-aarch64-static_lib-1.28.2-glibc2_17.zip (SHA256 fba13fa68dbc9305512869bfa74f53a15e7af983c44ba8a9cbecbce5c21b33b3), static library SHA256 40914bc5681b206fb7a126e98a2569660c2274e4688d6edd42c6cfd243de311f. Original distributor build revision 6314c7b252578dc0b8ddd3919b593c4359812818. Across uses SentencePiece 0.2.0. These are candidate inputs, not Current-verified binaries. Across itself documents incomplete clean-room reconstruction. Do not reuse the speech adapter as a generic runtime or assume the archive links without dependent libraries. Obtain matching headers and complete source/licence/notice evidence. Verify target ABI, symbol versions, linkage and packaging separately.

## Gates
1. Run dependency inventory in target SDK; hash candidate archives/libraries, check ELF machine and required GLIBC/GLIBCXX versions; record source revisions.
2. Pin exact multilingual-e5-small model artifact, tokenizer and checksums. Validate graph shape, output and token IDs against trusted reference. No floating download revisions.
3. Build standalone native probe before app integration. Test English/German/Finnish related/unrelated fixtures, finite 384-vector, repeatability, time/RSS. Verify offline inference.
4. Test cache identity, size limits, corruption recovery, worker shutdown, ranking fallback and privacy/reset behavior.
5. Only then integrate opt-in runtime settings, private packaging, notices, Harbour checks and full device regression.

0.2.0-1 is audit and preparation only; ordinary keyword RPM unchanged apart from version. No model or native library distribution authorized.

## Pinned source checkout

Commit 52b2e29a44bf865fc29b3410054f33d6c7f07188 adds .gitmodules and two mode-160000 gitlinks:

- third_party/onnxruntime: https://github.com/microsoft/onnxruntime.git at 33ca9628233dc8f002435e868d4c2e9f82766ca1 (v1.28.2)
- third_party/sentencepiece: https://github.com/google/sentencepiece.git at 17d7580d6407802f85855d2cc9190634e2c95624 (v0.2.0; upstream release https://github.com/google/sentencepiece/releases/tag/v0.2.0)

Run git submodule update --init --recursive from the parent checkout. Do not advance dependencies with --remote. Build scripts should consume checked-out source and not independently clone these repositories. Recursive checkout and target compilation still require verification. These pins are development candidates, not security or distribution approval; review upstream fixes before release. ORT may fetch additional non-submodule CMake dependencies; those need independent provenance and checksum verification. The exact model artifact and tokenizer manifest are still pending.
