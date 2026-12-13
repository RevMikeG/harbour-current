#!/usr/bin/env python3
"""Acquire explicitly pinned E5 assets and produce a local review manifest."""
import argparse
import hashlib
import json
import pathlib
import re
import shutil
from huggingface_hub import hf_hub_download

p = argparse.ArgumentParser()
p.add_argument("--revision", required=True, help="Full upstream commit SHA, reviewed independently")
p.add_argument("--graph", default="onnx/model_quantized.onnx")
p.add_argument("--output", default=".build/e5")
args = p.parse_args()
if not re.fullmatch(r"[0-9a-f]{40}", args.revision):
    p.error("Supply a full immutable commit SHA")
if args.graph not in ("onnx/model_quantized.onnx", "onnx/model.onnx"):
    p.error("Unsupported candidate graph")
out = pathlib.Path(args.output)
out.mkdir(parents=True, exist_ok=True)
repo = "intfloat/multilingual-e5-small"
assets = [args.graph, "sentencepiece.bpe.model", "tokenizer.json", "tokenizer_config.json", "config.json", "README.md"]
manifest = {"repository": repo, "revision": args.revision, "review_status": "unverified", "assets": {}}
for name in assets:
    src = pathlib.Path(hf_hub_download(repo_id=repo, filename=name, revision=args.revision))
    dst = out / pathlib.Path(name).name
    shutil.copyfile(src, dst)
    with dst.open("rb") as stream:
        digest = hashlib.file_digest(stream, "sha256").hexdigest()
    manifest["assets"][name] = {"file": dst.name, "sha256": digest, "bytes": dst.stat().st_size}
(out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print(out / "manifest.json")
