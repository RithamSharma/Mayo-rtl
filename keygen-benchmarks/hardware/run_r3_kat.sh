#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/r3_mayo2"
# Standard Verilator installation (5.x).
verilator --cc --exe --build -j "${JOBS:-4}" --top-module mayo_keygen -Wno-fatal --Mdir obj_dir \
    mayo_params_pkg.sv aes128_encrypt.sv shake256.sv aes128_mvec_stream.sv mayo_coefficient_stream.sv mayo_secret_expander.sv mayo_p3_engine.sv mayo_keygen.sv keygen_bench.cpp
obj_dir/Vmayo_keygen kat_vectors.txt 100 | tee kat_results.csv
test "$(grep -c ',PASS$' kat_results.csv)" -eq 100
