# Paper implementation completeness

This matrix separates reproducible functionality from claims that require the
authors' unpublished RTL or a specific implementation tool/library.

| Paper item | Status in this repository | Evidence |
|---|---|---|
| Round-1 MAYO1/3/5 parameters | Implemented | `model_sv/mayo_params_pkg.sv`, root parameter package |
| Algorithms 1--5: KeyGen, sampling, Sign, Verify | Implemented for all Round-1 sets | `model_sv/mayo_native_pkg.sv`; all-profile byte comparison and E2E tests |
| Synthesizable byte-stream KeyGen/Sign/Verify | Complete for paper MAYO1 | `rtl/mayo_*_core.sv`; KAT and chained E2E RTL tests |
| GF(16), AES-128-CTR, SHAKE256 | Implemented | exhaustive/KAT RTL tests |
| Emulsifier/whipping and polynomial reduction | Implemented | RTL and all-profile model tests |
| Gaussian solution sampling | Implemented | full-rank, residual, shifted-pivot, and rank-deficient tests |
| On-the-fly coefficient generation | Implemented | AES-CTR-fed KeyGen/Sign/Verify cores |
| k-way ALU and banked memory architecture | Implemented parametrically | root Figure-1 core, DMA, memory wrapper, ALU tests |
| Flexible transpose throughput | Implemented parametrically | `TAU`-parameterized pipelined transpose and benchmarks |
| FPGA host/transport | Implemented for MAYO1 | Urbana UART KeyGen/Sign/Verify KAT tests and Vivado scripts |
| Synthesizable byte-stream MAYO3/MAYO5 top levels | Not present | All-profile behavior is covered by the native SV model; root datapaths are parameterized |
| Authors' exact FPGA/ASIC netlists, floorplan, and cycle schedule | Not reproducible from the paper alone | No public author RTL repository was located; the paper is not an HDL specification |
| Reported 28 nm ASIC and 1.5 GHz results | Not reproduced | Requires the authors' constraints and commercial 28 nm standard-cell/memory libraries |
| Reported FPGA place-and-route numbers | Not reproduced here | Requires supported boards, licensed Vivado, and implementation runs |

The functional MAYO algorithm is therefore complete and independently checked
for all Round-1 profiles. The synthesizable end-to-end appliance is MAYO1. Do
not describe this repository as a bit-for-bit reproduction of the authors'
unreleased accelerator or its physical-design results.
