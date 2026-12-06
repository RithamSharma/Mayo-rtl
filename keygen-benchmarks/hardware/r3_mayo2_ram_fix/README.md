# Round-3 MAYO2 baseline RAM correction

The original 58,427-cycle RTL could not synthesize in Vivado 2026.1: the
242,944-bit p1o_plus_p2 array (949 x 256) had asynchronous array reads and was
written from an asynchronous-reset controller. Vivado could not infer RAM or
dissolve such a large array. Do not increase dissolveMemorySizeLimit.

## Scope

Only two RTL files changed compared with the previous benchmark kit:
- mayo_p3_engine.sv: synchronous single-port BRAM-style access to the linear
  (949 x 256) and full (169 x 256) matrices, no memory reset, explicit clear
  before compute, registered read then arithmetic/write, serialized P3 reads.
  The oil array is distributed RAM with a clocked write and asynchronous read.
- mayo_secret_expander.sv: move the oil-byte array write into a clocked process
  with no asynchronous reset, retaining its original byte/nibble ordering.

No GF(16), AES, SHAKE, dimensions, key packing, top-level I/O or equations changed.
MAYO2 Round 3: q=16,n=86,m=64,o=13,v=73,k=5; compact SK 24 B, PK 2928 B.
The revised baseline takes more cycles; do not reuse the original 58,427 cycle
count. No post-KeyGen scrub was added; the existing CLEAR clears accumulators
at the beginning of each new operation, and oil is rewritten before computation.
Security equivalence to the R1 post-transaction scrub boundary is not claimed.

## Run on Vivado

Extract this ZIP into Downloads/mayo-r3-ram-fix. In a fresh Vivado session:
```tcl
source {/home/rithams/Downloads/mayo-r3-ram-fix/run_vivado.tcl}
```
Or run `vivado -mode batch -source run_vivado.tcl` from this directory.
The fixed script keeps the exact same xc7k325tffg900-2, 100 MHz, OOC synthesis and
1 ns max / 0 ns min I/O constraints as the R1 runs. It is not board-ready.
The result folder is r3_mayo2_ram_fix_100MHz. Check memory_cells.txt and
synth_hierarchy.rpt: the wide accumulators should map to BRAM; confirm in your
actual Vivado reports. Vivado is unavailable in the execution environment,
so no routed resources, timing closure or device-tested inference are claimed.
No false paths, multicycle paths, or increased dissolve-memory limit.
Tcl scripts were checked for lexical completeness, not executed in Vivado.

## Diagnose the Round-1 hold violations without changing constraints

Open a fresh Vivado session for each routed checkpoint. Example:
```tcl
set argv [list {/home/rithams/Downloads/MAYO-KeyGen-benchmark-kit/hardware/vivado_results/r1_fast_100MHz/route.dcp}]
source {/home/rithams/Downloads/mayo-r3-ram-fix/diagnose_existing.tcl}
```
Repeat for r1_baseline_100MHz. The timing_diagnostics folder separates
register-to-register, input-to-register, register-to-output min/max reports.
Full timing remains authoritative. Do not call either design fully timing
closed if any negative hold slack remains. Since both worst hold paths start
at seed inputs, the exact external clock/data interface timing needs definition.
No artificial input-delay relaxation is proposed. If internal hold passes, report
that separately; it is not proof of complete interface closure.

## Verification

Run `bash run_kat.sh` and `bash run_stress.sh` with Verilator 5.x and GCC.
Both use independent official MAYO-C KAT keypairs, not golden data produced
by this RTL. The stress test exercises seven reset abort points followed by
10 repeated transactions without reset and independently randomized output
backpressure. It also tests stable valid/data/index across stalls and every
accepted key byte. The standard KAT checks the expected 24 secret and 2928
public bytes. No mathematical changes, but simulation is not formal equivalence
or a post-route functional test.

The PyPI Verilator build may need its PCH make setting explicitly specified:
after generating with --cc --exe (without --build), use
`make -C obj_dir -f Vmayo_keygen.mk -j4 CFG_CXXFLAGS_PCH_I=-include`.

## Completed checks in this package

- 100/100 official R3 MAYO2 KATs pass (kat_results.csv).
- Final accepted key byte: 106,152 cycles on every KAT. Done: 106,155 cycles.
- 10/10 stall/reuse transactions pass after seven reset-abort points (stress_results.csv).
- Extracted port logic for the two corrected large arrays was mapped independently
  with Yosys 0.71, `synth_xilinx -family xc7 -top ram_mapping_smoke -noiopad -noclkbuf -run begin:map_ffram`.
  It produced 15 RAMB18E1 and 4 RAMB36E1 cells (11.5 BRAM36 equivalents); this
  is an isolated RAM mapping smoke test, NOT full-accelerator utilization or
  actual Vivado mapping. Source and raw log are included.
- Six other RTL design files are unchanged (see patch files).
