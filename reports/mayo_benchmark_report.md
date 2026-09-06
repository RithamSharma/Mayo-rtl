# MAYO Hardware Benchmark Report

Generated automatically on `2026-09-07T02:27:38+05:30` by `make benchmark`. This report measures the current SystemVerilog reference architecture using the paper MAYO-1 profile unless a row states otherwise.

## Executive Summary

The RTL regression completed successfully with **5 self-checking testbenches passing**. Cycle measurements below are deterministic RTL simulation results. They are not FPGA clock-frequency, area, power, or complete MAYO signature-throughput measurements.

## Environment

| Item | Value |
|---|---|
| Host | `ritham-omenlaptop15ek0xxx` |
| Operating system | `Linux 7.1.11-zen1-1-zen x86_64 GNU/Linux` |
| Simulator | `Icarus Verilog version 13.0 (stable) (v13_0-dirty)` |
| RTL source lines | 1370 |
| Complete regression wall time | 0.79 seconds |
| Regression peak resident memory | 10704 KiB |

## Functional Verification

| Check | Result | Evidence |
|---|---:|---|
| RTL self-checking testbenches | PASS | 5 of 5 emitted PASS |
| AES-128 | PASS | FIPS-197 known-answer vector |
| AES-128-CTR | PASS | NIST SP 800-38A vector |
| SHAKE-256 | PASS | FIPS-202 empty-message vector |
| GF16 ALU and masking primitive | PASS | Exhaustive arithmetic checks |
| DMA transpose solver and scrub | PASS | Self-checking RTL tests |

## Cycle Measurements

| Metric | Cycles | Estimated latency at 100 MHz | Estimated throughput at 100 MHz | Method |
|---|---:|---:|---:|---|
| AES-128 block latency | 11 | 0.11 us | 9090909.09 ops/s | Measured request-to-done latency |
| SHAKE-256 empty input 64-byte output | 90 | 0.90 us | 1111111.11 ops/s | Measured request-to-final-byte latency |
| KeyGen scheduler | 4866 | 48.66 us | 20550.76 ops/s | Measured with one-cycle accelerator acknowledgements |
| ExpandSK sched | 8064 | 80.64 us | 12400.79 ops/s | Measured with one-cycle accelerator acknowledgements |
| Sign scheduler | 9232 | 92.32 us | 10831.89 ops/s | Measured with one-cycle accelerator acknowledgements |
| ExpandPK sched | 4351 | 43.51 us | 22983.22 ops/s | Measured with one-cycle accelerator acknowledgements |
| Verify scheduler | 4400 | 44.00 us | 22727.27 ops/s | Measured with one-cycle accelerator acknowledgements |
| GF16 SampleSolution interface latency | 1 | 0.01 us | 100000000.00 ops/s | Combinational elimination plus output register |
| DMA conflict-free latency | 47 | 0.47 us | 2127659.57 ops/s | Architecture formula 5*K+2 for paper K=9 |
| Transpose 64x72 TAU=1 | 9217 | 92.17 us | 10849.52 ops/s | Measured load transpose and store |
| Transpose 64x72 TAU=2 | 4609 | 46.09 us | 21696.68 ops/s | Measured load transpose and store |
| Transpose 64x72 TAU=4 | 2305 | 23.05 us | 43383.95 ops/s | Measured load transpose and store |
| Transpose 64x72 TAU=8 | 1153 | 11.53 us | 86730.27 ops/s | Measured load transpose and store |

## Synthesis Metrics

| Metric | Result | Reason |
|---|---|---|
| Maximum clock frequency | Not measured | Requires a selected FPGA or ASIC technology and timing constraints |
| LUT and flip-flop usage | Not measured | Device-specific synthesis required |
| BRAM and DSP usage | Not measured | Device-specific memory mapping required |
| Dynamic power and energy | Not measured | Requires placed-and-routed activity-aware analysis |
| Full KeyGen Sign Verify throughput | Not measured | Encode decode data placement and automatic arithmetic execution remain externally acknowledged |

Once implementation frequency is available, use `latency = cycles / Fmax` and `throughput = Fmax / cycles`.

## Interpretation and Limitations

Scheduler rows use one-cycle acknowledgements and therefore represent ideal controller issue counts rather than complete cryptographic latency. The SampleSolution engine is currently combinational behind an output register, so its one-cycle interface latency does not describe its achievable clock period. The transpose comparison is directly useful: increasing TAU reduces cycle count while increasing parallel storage and routing.

The maintained official MAYO parameter sets differ from the 2023 paper parameters. Full comparison with published FPGA results requires selecting a target device, using matching parameters, completing the transaction-level datapath, and reporting post-route timing and utilization.

## Reproduction

```sh
cd /home/rithams/mayo_verilog_reference
make benchmark
```

Raw measurements are stored in `reports/mayo_benchmark_metrics.csv`; simulator logs are retained in `build/`.
