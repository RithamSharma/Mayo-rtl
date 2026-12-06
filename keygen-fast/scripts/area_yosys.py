#!/usr/bin/env python3
"""Native Yosys XC7 technology mapping; not Vivado or timing closure.

Install pyosys (native wheel includes ABC) and run from the project root:
    python scripts/area_yosys.py new_matrix
    python scripts/area_yosys.py old_matrix
    python scripts/area_yosys.py full
The old design is preserved verbatim under baseline/oversized_fast/.
"""
import sys
from pathlib import Path
from pyosys import libyosys as y
root=Path(__file__).resolve().parents[1]
import os
os.chdir(root)
mode=sys.argv[1]
if mode in ('new_matrix','old_matrix'):
    matrix='rtl/mayo_matrix_engine.sv' if mode=='new_matrix' else 'baseline/oversized_fast/mayo_matrix_engine.sv'
    y.run_pass(f'read_verilog -sv rtl/gf16.sv rtl/accumulator_bank.sv {matrix}')
    top='mayo_matrix_engine'
elif mode=='full':
    y.run_pass('read_verilog -sv rtl/*.sv')
    top='mayo_keygen_fast_top'
else:
    raise SystemExit('expected old_matrix/new_matrix/full')
y.run_pass(f'hierarchy -check -top {top}')
# Only Xilinx ROM attribute is removed because Yosys has no compatible
# inference for that specific vendor hint. Logic functionality is unchanged.
y.run_pass('setattr -unset rom_style')
y.run_pass(f'synth_xilinx -top {top} -family xc7 -noiopad -noclkbuf')
y.run_pass('check')
y.run_pass('stat -tech xilinx')
