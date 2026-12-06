#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
read -ra v <<< "${VERILATOR:-verilator}"
obj="${BUILD_ROOT:-$PWD/build}/unit"
mkdir -p "$obj" reports
"${v[@]}" --cc --exe --assert --top-module unit_top --Mdir "$obj" rtl/*.sv verification/unit_top.sv "$PWD/verification/unit_tb.cpp" >reports/build_unit.log 2>&1
make -C "$obj" -f Vunit_top.mk -j"${JOBS:-2}" ${MAKE_EXTRA:-} >>reports/build_unit.log 2>&1
"$obj/Vunit_top" verification/aes_vectors.txt >reports/unit.log
