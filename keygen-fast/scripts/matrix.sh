#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
name=${1:-matrix}; lanes=${2:-64}; cols=${3:-8}; tri=${4:-0}
read -ra v <<< "${VERILATOR:-verilator}"
obj="${BUILD_ROOT:-$PWD/build}/$name"
mkdir -p "$obj" reports
"${v[@]}" --cc --exe --assert --top-module matrix_test_top --Mdir "$obj" \
  -GLANES="$lanes" -GCOLS="$cols" -GTRIANGULAR="$tri" \
  rtl/gf16.sv rtl/accumulator_bank.sv rtl/mayo_matrix_engine.sv verification/matrix_test_top.sv "$PWD/verification/matrix_tb.cpp" >"reports/build_$name.log" 2>&1
make -C "$obj" -f Vmatrix_test_top.mk -j"${JOBS:-2}" ${MAKE_EXTRA:-} >>"reports/build_$name.log" 2>&1
"$obj/Vmatrix_test_top" verification/matrix_vectors.txt >"reports/$name.log" 2>&1
