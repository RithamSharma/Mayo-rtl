#!/usr/bin/env bash
set -euo pipefail

mkdir -p build
iverilog -g2012 -Wall -DSYNTHESIS -t null -s gf16_vec_add \
  rtl/gf16_vec_add.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s gf16_vec_mac \
  rtl/gf16_mul.sv rtl/gf16_vec_mac.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s gf16_inv \
  rtl/gf16_inv.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s mayo_emulsifier \
  rtl/mayo_emulsifier.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s gf16_matrix_transpose \
  rtl/gf16_matrix_transpose.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s mayo_banked_memory \
  rtl/mayo_banked_memory.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s shake256_stream \
  rtl/keccak_f1600.sv rtl/shake256_stream.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s aes128_ctr_stream \
  rtl/aes128_encrypt.sv rtl/aes128_ctr_stream.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s gf16_gauss_solver \
  rtl/mayo_matrix_ram.sv rtl/gf16_gauss_solver.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s mayo_bitslice_decode \
  rtl/mayo_bitslice_codec.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s mayo_poly_reduce \
  rtl/mayo_poly_reduce.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s mayo_keygen_core \
  rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv rtl/aes128_encrypt.sv \
  rtl/aes128_ctr_stream.sv rtl/mayo_keygen_core.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s mayo_verify_core \
  rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv rtl/aes128_encrypt.sv \
  rtl/aes128_ctr_stream.sv rtl/mayo_verify_core.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s mayo_sign_core \
  rtl/mayo_vector_ram.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv rtl/aes128_encrypt.sv \
  rtl/aes128_ctr_stream.sv rtl/mayo_matrix_ram.sv rtl/gf16_gauss_solver.sv rtl/mayo_sign_core.sv
iverilog -g2012 -Wall -t null -s urbana_mayo_uart_top -Purbana_mayo_uart_top.OPERATION=3 \
  rtl/uart_rx.sv rtl/uart_tx.sv rtl/keccak_f1600.sv rtl/shake256_stream.sv \
  rtl/aes128_encrypt.sv rtl/aes128_ctr_stream.sv rtl/mayo_vector_ram.sv rtl/mayo_verify_core.sv \
  rtl/mayo_matrix_ram.sv rtl/gf16_gauss_solver.sv rtl/mayo_keygen_core.sv rtl/mayo_sign_core.sv \
  rtl/board/urbana_mayo_uart_top.sv
iverilog -g2012 -Wall -DSYNTHESIS -t null -s urbana_mayo_demo \
  rtl/gf16_mul.sv rtl/gf16_vec_mac.sv rtl/board/urbana_mayo_demo.sv
