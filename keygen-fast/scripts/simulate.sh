#!/usr/bin/env bash
# Build a fresh elaboration of a named geometric/cryptographic variant.
set -euo pipefail
cd "$(dirname "$0")/.."
name=${1:-fast}; lanes=${2:-64}; cols=${3:-8}; cores=${4:-2}
pipeline=${5:-1}; sharedkeys=${6:-1}; triangular=${7:-0}; cases=${8:-2}
fifo=${9:-4}; counters=${10:-1}; shared=${11:-1}; fused=${12:-1}; prefetch=${13:-0}
case "$lanes" in 1|2|4|8|16|32|64) ;; *) exit 2;; esac
case "$cols" in 1|2|4|8) ;; *) exit 2;; esac
case "$cores" in 1|2) ;; *) exit 2;; esac
for b in "$pipeline" "$sharedkeys" "$triangular" "$counters" "$shared" "$fused" "$prefetch"; do [[ "$b" =~ ^[01]$ ]] || exit 2; done
read -ra v <<< "${VERILATOR:-verilator}"
obj="${BUILD_ROOT:-$PWD/build}/$name"
mkdir -p "$obj" reports
"${v[@]}" --cc --exe --assert --top-module mayo_keygen_fast_top --Mdir "$obj" \
  -GLANES="$lanes" -GCOLS="$cols" -GAES_CORES="$cores" -GAES_PIPELINED="$pipeline" \
  -GSHARED_KEYS="$sharedkeys" -GTRIANGULAR="$triangular" -GFIFO_DEPTH="$fifo" \
  -GCOUNTERS="$counters" -GSHARED="$shared" -GFUSED="$fused" -GPREFETCH="$prefetch" \
  rtl/*.sv "$PWD/verification/keygen_tb.cpp" >"reports/build_$name.log" 2>&1
make -C "$obj" -f Vmayo_keygen_fast_top.mk -j"${JOBS:-2}" ${MAKE_EXTRA:-} >>"reports/build_$name.log" 2>&1
"$obj/Vmayo_keygen_fast_top" verification/vectors.txt "$cases" >"reports/$name.csv" 2>"reports/$name.log"
