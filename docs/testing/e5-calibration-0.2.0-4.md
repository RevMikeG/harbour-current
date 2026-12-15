# E5 calibration 0.2.0-4 — maintainer-reported results, 2026-12-15

Reference tokenizers 0.21.4, pinned Xenova revision 761b726dd34fb83930e26aab4e9ac3899aa1fa78.
Observed downloaded tokenizer.json SHA256: 0b44a9d7b51c3c62626640cda0e2c2f70fdacdc25bbbd68038369d14ebdf4c39 (observed hash, not independently authenticated).
Exact token IDs: 60/60 matches.

| Pair group | Count | Min | Median | Max |
|---|---:|---:|---:|---:|
| Same event | 60 | .7748 | .8667 | .9114 |
| Same category different event | 90 | .7167 | .7787 | .8631 |
| Different category | 1620 | .6684 | .7473 | .8467 |

| Threshold | Precision | Recall | FP |
|---|---:|---:|---:|
| .75 | .067 | 1 | 834 |
| .80 | .281 | .950 | 146 |
| .82 | .500 | .867 | 52 |
| .85 | .930 | .667 | 3 |
| .88 | 1 | .333 | 0 |
| .90 | 1 | .100 | 0 |
| .92 | undefined (script displays 0) | 0 | 0 |

Synthetic same-event classification only: not evidence of user preference prediction or broad real-world accuracy. Candidate related-story threshold .85 with additional time/entity/lexical guards, not a production decision. Recommendation scoring needs distinct bounded, conservatively weighted topical signals and explicit feedback validation. Old .45 floor is poorly supported by observed unrelated scores. Full independent numerical embedding parity, difficult same-language near misses, unseen events, flight-mode confirmation, actual cache-hit latency, worker lifecycle, reset integration and whole-app performance remain pending. No live scoring changes; normal RPM unchanged.
