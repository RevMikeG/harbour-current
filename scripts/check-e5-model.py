#!/usr/bin/env python3
"""Host-only graph and reference tokenizer checks; no runtime downloads."""
import argparse
import hashlib
import json
import pathlib
import numpy as np
import onnxruntime as ort
from transformers import AutoTokenizer

p = argparse.ArgumentParser()
p.add_argument("directory", type=pathlib.Path)
args = p.parse_args()
root = args.directory
manifest = json.loads((root / "manifest.json").read_text())
for asset in manifest["assets"].values():
    path = root / asset["file"]
    with path.open("rb") as stream:
        assert hashlib.file_digest(stream, "sha256").hexdigest() == asset["sha256"], path
graph = next(root / a["file"] for n, a in manifest["assets"].items() if n.endswith(".onnx"))
session = ort.InferenceSession(str(graph), providers=["CPUExecutionProvider"])
assert {i.name for i in session.get_inputs()} == {"input_ids", "attention_mask"}
assert all(i.type == "tensor(int64)" for i in session.get_inputs())
assert "last_hidden_state" in {o.name for o in session.get_outputs()}
tokenizer = AutoTokenizer.from_pretrained(str(root), local_files_only=True)
fixtures = ["Electric vehicle battery technology", "Neue Batterien für Elektroautos", "Cricket team wins championship", "A café in Köln — 2026", "Sailfish OS: update!", "Unicode: ÄÖÜ ß 東京"]
vectors = []
results = []
for headline in fixtures:
    inputs = tokenizer("query: " + headline, return_tensors="np", truncation=True, max_length=512)
    feed = {k: inputs[k].astype(np.int64) for k in ("input_ids", "attention_mask")}
    hidden = session.run(["last_hidden_state"], feed)[0]
    mask = feed["attention_mask"][..., None]
    v = (hidden * mask).sum(axis=1) / mask.sum(axis=1)
    v = v[0]
    assert v.shape == (384,) and np.isfinite(v).all() and np.linalg.norm(v) > 0
    v /= np.linalg.norm(v)
    vectors.append(v)
    results.append({"headline": headline, "ids": feed["input_ids"][0].tolist(), "embedding": v.tolist()})
assert float(vectors[0] @ vectors[1]) > float(vectors[0] @ vectors[2])
(root / "reference-fixtures.json").write_text(json.dumps(results, ensure_ascii=False, indent=2) + "\n")
print("Host graph and reference fixtures generated; native parity not yet verified.")
