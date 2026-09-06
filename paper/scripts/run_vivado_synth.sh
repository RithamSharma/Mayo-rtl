#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
vivado_bin="${VIVADO_BIN:-/home/rithams/Vivado/2026.1/Vivado/bin/vivado}"

if [[ ! -x "$vivado_bin" ]]; then
  printf 'FAIL: Vivado executable not found at %s\n' "$vivado_bin" >&2
  printf '%s\n' 'Set VIVADO_BIN to the full Vivado executable path.' >&2
  exit 2
fi

mkdir -p "$project_dir/reports/vivado"
"$vivado_bin" -mode batch -nojournal \
  -log "$project_dir/reports/vivado/vivado.log" \
  -source "$project_dir/scripts/vivado_synth.tcl"

