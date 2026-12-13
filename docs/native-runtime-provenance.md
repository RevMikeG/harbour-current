# Candidate native runtime

Across records ONNX Runtime v1.28.2, Microsoft revision 33ca9628233dc8f002435e868d4c2e9f82766ca1, and distributor csukuangfj/onnxruntime-libs archive onnxruntime-linux-aarch64-static_lib-1.28.2-glibc2_17.zip. Archive SHA256 fba13fa68dbc9305512869bfa74f53a15e7af983c44ba8a9cbecbce5c21b33b3; static library SHA256 40914bc5681b206fb7a126e98a2569660c2274e4688d6edd42c6cfd243de311f. These are inherited provenance claims from https://github.com/RevMikeG/harbour-across/blob/feature/beta2-ui/docs/provenance/onnxruntime-1.28.2.md, not independently verified Current build outputs. Original build recipe revision 6314c7b252578dc0b8ddd3919b593c4359812818. Across documents SentencePiece 0.2.0 in its CTranslate2 build. Current needs its own audited SDK-compatible build and licence notices; do not copy Across application code or assume its private speech adapter exports the ONNX C++ API.

## Model preparation
On a development host with Python 3.11+ create an isolated virtual environment and install huggingface_hub, numpy, onnxruntime, transformers and sentencepiece. Record exact installed versions for reproducibility. Review the upstream model licence and choose an immutable full revision from https://huggingface.co/intfloat/multilingual-e5-small/commits/main. Run:

    python scripts/prepare-e5.py --revision FULL_REVIEWED_COMMIT_SHA
    python scripts/check-e5-model.py .build/e5

The graph filename is a candidate, not verified at this revision. If absent, inspect the upstream file list and select a supported export; never silently substitute a different graph. The generated manifest records downloaded hashes, not independent upstream authentication. Review graph operators, ARM CPU compatibility, licence, and exact native tokenizer/vector parity before approving assets. Host reference fixtures do not establish ARM compatibility.

Current remains keyword-only by default. No neural model or runtime is bundled by these scripts. A separately audited static/private runtime link recipe, pinned Python dependency lock, native parity comparison, SDK RPM build and device measurements remain necessary.
