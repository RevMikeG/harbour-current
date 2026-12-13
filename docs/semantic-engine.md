# Neural recommendation design

Candidate: multilingual-e5-small, subject to model licence, provenance, tokenizer and runtime audit. Do not bundle unverified model files. The intended model input is headline text (and permitted publisher summaries later). Store normalized vectors locally with model revision, dimensions and input hash. Use the same embedding convention for historical articles and candidate articles, verified against reference inference. No network inference.

The dependency-free semantic.h implements cosine similarity and bounded signed exemplar relevance. Multiple distinct examples preserve multiple interests instead of averaging unrelated topics into a single centroid. Apply the existing time decay to event weights before scoring; cap history size and deduplicate article events. The initial 0.45 similarity threshold is provisional and must be calibrated against English/German fixtures. These functions are not yet called by the application; no neural inference is implemented in this increment.

Next: audit an exact multilingual model revision and ONNX export, native tokenizer parity, model and runtime packaging, asynchronous inference with cancellation, vector cache migration, local event history and integration into For you only. Keep keyword fallback if inference is unavailable. Do not change independent Headlines ranking. Benchmark memory, latency and battery on Jolla; validate Harbour and reproducible builds. Never send learned examples or embeddings off device.

Test: c++ -std=c++11 -Wall -Wextra tests/semantic_test.cpp -o /tmp/current-semantic-test && /tmp/current-semantic-test
