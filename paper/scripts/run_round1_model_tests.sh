#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
bash scripts/materialize_round1_vectors.sh
verilator --binary --timing -Wno-fatal -Wno-TIMESCALEMOD -Wno-WIDTH \
  --top-module tb_round1_native_param --Mdir build/verilator_round1 \
  model_sv/mayo_params_pkg.sv model_sv/mayo_crypto_pkg.sv \
  model_sv/mayo_native_pkg.sv tb/tb_round1_native_param.sv

pids=()
for parameter_set in 1 2 3 5; do
  build/verilator_round1/Vtb_round1_native_param "+P=${parameter_set}" \
    > "build/round1_model_${parameter_set}.log" 2>&1 &
  pids+=("$!")
done
status=0
for pid in "${pids[@]}"; do
  wait "$pid" || status=1
done
for parameter_set in 1 2 3 5; do
  sed -n '1,80p' "build/round1_model_${parameter_set}.log"
done
exit "$status"
