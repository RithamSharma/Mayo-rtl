#!/usr/bin/env bash
# All builds use the same device, frequency, and default implementation strategies.
set -euo pipefail
cd "$(dirname "$0")/.."
v=${VIVADO:-vivado}
for l in 1 2 4 8 16 32; do "$v" -mode batch -source scripts/vivado.tcl -tclargs lane$l $l 8;done
for c in 1 2 4; do "$v" -mode batch -source scripts/vivado.tcl -tclargs col$c 64 $c;done
"$v" -mode batch -source scripts/vivado.tcl -tclargs fast
"$v" -mode batch -source scripts/vivado.tcl -tclargs single_prefetch 64 8 1 1 1 0 4 1 1 1 1
"$v" -mode batch -source scripts/vivado.tcl -tclargs single_pipe 64 8 1 1
"$v" -mode batch -source scripts/vivado.tcl -tclargs triangular 64 8 2 1 1 1
"$v" -mode batch -source scripts/vivado.tcl -tclargs duplicate_keys 64 8 2 1 0
"$v" -mode batch -source scripts/vivado.tcl -tclargs dual_iter 64 8 2 0
"$v" -mode batch -source scripts/vivado.tcl -tclargs single_iter 64 8 1 0
"$v" -mode batch -source scripts/vivado.tcl -tclargs fifo1 64 8 2 1 1 0 1
"$v" -mode batch -source scripts/vivado.tcl -tclargs no_shared 64 8 2 1 1 0 4 1 0 1
"$v" -mode batch -source scripts/vivado.tcl -tclargs no_fused 64 8 2 1 1 0 4 1 1 0
"$v" -mode batch -source scripts/vivado.tcl -tclargs plain_arithmetic 64 8 2 1 1 0 4 1 0 0
"$v" -mode batch -source scripts/vivado.tcl -tclargs no_counters 64 8 2 1 1 0 4 0
"$v" -mode batch -source scripts/vivado.tcl -tclargs tri_narrow 16 2 2 1 1 1
