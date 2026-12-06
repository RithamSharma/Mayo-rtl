# Area regression: Vivado hierarchical report and structural correction

The first fast core failed placement on xc7k325tffg900-2. The user's
Vivado 2026.1 synthesized hierarchy is preserved in
baseline/oversized_fast/hierarchical.rpt, with its exact original matrix
engine source and previous simulation logs.

## Measured diagnosis

Total LUTs: 223,375 (221,735 logic LUTs; 1,640 LUTRAM LUTs).
Matrix engine: 202,729 total LUTs (90.76% of design).
AES coefficient generator: 15,249 total LUTs.
Eight GF16 vector MACs: 3,917 combined.
Eight accumulator bank hierarchies: 131,471 total LUTs.
Matrix local logic: 67,341 total LUTs.
The bank hierarchies include logic attributed by Vivado synthesis; this
does not mean the actual RAM cells need that many LUTs. Each bank holds
8 x 256 bits; the excessive inferred logic is consistent with the
dynamic masked-write and selection networks in the original source.

## Source changes — only rtl/mayo_matrix_engine.sv

The old source selected a physical column using a runtime group counter
even when there are eight physical MACs. It selected a 256-bit chunk
using a runtime lane offset even when the lane width is 256 bits.
Most importantly, it wrote row_acc[variable][variable+:W] and constructed
bank write data with a variable destination slice. A general hardware
implementation may construct a crossbar, barrel shifter and masked
write network. The counters are zero on the full-width default schedule,
but the synthesizer need not discover those sequential invariants.

The corrected source uses elaboration-time generate branches:

- COLS=8: MAC g is statically wired to row_acc[g] and bank_dout[g].
- LANES=64: complete 256-bit words go to the MAC and bank.
- Each B row column and each narrower chunk has its own local
  enable and constant bit destination. P2 targets the column via equality.
- A bank write word is either the complete MAC result or, when configured
  narrow, a set of local constant-width chunk muxes.
- The bank write enable governs whether the RAM entry changes, so there
  is no separate full-word data selector for write_sel.
- MM2 shares one indexed oil scalar; the optional triangular mirrored
  B vector is selected once and shared. Narrow geometry retains scheduling.

All matrix equations, reset, byte serialization, counter scheduling,
pipelined AES, memory depth and timing protocol are unchanged. No
change to MAYO parameters or round-1 encoding. This is a synthesis
structural optimization, not a reduction in arithmetic lanes.

## Validation and reproducibility

The replacement module is pin-compatible with the original. For a
quick fix in the existing Vivado project, back up the old source,
replace only rtl/mayo_matrix_engine.sv, keep 64 lanes and 8 columns,
reset/rerun synthesis and implementation. Do not change FPGA part.

Native Yosys (pyosys + bundled ABC) maps the corrected standalone
matrix to XC7 primitive netlist. The counts are not Vivado occupied
slice LUTs and cannot establish placement, route or timing closure.
Raw logs are in reports/area_*_xc7.log. The old matrix fails the native
synthesis frontend's internal signed shift cell check; the old Vivado
report is the actual measured area. Generic identical process lowering
passes show the old local matrix has 533 cells and 43 shift-family
operations (9 shift, 25 shiftx, 9 shl) vs 270 cells and 1 shiftx in the
corrected design. These are abstract RTLIL cells, not LUTs.

Run scripts/area_yosys.py with pyosys installed for an independently
reproducible open-source mapping. Full device place/routing must still
be run in Vivado.

Default dual AES: 108 exact KAT/differential transactions and 16
random-output-stall transactions, with reset abort/recovery tested.
No-stall latency 4093 cycles, 4151 including scrub. Single AES with
prefetch also passes 108 exact and 16 stall transactions, 5740/5798 cycles.
Isolated matrix tests compare every B row and all 36 P3 words for eight
artificial matrices under input gaps. Full, triangular, and narrow
geometries tested; see the new logs. The previous 22-configuration
sweep is historical evidence only, not a corrected sweep.

## Corrected mapping result

The complete corrected dual-pipeline core successfully completed native
Yosys XC7 technology mapping (exit 0, check reports zero problems).
Logic primitive counts: LUT2=6650, LUT3=7710, LUT4=5092, LUT5=5285,
LUT6=17542 (sum 42,279); FF=13,272; RAM32M=389; RAM64M=11;
no BRAM/DSP primitives. MUXF7=5824, MUXF8=2912. The mapper's separate
estimated logic-cell metric is 35,629 (not a physical slice count).
Corrected matrix-only mapping: 16,360 logic LUT primitives, 4,123 FF,
344 RAM32M and 11 RAM64M; estimated logic cells 12,166.
Neither metric is the same as Vivado's occupied slice LUT count:
LUT packing and distributed RAM utilization differ by tool. No exact
percentage area reduction, routed delay, frequency or power is claimed.
All raw mapped statistics and checks are included. See
benchmarks/area_results.csv for the tool-labeled comparison.

Five matrix geometries (64x8 full, 64x8 triangular, 16x2 triangular,
32x8 full and 64x4 full) each passed eight corner-case matrices with
all B and P3 words checked. The full and single-AES variants retained
all their measured transaction latencies after the change.
