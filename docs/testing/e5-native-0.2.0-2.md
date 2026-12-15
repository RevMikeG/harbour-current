# Current 0.2.0-2 — first successful native multilingual inference

2026-12-15 07:25:58, maintainer device screenshot. Encoder revision 59b82af5327adca3d8dbb4b3c000af46233b8dc9.

- Model and tokenizer SHA256 checks: PASS.
- Physical Jolla ONNX Runtime 1.28.2 initialization: PASS, GPU discovery warning non-blocking.
- Graph inputs: input_ids, attention_mask, token_type_ids, all type 7 (INT64), shape [-1,-1].
- Model load: 1028 ms.
- Five finite normalized 384-dimensional vectors: PASS.
- English bishop headline: 13 ms; German equivalent: 9 ms; Finnish equivalent: 7 ms; unrelated electric vehicle headline: 7 ms; repeat English: 9 ms.
- Mean 9 ms across these five short headlines, not a production benchmark.
- Cosine English/German 0.914718; English/Finnish 0.813344; English/unrelated 0.762809; repeat 1.000000 (reported precision).
- Peak RSS 279080 KiB (~272.5 MiB).
- PASS: native multilingual inference smoke test.

Previous input-count failure resolved by accepting token_type_ids. Previous unexpected-input-type failure likely due to borrowed metadata lifetime; actual graph uses INT64 throughout. INT32 compatibility added but not exercised. Screenshot does not independently establish flight mode, tokenizer reference parity, exact vector equality, broad semantic quality, battery performance or whole-app memory. Unrelated similarity is relatively high: calibrate thresholds using a larger corpus rather than adopting the existing 0.45 threshold unchanged. Keep optional inference, keyword fallback, bounded cache and background worker. Next: reference tokenizer/embedding parity and cache identity/lifecycle tests, then app integration. Ordinary RPM remains 0.1.7-4. No public release authorized.
