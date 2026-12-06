#!/usr/bin/env bash
# Reproduce the default full regression; additional variant sweeps below.
set -euo pipefail
cd "$(dirname "$0")/.."
python verification/matrix_checks.py
python verification/schedule_model.py
python verification/generate_matrix_vectors.py
scripts/unit.sh
scripts/matrix.sh matrix_full 64 8 0
scripts/matrix.sh matrix_tri_narrow 16 2 1
scripts/simulate.sh fast 64 8 2 1 1 0 108
"${BUILD_ROOT:-$PWD/build}/fast/Vmayo_keygen_fast_top" verification/vectors.txt 16 stall >reports/fast_stall.csv 2>reports/fast_stall.log
