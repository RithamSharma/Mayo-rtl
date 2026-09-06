#!/usr/bin/env bash
set -euo pipefail

repo_dir=$(cd "$(dirname "$0")/.." && pwd)
output_dir="$repo_dir/build/vivado"
vivado_bin=${VIVADO_BIN:-}
part=${VIVADO_PART:-xc7k410tffg900-2}

if [[ -z "$vivado_bin" ]]; then
  for candidate in \
    /home/rithams/Vivado/*/Vivado/bin/vivado \
    /opt/Xilinx/Vivado/*/bin/vivado; do
    if [[ -x "$candidate" ]]; then
      vivado_bin=$candidate
    fi
  done
fi
if [[ -z "$vivado_bin" ]] && command -v vivado >/dev/null 2>&1; then
  vivado_bin=$(command -v vivado)
fi
if [[ -z "$vivado_bin" || ! -x "$vivado_bin" ]]; then
  printf 'Vivado executable not found. Set VIVADO_BIN=/path/to/vivado.\n' >&2
  exit 2
fi

mkdir -p "$output_dir"
"$vivado_bin" -mode batch -nolog -nojournal -notrace \
  -source "$repo_dir/scripts/vivado_benchmark.tcl" \
  -tclargs "$repo_dir" "$output_dir" "$part" \
  2>&1 | tee "$output_dir/vivado.log"

printf 'Vivado metrics: %s\n' "$output_dir/vivado_metrics.csv"
printf 'Timing report: %s\n' "$output_dir/timing_summary.rpt"
printf 'Utilization report: %s\n' "$output_dir/utilization_route.rpt"
printf 'Power report: %s\n' "$output_dir/power_vectorless.rpt"
