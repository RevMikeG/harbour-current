# Experimental E5 encoder

Upstream: https://huggingface.co/intfloat/multilingual-e5-small (MIT model card).
Model config specifies 384 dimensions and XLM-R tokenizer. Use the same query prefix for symmetric headline similarity as recommended by E5. Mean pool unpadded tokens and L2 normalize.

The experimental C++ adapter requires ONNX Runtime with the allocated-name C++ API and SentencePiece. It expects a two-input int64 graph exporting float last_hidden_state. Other exports are deliberately rejected. The XLM-R special-token mapping and SentencePiece normalization must be checked against the exact upstream fast tokenizer, including literal special tokens, punctuation and German Unicode. Do not enable in production before reference parity is established.

No weights or runtime binaries are bundled. Select a pinned upstream revision and ARM-compatible graph, record SHA256 for every asset, retain model and dependency licences, and verify the target glibc and exported symbols. Never download executable assets at runtime. Prefer CPU-portable dynamic int8 over x86-specific exports.

Host test (adjust paths for installed audited libraries):
c++ -std=c++11 -O2 -DCURRENT_WITH_E5 -I/path/to/ort/include -I/path/to/sp/include src/e5encoder.cpp tests/e5_smoke.cpp -L/path/to/ort/lib -L/path/to/sp/lib -lonnxruntime -lsentencepiece -o e5-smoke
./e5-smoke /path/to/model.onnx /path/to/sentencepiece.bpe.model

This adapter is synchronous and not wired into NewsEngine. A worker thread, bounded cache, reference parity tests and performance tests are required before integration. The default app build continues to use keyword ranking. The smoke test is not a substitute for tokenizer/embedding parity.
