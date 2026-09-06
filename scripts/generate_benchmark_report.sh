#!/usr/bin/env bash
set -euo pipefail

repo_dir=$(cd "$(dirname "$0")/.." && pwd)
build_dir="$repo_dir/build"
report_dir="$repo_dir/reports"
raw_csv="$report_dir/mayo_benchmark_metrics.csv"
report_md="$report_dir/mayo_benchmark_report.md"
report_html="$report_dir/mayo_benchmark_report.html"
report_pdf="$report_dir/mayo_benchmark_report.pdf"
test_log="$build_dir/benchmark_test.log"
time_file="$build_dir/benchmark_test.time"

mkdir -p "$build_dir" "$report_dir"

/usr/bin/time -f '%e,%M' -o "$time_file" make -C "$repo_dir" test >"$test_log" 2>&1
printf 'metric,value,unit,method\n' >"$raw_csv"

rtl_files=(
  rtl/mayo_pkg.sv rtl/mayo_params_pkg.sv rtl/gf16_mul_masked.sv
  rtl/aes128_encrypt.sv rtl/aes128_ctr.sv rtl/shake256_core.sv
  rtl/mayo_bank_dma.sv rtl/gf16_sample_solution.sv
  rtl/gf16_matrix_transpose_pipelined.sv rtl/mayo_emulsifier.sv
  rtl/mayo_gf16_alu.sv rtl/mayo_alu_block.sv rtl/mayo_memory_wrapper.sv
  rtl/mayo_memory_arbiter.sv rtl/mayo_scheduler.sv
  rtl/gf16_matrix_transpose.sv rtl/mayo_figure1_core.sv
)

for tau in 1 2 4 8; do
  executable="$build_dir/tb_benchmark_tau${tau}.vvp"
  output="$build_dir/tb_benchmark_tau${tau}.log"
  sources=()
  for file in "${rtl_files[@]}"; do sources+=("$repo_dir/$file"); done
  iverilog -g2012 -Wall -s tb_benchmark -P "tb_benchmark.TAU=$tau" \
    -o "$executable" "${sources[@]}" "$repo_dir/tb/tb_benchmark.sv"
  vvp "$executable" >"$output"
  awk -F, '/^METRIC,/{gsub(/"/,"\047"); printf "\"%s\",%s,%s,\"%s\"\n",$2,$3,$4,$5}' \
    "$output" >>"$raw_csv"
done

IFS=, read -r test_seconds peak_kb <"$time_file"
test_passes=$(grep -c '^PASS ' "$test_log")
rtl_lines=$(wc -l "${sources[@]}" | tail -n1 | awk '{print $1}')
generated_at=$(date --iso-8601=seconds)
iverilog_version=$(iverilog -V 2>&1 | sed -n '1p')
host_name=$(uname -n)
kernel=$(uname -srmo)

{
  printf '# MAYO Hardware Benchmark Report\n\n'
  printf 'Generated automatically on `%s` by `make benchmark`. This report measures the current SystemVerilog reference architecture using the paper MAYO-1 profile unless a row states otherwise.\n\n' "$generated_at"
  printf '## Executive Summary\n\n'
  printf 'The RTL regression completed successfully with **%s self-checking testbenches passing**. Cycle measurements below are deterministic RTL simulation results. They are not FPGA clock-frequency, area, power, or complete MAYO signature-throughput measurements.\n\n' "$test_passes"
  printf '## Environment\n\n'
  printf '| Item | Value |\n|---|---|\n'
  printf '| Host | `%s` |\n' "$host_name"
  printf '| Operating system | `%s` |\n' "$kernel"
  printf '| Simulator | `%s` |\n' "$iverilog_version"
  printf '| RTL source lines | %s |\n' "$rtl_lines"
  printf '| Complete regression wall time | %s seconds |\n' "$test_seconds"
  printf '| Regression peak resident memory | %s KiB |\n\n' "$peak_kb"
  printf '## Functional Verification\n\n'
  printf '| Check | Result | Evidence |\n|---|---:|---|\n'
  printf '| RTL self-checking testbenches | PASS | %s of 5 emitted PASS |\n' "$test_passes"
  printf '| AES-128 | PASS | FIPS-197 known-answer vector |\n'
  printf '| AES-128-CTR | PASS | NIST SP 800-38A vector |\n'
  printf '| SHAKE-256 | PASS | FIPS-202 empty-message vector |\n'
  printf '| GF16 ALU and masking primitive | PASS | Exhaustive arithmetic checks |\n'
  printf '| DMA transpose solver and scrub | PASS | Self-checking RTL tests |\n\n'
  printf '## Cycle Measurements\n\n'
  printf '| Metric | Cycles | Estimated latency at 100 MHz | Estimated throughput at 100 MHz | Method |\n|---|---:|---:|---:|---|\n'
  tail -n +2 "$raw_csv" | while IFS=, read -r metric value unit method; do
    metric=${metric#\"};metric=${metric%\"};method=${method#\"};method=${method%\"}
    latency_us=$(awk -v cycles="$value" 'BEGIN{printf "%.2f us",cycles/100.0}')
    throughput=$(awk -v cycles="$value" 'BEGIN{printf "%.2f ops/s",100000000.0/cycles}')
    printf '| %s | %s | %s | %s | %s |\n' "$metric" "$value" "$latency_us" "$throughput" "$method"
  done
  printf '\n## Synthesis Metrics\n\n'
  printf '| Metric | Result | Reason |\n|---|---|---|\n'
  printf '| Maximum clock frequency | Not measured | Requires a selected FPGA or ASIC technology and timing constraints |\n'
  printf '| LUT and flip-flop usage | Not measured | Device-specific synthesis required |\n'
  printf '| BRAM and DSP usage | Not measured | Device-specific memory mapping required |\n'
  printf '| Dynamic power and energy | Not measured | Requires placed-and-routed activity-aware analysis |\n'
  printf '| Full KeyGen Sign Verify throughput | Not measured | Encode decode data placement and automatic arithmetic execution remain externally acknowledged |\n\n'
  printf 'Once implementation frequency is available, use `latency = cycles / Fmax` and `throughput = Fmax / cycles`.\n\n'
  printf '## Interpretation and Limitations\n\n'
  printf 'Scheduler rows use one-cycle acknowledgements and therefore represent ideal controller issue counts rather than complete cryptographic latency. The SampleSolution engine is currently combinational behind an output register, so its one-cycle interface latency does not describe its achievable clock period. The transpose comparison is directly useful: increasing TAU reduces cycle count while increasing parallel storage and routing.\n\n'
  printf 'The maintained official MAYO parameter sets differ from the 2023 paper parameters. Full comparison with published FPGA results requires selecting a target device, using matching parameters, completing the transaction-level datapath, and reporting post-route timing and utilization.\n\n'
  printf '## Reproduction\n\n```sh\ncd %s\nmake benchmark\n```\n\nRaw measurements are stored in `reports/mayo_benchmark_metrics.csv`; simulator logs are retained in `build/`.\n' "$repo_dir"
} >"$report_md"

pandoc --standalone --metadata pagetitle='MAYO Hardware Benchmark Report' \
  --css="$repo_dir/scripts/benchmark_report.css" "$report_md" -o "$report_html"
if command -v weasyprint >/dev/null 2>&1; then
  weasyprint "$report_html" "$report_pdf" >/dev/null
fi

printf 'Benchmark report: %s\nPDF report: %s\nRaw metrics: %s\n' "$report_md" "$report_pdf" "$raw_csv"
