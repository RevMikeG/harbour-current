#!/usr/bin/env python3
"""Host-only reference and calibration; never uses personal reading history."""
import json, pathlib, sys, statistics, math
from tokenizers import Tokenizer
root = pathlib.Path(__file__).resolve().parent.parent
manifest = json.loads((root / "models/e5-manifest.json").read_text())
if len(sys.argv) != 3:
    raise SystemExit("Usage: compare-e5-reference.py TOKENIZER_JSON DEVICE_LOG")
tokenizer = Tokenizer.from_file(sys.argv[1])
tokenizer.enable_truncation(max_length=512)
rows = [line.split("\t") for line in (root / "tests/e5-calibration.tsv").read_text().splitlines()]
vectors = {}
mismatch = 0
for line in pathlib.Path(sys.argv[2]).read_text().splitlines():
    if not line.startswith("ROW\t"): continue
    _, index, ids, vector = line.split("\t")
    i = int(index)
    if i in vectors or not 0 <= i < len(rows): raise ValueError("duplicate or invalid row")
    actual = [int(x) for x in ids.split(",")]
    expected = tokenizer.encode("query: " + rows[i][3]).ids
    if actual != expected:
        mismatch += 1
        print("TOKEN MISMATCH", i, actual, expected)
    v = [float(x) for x in vector.split(",")]
    if len(v) != 384 or not all(math.isfinite(x) for x in v) or abs(sum(x*x for x in v)-1)>0.001: raise ValueError("invalid vector")
    vectors[i] = v
if len(vectors)!=len(rows): raise ValueError("missing rows")
print("Tokenizer exact matches:", len(rows)-mismatch, "/", len(rows))
groups = {"same event": [], "same category different event": [], "different category": []}
pairs = []
for i in range(len(rows)):
    for j in range(i+1,len(rows)):
        sim = sum(a*b for a,b in zip(vectors[i],vectors[j]))
        label = "same event" if rows[i][1]==rows[j][1] else "same category different event" if rows[i][0]==rows[j][0] else "different category"
        groups[label].append(sim)
        pairs.append((label=="same event",sim))
for label, values in groups.items():
    print(label, "n=",len(values),"min=",round(min(values),4),"median=",round(statistics.median(values),4),"max=",round(max(values),4))
for threshold in [0.75,0.80,0.82,0.85,0.88,0.90,0.92]:
    tp=sum(y and s>=threshold for y,s in pairs);fp=sum(not y and s>=threshold for y,s in pairs);fn=sum(y and s<threshold for y,s in pairs)
    print(f"threshold={threshold:.2f} precision={tp/max(1,tp+fp):.3f} recall={tp/max(1,tp+fn):.3f} false positives={fp}")
if mismatch: raise SystemExit("FAIL: tokenizer parity")
print("PASS: tokenizer parity on synthetic corpus; threshold statistics are exploratory")
