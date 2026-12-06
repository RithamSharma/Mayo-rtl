# High-throughput MAYO1 Round-1 CompactKeyGen — area-corrected RTL

Standalone seed-injected, synthesizable SystemVerilog. **Key generation only**.
The historical Round-1 parameters and all public/secret key bytes match the pinned official
C implementation. The unchanged original design is in `baseline/mayo-keygen-rtl.zip`
(SHA256 49959e020f73e979265279314534baa6187091f2634f28ca39c7b3843b9a2736).
The earlier routed reports are also in `baseline/`.

## Important: area regression fixed in the RTL

The original fast implementation was synthesized by the user at 223,375
total LUTs, including a 202,729-LUT matrix engine. The FPGA could not
place it. This revision removes unnecessary dynamic destination selection
and statically wires the eight full-width vector MACs. The **only changed
RTL file is rtl/mayo_matrix_engine.sv**. The corrected complete core
completed native XC7 technology mapping with 42,279 logic LUT primitives
and 13,272 FFs; no routed Vivado utilization or timing is claimed. See docs/area_fix.md and the new
reports/area_* logs. Prior fast results are archived under
baseline/oversized_fast/; do not present them as corrected design results.

Quick update in the existing Vivado project: replace the file
mayo_matrix_engine.sv (not the top), retain all default parameters,
reset synthesis, then run synthesis again. Inspect hierarchical
utilization before implementation. No new device is required.

## Measured headline results

Default: 64 polynomial lanes, 8 columns, 2 pipelined AES cores, shared round keys,
full banked accumulation, FIFO depth 4. 4,093 elapsed clocks to last accepted key byte,
4,151 to ready/done including scrubbing. 108 byte-exact KeyGen vectors, randomized
output backpressure, recovery from eight reset-abort points. The optional single-core
prefetch variant reaches 5,740 clocks / 5,798 including scrub. Both meet the paper's
5,799 cycle reference on a cycle-count basis. Timing closure and routed FPGA
utilization of these new architectures **not measured**.

## Vivado GUI — recommended for first use

1. Extract the complete archive. Start Vivado 2026.1 with Kintex-7 device support.
2. In the Tcl Console, type:
   ```tcl
   source {/absolute/path/to/mayo-keygen-area/scripts/create_gui_project.tcl}
   ```
   This creates/opens a normal RTL project in `vivado_gui/`. The part is
   **xc7k325tffg900-2**, the design top is **mayo_keygen_fast_top**, and the clock
   constraint is 10 ns. Only synthesizable files in rtl/ are design sources.
   The simulation top is gui_kat_tb.
3. In Flow Navigator choose Simulation > Run Simulation > Run Behavioral Simulation.
   Run All (not just the default 1 us). It compares every byte of the first
   official known-answer vector and asserts the expected 4093 cycles.
   This GUI-specific test has been independently exercised by Verilator; XSim
   itself was unavailable in the development environment.
4. Run Synthesis. Open Synthesized Design, then Report Utilization.
   Use Run Implementation and Open Implemented Design, then Report Utilization,
   Report Timing Summary, Report Power and report DRC. A normal GUI project may
   include I/O buffers and unconstrained pad paths; see below for OOC benchmarks.
5. Do NOT generate a bitstream for a physical board: there are no pin mappings,
   on-board host interface, or entropy generator.

Manual GUI alternative: Create Project -> RTL Project -> Add Sources (all 10
`rtl/*.sv` files) -> Add Constraints (`constraints/kc705.xdc`) -> Parts ->
xc7k325tffg900-2. Right-click mayo_keygen_fast_top under Design Sources,
Set as Top (grayed out if already top). For simulation add only gui_kat_tb.sv
as a simulation source and set it as simulation top. Do not add the baseline,
C++ or verification wrappers to synthesis sources.

For a fair accelerator-only comparison from the GUI Tcl Console:
```tcl
# In a separate fresh Vivado session, no project/netlist loaded
set argv {fast}
source {/absolute/path/to/mayo-keygen-area/scripts/vivado.tcl}
```
Or launch Vivado from its command prompt:
```sh
vivado -mode batch -source scripts/vivado.tcl -tclargs fast
vivado -mode batch -source scripts/vivado.tcl -tclargs single_prefetch 64 8 1 1 1 0 4 1 1 1 1
vivado -mode batch -source scripts/vivado.tcl -tclargs triangular 64 8 2 1 1 1
```
These use out-of-context synthesis and route under identical constraints. In the GUI
use File > Checkpoint > Open (or Tcl `open_checkpoint .../route.dcp`) to inspect
each routed core. Reports and metrics appear in reports/vivado/<variant>/.
Run `python scripts/benchmark.py` afterward. Check WNS >= 0, setup TNS = 0,
hold slack >= 0, THS = 0, route status, and DRC. The reported Fmax derived
from WNS is an *estimate*, not a board measurement. Power is vectorless
unless switching activity is supplied.

## Reproduce functional verification

On Linux/WSL with Python, Verilator 5.x, a C++ compiler and GNU make:
```sh
python -m pip install -r requirements.txt
make test
make sweep
make bench
# Optional: clone and compile official source, regenerate golden data.
make reference
```
The test vectors are already included. The reference source is pinned to
3c9be9ea140b9c0352ed4bd7bb121493b5ff92f3. The original baseline run checked all
100 official KAT and 8 independently seeded keys against both Python and pinned C;
this project reuses those exact vectors. The reference target redoes that independent
check if GitHub is reachable. A network-disabled environment can run all RTL
and mathematical tests with the included fixtures. Use `VERILATOR`, `JOBS`,
`BUILD_ROOT`, and `MAKE_EXTRA` environment overrides as needed.

Parameters, simulation command positional args:
```
scripts/simulate.sh name lanes cols cores pipelined sharedkeys triangular cases fifo counters shared fused prefetch
```
Lanes: 1,2,4,8,16,32,64; cols: 1,2,4,8; cores: 1 or 2; flags 0/1.
The previous design tested all lane and column widths independently.
The corrected design was retested in selected representative configurations.
No exhaustive Cartesian sweep is claimed. See reports/area_* logs. The disabled diagnostic-counter variant reports 0 hardware counts;
the testbench independently measures full elapsed edges.

## Interface

Active-high synchronous reset. After reset, ready stays low through 58 scheduled
memory-clearing edges. Provide 24 seed bytes in seed[8*b+:8] (byte zero in lowest
eight bits). Pulse start on an edge where ready is high. Use ready/valid byte-stream
handshake, one byte per accepted clock. First 1168 bytes are compact PK (16 seed,
36 packed P3 words); next 24 are compact SK. out_secret distinguishes SK,
out_last marks final byte. Backpressure holds data/flags. Once out_last transfers,
58 scrub edges execute, then done pulses and ready returns. Do not use seed as a
board-wide port; integrate an approved entropy source and host interface separately.

Study order: docs/architecture.md -> gf16.sv -> aes_sbox.sv -> aes_round.sv ->
aes_block_engine.sv -> coefficient_stream.sv -> stream_fifo.sv ->
accumulator_bank.sv -> mayo_matrix_engine.sv -> shake256_seed.sv -> top.
See docs/area_fix.md for corrected revision evidence and limitations; docs/correctness.md describes the previous fast revision and shared verification methods. This is research RTL, not
an implementation with a validated side-channel threat model.
