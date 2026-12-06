#!/usr/bin/env bash
# Smoke-test each geometry and isolated architecture knob (not Cartesian sweep).
set -euo pipefail
cd "$(dirname "$0")/.."
for l in 1 2 4 8 16 32; do scripts/simulate.sh lane$l $l 8;done
for c in 1 2 4; do scripts/simulate.sh col$c 64 $c;done
scripts/simulate.sh dual_iter 64 8 2 0
scripts/simulate.sh single_iter 64 8 1 0
scripts/simulate.sh single_pipe 64 8 1 1
scripts/simulate.sh duplicate_keys 64 8 2 1 0
scripts/simulate.sh triangular 64 8 2 1 1 1
scripts/simulate.sh fifo1 64 8 2 1 1 0 2 1
scripts/simulate.sh tri_narrow 16 2 2 1 1 1
scripts/simulate.sh no_shared 64 8 2 1 1 0 2 4 1 0 1
scripts/simulate.sh no_fused 64 8 2 1 1 0 2 4 1 1 0
scripts/simulate.sh plain_arithmetic 64 8 2 1 1 0 2 4 1 0 0
scripts/simulate.sh no_counters 64 8 2 1 1 0 2 4 0
scripts/simulate.sh single_prefetch 64 8 1 1 1 0 108 4 1 1 1 1
"${BUILD_ROOT:-$PWD/build}/single_prefetch/Vmayo_keygen_fast_top" verification/vectors.txt 16 stall >reports/single_prefetch_stall.csv 2>reports/single_prefetch_stall.log
