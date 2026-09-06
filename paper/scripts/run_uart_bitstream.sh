#!/usr/bin/env bash
set -euo pipefail
operation="${1:-3}"
project_dir="$(cd "$(dirname "$0")/.." && pwd)"
vivado_bin="${VIVADO_BIN:-/home/rithams/Vivado/2026.1/Vivado/bin/vivado}"
"$vivado_bin" -mode batch -nojournal -source "$project_dir/scripts/vivado_uart_bitstream.tcl" -tclargs "$operation"
