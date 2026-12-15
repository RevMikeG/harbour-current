#!/usr/bin/env python3
"""Fetch only pinned, checksummed E5 artifacts on the build host."""
import hashlib
import json
import pathlib
import subprocess
root = pathlib.Path(__file__).resolve().parent.parent
manifest = json.loads((root / "models/e5-manifest.json").read_text())
out = root / ".build/neural/model"
out.mkdir(parents=True, exist_ok=True)
def digest(path):
    h = hashlib.sha256()
    with path.open("rb") as f:
        for block in iter(lambda: f.read(1024 * 1024), b""):
            h.update(block)
    return h.hexdigest()
for entry in manifest["files"]:
    target = out / entry["name"]
    if not target.is_file() or digest(target) != entry["sha256"]:
        temp = target.with_suffix(target.suffix + ".part")
        url = f'https://huggingface.co/{manifest["repository"]}/resolve/{manifest["revision"]}/{entry["path"]}'
        try:
            subprocess.run(["curl", "--fail", "--location", "--proto", "=https", "--proto-redir", "=https", "--retry", "2", "--output", str(temp), url], check=True)
            if digest(temp) != entry["sha256"]:
                raise RuntimeError("Checksum mismatch: " + entry["name"])
            temp.replace(target)
        finally:
            if temp.exists():
                temp.unlink()
    print(entry["sha256"], target.name, target.stat().st_size)
print("PASS: pinned model and tokenizer hashes")
