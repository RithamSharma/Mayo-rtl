#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
verilator --cc --exe --build -j "${JOBS:-4}" --top-module mayo_keygen -Wno-fatal --Mdir obj_stress \
    mayo_params_pkg.sv aes128_encrypt.sv shake256.sv aes128_mvec_stream.sv mayo_coefficient_stream.sv mayo_secret_expander.sv mayo_p3_engine.sv mayo_keygen.sv keygen_stress.cpp
obj_stress/Vmayo_keygen kat_vectors.txt | tee stress_results.csv
test "$(grep -c ',PASS$' stress_results.csv)" -eq 10
