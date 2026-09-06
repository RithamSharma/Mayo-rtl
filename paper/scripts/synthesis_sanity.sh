#!/usr/bin/env bash
set -euo pipefail

mkdir -p reports build
if ! command -v yosys >/dev/null 2>&1; then
  printf '%s\n' 'FAIL: Yosys is not installed; synthesis was not performed.' \
    | tee reports/synthesis_sanity.txt
  exit 2
fi

summary=reports/synthesis_sanity.txt
: >"$summary"

run_check() {
  local top=$1
  shift
  local log="build/yosys_${top}.log"
  yosys -q -l "$log" -p "read_verilog -sv $*; hierarchy -check -top $top; proc; opt; memory_collect; check; stat"
  if ! grep -q 'Found and reported 0 problems' "$log"; then
    tail -n 80 "$log" >&2
    return 1
  fi
  printf 'PASS %s\n' "$top" | tee -a "$summary"
}

run_elaboration_check() {
  local top=$1
  shift
  local log="build/yosys_${top}_elab.log"
  yosys -q -l "$log" -p "read_verilog -sv $*; hierarchy -check -top $top; check"
  if ! grep -q 'Found and reported 0 problems' "$log"; then
    tail -n 80 "$log" >&2
    return 1
  fi
  printf 'PASS %s elaboration (use Vivado for technology synthesis)\n' "$top" | tee -a "$summary"
}

run_check gf16_vec_mac rtl/gf16_mul.sv rtl/gf16_vec_mac.sv
run_check mayo_keygen_core rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv \
  rtl/shake256_stream.sv rtl/aes128_encrypt.sv rtl/aes128_ctr_stream.sv \
  rtl/mayo_keygen_core.sv
run_check mayo_verify_core rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv \
  rtl/shake256_stream.sv rtl/aes128_encrypt.sv rtl/aes128_ctr_stream.sv \
  rtl/mayo_verify_core.sv
run_elaboration_check mayo_sign_core rtl/mayo_vector_ram.sv rtl/mayo_matrix_ram.sv \
  rtl/gf16_gauss_solver.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv \
  rtl/aes128_encrypt.sv rtl/aes128_ctr_stream.sv rtl/mayo_sign_core.sv
