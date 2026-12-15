#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p .build/neural/probes
g++ -std=c++11 -O2 tests/semantic_stories_probe.cpp -o .build/neural/probes/semantic-stories
.build/neural/probes/semantic-stories
