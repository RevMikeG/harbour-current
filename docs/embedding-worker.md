# Experimental background embedding infrastructure

The worker is owner-thread controlled, with one inference thread and at most 32 queued requests. The encoder and SQLite connection are used only on the worker thread. Call start/request/stop from the owner thread. Results arrive via queued callbacks; cancelled generations are ignored. Shutdown waits for the currently running inference to finish; cancellation does not interrupt an active ONNX call. No model assets are downloaded.

The cache uses SHA256 of exact headline UTF-8 and a caller-supplied model revision (must cover weights, tokenizer and pooling/prefix convention). It stores 384 little-endian float32 values, validates and normalizes vectors, and keeps at most 5000 entries using last-access pruning. Use a private app-data database path. The cache stores representations of candidate articles, not a learned profile.

This is experimental infrastructure, not yet connected to NewsEngine or the production build. Persistent signed interaction history, model asset verification, scheduling policy, cache hit metrics, owner-thread lifecycle tests, and reference inference parity remain outstanding. A separate qmake cache test is supplied; it requires Qt SQLite. No SDK or device tests have been run.
