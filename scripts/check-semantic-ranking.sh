#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p .build/neural/probes
g++ -std=c++11 -O2 tests/semantic_ranking_probe.cpp -o .build/neural/probes/semantic-ranking
.build/neural/probes/semantic-ranking
