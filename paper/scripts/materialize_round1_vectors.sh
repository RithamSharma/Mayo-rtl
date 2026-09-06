#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
for source in vectors/round1_ref_*.hex; do
  target="${source%.hex}.bin"
  xxd -r -p "$source" "$target"
done
