# MAYO FPGA KeyGen — December 2026 update

The latest experiments are in **[keygen-fast](keygen-fast/)** (Round-1 MAYO1, 4,093 simulated cycles to final key byte) and **[keygen-benchmarks](keygen-benchmarks/)** (reproducible baseline/optimized comparison, software results and routed evidence).

- [Area-corrected RTL, verification and Vivado instructions](keygen-fast/README.md)
- [Physical timing harness and instructions](keygen-benchmarks/hardware/PHYSICAL_BENCHMARK.md)
- [Round-3 MAYO2 RAM correction and KAT results](keygen-benchmarks/hardware/r3_mayo2_ram_fix/README.md)

The Round-1 and Round-3 profiles are distinct workloads. A positive setup slack alone does not establish timing closure; see the included reports and verification boundaries. The previous hardware-reference implementation remains below.

---

# MAYO Hardware Reference Architecture

Synthesizable SystemVerilog building blocks for the architecture in Figure 1
of *Whipping the Multivariate-based MAYO Signature Scheme using Hardware
Platforms*.

## Implemented and tested

| Area | RTL | Verification |
|---|---|---|
| GF(16) arithmetic | `mayo_pkg.sv`, `mayo_gf16_alu.sv`, `mayo_emulsifier.sv` | Exhaustive field identities, ALU/MAC/BMAC, configurable emulsifier tail |
| Symmetric crypto | `aes128_encrypt.sv`, `aes128_ctr.sv`, `shake256_core.sv` | FIPS-197 AES-128, SP 800-38A CTR, FIPS-202 SHAKE-256 KATs |
| Algorithms 1--5 control | `mayo_scheduler.sv` | Parameter-derived public loop bounds, fixed 256-attempt envelope, fault diversion and terminal zeroization |
| Direct-memory ALU path | `mayo_bank_dma.sv` | Same-bank operand gathering, parallel ALU issue, scatter write-back |
| Transpose | `gf16_matrix_transpose_pipelined.sv` | Two-pass streaming transpose at `TAU` nibbles/cycle, including partial beats |
| Algorithm 2/4 solver | `gf16_sample_solution.sv` | Randomized solve, full-rank rejection, output residual check |
| Memory | `mayo_memory_wrapper.sv`, `mayo_memory_arbiter.sv` | Synchronous bank access, arbitration, unskippable all-bank scrub |
| Countermeasures | `gf16_mul_masked.sv` and duplicated AES state/key registers | First-order two-share multiplication primitive, AES transient-fault comparison, solver residual check, zeroization |
| Integrated shell | `mayo_figure1_core.sv` | Scheduler, ALUs, DMA, memory, AES-CTR, SHAKE-256 and scrub control |

The direct vector ALU ports remain as a debug/bring-up interface. While DMA is
active, it owns the ALU-side memory port and feeds the ALUs from the Memory
Wrapper; external vector inputs cannot affect the operation.

## Parameter-version warning

The attached paper describes the 2023 MAYO parameters (for example MAYO-1
`n=66, m=64, o=8, k=9`). The maintained MAYO-C KATs use revised parameters:

| Profile | n | m | o | k | reduction tail `{z3,z2,z1,z0}` |
|---|---:|---:|---:|---:|---:|
| Paper MAYO-1 | 66 | 64 | 8 | 9 | `0x8208` |
| Current MAYO-1 | 86 | 78 | 8 | 10 | `0x0118` |
| Current MAYO-2 | 81 | 64 | 17 | 4 | `0x8208` |
| Current MAYO-3 | 118 | 108 | 10 | 11 | `0x7108` |
| Current MAYO-5 | 154 | 142 | 12 | 12 | `0x1804` |

`mayo_params_pkg.sv` records both sets. The core defaults reproduce the paper;
an official-vector build must select the current `n/m/o/k/F_TAIL` values.

## Verification

```sh
make test
make lint
make benchmark
make official-reference
```

`make test` runs five self-checking RTL simulations. `make official-reference`
pins MAYO-C commit `fa1a5fb107bc174e8f615e8bbc9da2ea8c087825`, verifies the
four KAT-file SHA-256 digests, builds its portable reference configuration, and
runs all four official KAT suites plus four self-tests.

`make benchmark` runs the regression and cycle benchmarks, then writes a
Markdown, HTML, PDF, and raw CSV report under `reports/`. The report includes
measured engine cycles, `TAU` transpose comparisons, regression runtime and
memory, and clearly labeled 100 MHz latency/throughput projections.

## Complete paper-profile implementation

The `paper/` subtree contains a complete, synthesizable implementation of the
historical MAYO-1 profile plus a native SystemVerilog implementation of every
Round-1 profile. It covers compact key generation, detached signing,
verification, signed-message open, serialization, SHAKE-256, AES-128-CTR,
GF(16) matrix arithmetic, Gaussian solving, FPGA memories, and UART board
wrappers. Its end-to-end RTL regression exercises MAYO1; the all-profile model
regression exercises MAYO1/2/3/5 and checks corrupted-signature rejection.

```sh
make paper-check
```

The original modules under `rtl/` remain the parameterized Figure-1
architecture and performance-exploration implementation. The synthesizable
byte-streaming cores in `paper/rtl/` target MAYO1; `paper/model_sv/` freezes
the byte-level Round-1 format for every profile and checks it against frozen
reference vectors.

## Security boundary

The parameterized `mayo_figure1_core` remains an architectural shell whose
micro-operations can be driven independently. Use the `paper/` cores when a
byte-interoperable paper-profile KeyGen/Sign/Verify transaction is required.

Likewise, `gf16_mul_masked.sv` is a correct two-share ISW primitive, not proof
that the whole core is first-order masked. A deployment build must convert every
secret-dependent datapath and storage element to shares, supply fresh randomness
per nonlinear operation, constrain physical implementation for glitches, and
undergo TVLA/fault-injection evaluation. Do not use this reference for
security-sensitive deployment as-is.

The byte-interoperable cores under `paper/` reproduce the paper algorithm but
are also unhardened reference RTL: signing randomness is supplied externally,
secret-dependent datapaths are unmasked, and retained secret/intermediate state
is not comprehensively scrubbed. The UART wrapper is a laboratory transport,
not an authenticated HSM interface.
