#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p .build/neural/probes
g++ -std=c++11 -O2 -fPIC tests/embeddingcache_probe.cpp src/embeddingcache.cpp \
 $(pkg-config --cflags --libs Qt5Core Qt5Sql) -o .build/neural/probes/embedding-cache
.build/neural/probes/embedding-cache
