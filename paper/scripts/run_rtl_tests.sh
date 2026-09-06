#!/usr/bin/env bash
set -euo pipefail

mkdir -p build

iverilog -g2012 -Wall -s tb_mayo_params -o build/tb_mayo_params.vvp \
  rtl/mayo_params_pkg.sv tb/tb_mayo_params.sv
vvp build/tb_mayo_params.vvp

iverilog -g2012 -Wall -s tb_gf16_scalar -o build/tb_gf16_scalar.vvp \
  rtl/gf16_mul.sv rtl/gf16_inv.sv tb/tb_gf16_scalar.sv
vvp build/tb_gf16_scalar.vvp

iverilog -g2012 -Wall -s tb_gf16_vectors -o build/tb_gf16_vectors.vvp \
  rtl/gf16_mul.sv rtl/gf16_vec_add.sv rtl/gf16_vec_mac.sv \
  tb/tb_gf16_vectors.sv
vvp build/tb_gf16_vectors.vvp

iverilog -g2012 -Wall -s tb_mayo_support -o build/tb_mayo_support.vvp \
  rtl/mayo_emulsifier.sv rtl/gf16_matrix_transpose.sv \
  tb/tb_mayo_support.sv
vvp build/tb_mayo_support.vvp

iverilog -g2012 -Wall -s tb_shake256 -o build/tb_shake256.vvp \
  rtl/keccak_f1600.sv rtl/shake256_stream.sv tb/tb_shake256.sv
vvp build/tb_shake256.vvp

iverilog -g2012 -Wall -s tb_aes128 -o build/tb_aes128.vvp \
  rtl/aes128_encrypt.sv rtl/aes128_ctr_stream.sv tb/tb_aes128.sv
vvp build/tb_aes128.vvp

iverilog -g2012 -Wall -s tb_gf16_gauss_solver -o build/tb_gf16_gauss_solver.vvp \
  rtl/mayo_matrix_ram.sv rtl/gf16_gauss_solver.sv tb/tb_gf16_gauss_solver.sv
vvp build/tb_gf16_gauss_solver.vvp

iverilog -g2012 -Wall -s tb_mayo_layout_reduce -o build/tb_mayo_layout_reduce.vvp \
  rtl/mayo_bitslice_codec.sv rtl/mayo_poly_reduce.sv \
  tb/tb_mayo_layout_reduce.sv
vvp build/tb_mayo_layout_reduce.vvp

iverilog -g2012 -Wall -s tb_mayo_keygen_core -o build/tb_mayo_keygen_core.vvp \
  rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv rtl/aes128_encrypt.sv \
  rtl/aes128_ctr_stream.sv rtl/mayo_keygen_core.sv tb/tb_mayo_keygen_core.sv
vvp build/tb_mayo_keygen_core.vvp

iverilog -g2012 -Wall -s tb_mayo_verify_core -o build/tb_mayo_verify_core.vvp \
  rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv rtl/aes128_encrypt.sv \
  rtl/aes128_ctr_stream.sv rtl/mayo_verify_core.sv tb/tb_mayo_verify_core.sv
vvp build/tb_mayo_verify_core.vvp

iverilog -g2012 -Wall -s tb_mayo_sign_core -o build/tb_mayo_sign_core.vvp \
  rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv rtl/aes128_encrypt.sv \
  rtl/aes128_ctr_stream.sv rtl/mayo_matrix_ram.sv rtl/gf16_gauss_solver.sv rtl/mayo_sign_core.sv \
  tb/tb_mayo_sign_core.sv
vvp build/tb_mayo_sign_core.vvp

iverilog -g2012 -Wall -s tb_mayo_end_to_end -o build/tb_mayo_end_to_end.vvp \
  rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv rtl/aes128_encrypt.sv \
  rtl/aes128_ctr_stream.sv rtl/mayo_matrix_ram.sv rtl/gf16_gauss_solver.sv \
  rtl/mayo_keygen_core.sv rtl/mayo_sign_core.sv rtl/mayo_verify_core.sv \
  tb/tb_mayo_end_to_end.sv
vvp build/tb_mayo_end_to_end.vvp

iverilog -g2012 -Wall -s tb_urbana_mayo_uart_bounds -o build/tb_urbana_mayo_uart_bounds.vvp \
  rtl/uart_rx.sv rtl/uart_tx.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv \
  rtl/aes128_encrypt.sv rtl/aes128_ctr_stream.sv rtl/mayo_vector_ram.sv rtl/mayo_verify_core.sv \
  rtl/mayo_matrix_ram.sv rtl/gf16_gauss_solver.sv rtl/mayo_keygen_core.sv rtl/mayo_sign_core.sv \
  rtl/board/urbana_mayo_uart_top.sv tb/tb_urbana_mayo_uart_bounds.sv
vvp build/tb_urbana_mayo_uart_bounds.vvp

iverilog -g2012 -Wall -s tb_urbana_mayo_uart_verify -o build/tb_urbana_mayo_uart_verify.vvp \
  rtl/uart_rx.sv rtl/uart_tx.sv rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv \
  rtl/shake256_stream.sv rtl/aes128_encrypt.sv rtl/aes128_ctr_stream.sv \
  rtl/mayo_matrix_ram.sv rtl/gf16_gauss_solver.sv rtl/mayo_keygen_core.sv rtl/mayo_sign_core.sv \
  rtl/mayo_verify_core.sv rtl/board/urbana_mayo_uart_top.sv \
  tb/tb_urbana_mayo_uart_verify.sv
vvp build/tb_urbana_mayo_uart_verify.vvp

for operation in keygen sign; do
  iverilog -g2012 -Wall -s tb_urbana_mayo_uart_${operation} -o build/tb_urbana_mayo_uart_${operation}.vvp \
    rtl/uart_rx.sv rtl/uart_tx.sv rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv \
    rtl/shake256_stream.sv rtl/aes128_encrypt.sv rtl/aes128_ctr_stream.sv \
    rtl/mayo_matrix_ram.sv rtl/gf16_gauss_solver.sv rtl/mayo_keygen_core.sv rtl/mayo_sign_core.sv \
    rtl/mayo_verify_core.sv rtl/board/urbana_mayo_uart_top.sv \
    tb/tb_urbana_mayo_uart_${operation}.sv
  vvp build/tb_urbana_mayo_uart_${operation}.vvp
done

iverilog -g2012 -Wall -s tb_urbana_mayo_demo -o build/tb_urbana_mayo_demo.vvp \
  rtl/gf16_mul.sv rtl/gf16_vec_mac.sv rtl/board/urbana_mayo_demo.sv \
  tb/tb_urbana_mayo_demo.sv
vvp build/tb_urbana_mayo_demo.vvp
