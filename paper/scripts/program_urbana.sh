#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
vivado_bin="${VIVADO_BIN:-/home/rithams/Vivado/2026.1/Vivado/bin/vivado}"
operation="${1:-verify}"

if [[ ! -x "$vivado_bin" ]]; then
  printf 'FAIL: Vivado executable not found at %s\n' "$vivado_bin" >&2
  exit 2
fi

"$vivado_bin" -mode batch -nojournal \
  -log "$project_dir/reports/uart_${operation}/program.log" \
  -source "$project_dir/scripts/vivado_program_urbana.tcl" \
  -tclargs "$operation"
