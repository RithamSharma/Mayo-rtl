# Correctness and limitations

The historical Round-1 spec and the pinned official MAYO-C
3c9be9ea140b9c0352ed4bd7bb121493b5ff92f3 are the golden reference. Earlier
baseline generated 100 official KAT and eight independent differential keys
and compared them using the public C reference and independent matrix Python
oracle. The new RTL uses the byte-exact same fixtures (reference_inherited.log).
No expected bytes were altered. The new reference.sh can rerun the pinned C
validation; the pinned source is not bundled and needs repository access.

## Evidence
- reports/unit.log: exhaustive GF multiplication and MAC for all four
  arithmetic choices, 256 bitslice positions, FIPS-197 round keys, SHAKE256
  248-byte independently generated oracle, 256 independent AES blocks and
  random input/output stalling, reset flush.
- reports/matrix_software.log: unfactored vs streamed algebra for 8 adversarial
  artificial matrices and exact triangular/counter address coverage.
- reports/matrix_full.log and matrix_tri_narrow.log: isolated matrix RTL,
  input gaps, every B row (58×256 bytes/case) and every 36 P3 words against
  independently calculated tensors. Full 64×8 and triangular 16×2 tested.
- reports/schedule_model.log: independent per-tag AES ECB pairs compared
  to canonical CTR byte stream, all 108 outputs also validated through the
  abstract streaming/banking model. 8 additional abstract randomized stall
  trials. This is not the RTL timing measurement.
- reports/fast.csv/log: 108 byte-exact integrated RTL transactions with
  consecutive seeds and eight reset-abort points; 4093 elapsed cycles each.
- reports/fast_stall.csv/log: 16 integrated KATs with random output stalls and
  deterministic burst backpressure; bytes and handshake flags stable.
- reports/single_prefetch.csv/log and *_stall: same full 108 and 16 stall tests
  for prefetched single AES. Additional configurations tested with two KATs
  each, all lane sizes and column counts individually, iterative/pipelined,
  single/dual AES, shared/duplicate schedule, FIFO depths 1 and 4, triangular
  full and narrow, all four shared/fused settings, optional counters.
- The HDL includes simulation assertions for coefficient type,row,column
  order, bank range and collision, final data drain, occupancy, duplicate
  alignment, output stability. Assertions enabled in Verilator regression.
- reports/yosys_generic.log: elaboration, process lowering, memory collection
  and structural check. Generic check is not FPGA synthesis or timing.
  See yosys_xc7* logs: initial mapping rejected the vendor ROM inference hint; removing only the hint after hierarchy elaboration progressed to ABC mapping, which did not complete in the allotted runtime. No mapped device utilization is asserted.

## Limitations
No Vivado executable or physical hardware was available here. Actual new
LUTs, FFs, BRAM, DSPs, setup/hold slack, achieved clock, power and routed
area-time figures are unknown. GUI/Tcl instructions and OOC script are
provided, but Vivado itself could not be run. Do not present analytical
capacity or generic cell counts as placed device utilization. The published
paper's 5,799 cycle result belongs to its pipelined AES architecture;
its area is for a full sign/verify/KeyGen accelerator, unlike this core.
Input/output conventions and exact measurement boundaries can differ.

The unit and isolated matrix tests do not constitute exhaustive proof across
all possible seeds or all Cartesian parameter combinations. The scheduled
software model independently checks raw AES coefficient coverage; integrated
KATs and tag checks establish end-to-end correctness, not an exhaustive
cycle-by-cycle RTL dump of every internal AES word across every variant.
Ping-pong/separate MM2, Strassen and deferred reduction are analytical
research options, not delivered RTL. The original baseline is preserved
verbatim, so the old ablations are available in its archive; no new routed
ablation data can be claimed before Vivado execution.

Clock schedule is fixed conditional on external handshakes, but there is
no side-channel, fault attack, or secure physical zeroization certification.
Scrub clears secret-bearing seed, SHAKE state, oil cache and row accumulators
before reuse; C bank contents are written to zero. Registered bank read outputs are also synchronously cleared; unsymmetrized C is not assumed public.
The AES producer inputs/keys are derived public seed; pipeline contents and FIFO validity
are cleared; FIFO RAM entries hold public coefficients until overwritten. Board integration, entropy, authenticated interfaces,
and secure reset/power-loss handling remain external.
