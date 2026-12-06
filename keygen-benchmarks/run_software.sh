#!/usr/bin/env bash
# Run from the benchmark package alongside git-archived sources/r[123].
# Runs sequentially for reproducible single-core timing; build parallel only.
set -uo pipefail
cd "$(dirname "$0")"
root=$PWD
mkdir -p results
CPU=${BENCH_CPU:-0}
RUNS=${RUNS:-1000}
REPS=${REPS:-3}
if [[ ${RESUME:-0} != 1 ]]; then
printf 'revision,build,repeat,set,n,m,o,k,pk_bytes,sk_bytes,sig_bytes,samples,min_ns,median_ns,p95_ns,max_ns,mean_ns,interop\n' >results/software.csv
printf 'revision,build,set,status\n' >results/kat_status.csv
printf 'revision,build,stage,status\n' >results/errors.csv
fi
for rev in ${REVISIONS:-r3 r1 r2}; do
 s="$root/sources/$rev"
 for mode in ${MODES:-ref_noaes opt_noaes opt_aes avx2_aes gfni_aes}; do
  [[ "$rev" != r3 && "$mode" == gfni_aes ]] && continue
  typ=${mode%_*}
  aes=ON; [[ "$mode" == *_noaes ]] && aes=OFF
  dyn=OFF; [[ "$typ" == ref ]] && dyn=ON
  b="$s/build_$mode"; mkdir -p "$b"
  log="$root/results/${rev}_${mode}_build.log"
  printf 'BUILD %s %s\n' "$rev" "$mode"
  if ! cmake -S "$s" -B "$b" -DMAYO_BUILD_TYPE="$typ" -DENABLE_AESNI="$aes" -DENABLE_PARAMS_DYNAMIC="$dyn" -DENABLE_STRICT=OFF -DCMAKE_BUILD_TYPE=Release >"$log" 2>&1; then
    echo "$rev,$mode,configure,FAIL" >>results/errors.csv; continue
  fi
  targets=()
  if [[ "$dyn" == ON ]]; then targets+=(mayo_test_kat mayo)
  else for i in 1 2 3 5; do targets+=(mayo_test_kat_MAYO_$i mayo_$i); done; fi
  if ! cmake --build "$b" -j ${JOBS:-6} --target "${targets[@]}" >>"$log" 2>&1; then
    echo "$rev,$mode,build,FAIL" >>results/errors.csv; continue
  fi
  for i in 1 2 3 5; do
    if [[ "$dyn" == ON ]]; then
      target=mayo_test_kat; lib=libmayo.a; def=-DENABLE_PARAMS_DYNAMIC
    else target=mayo_test_kat_MAYO_$i; lib=libmayo_$i.a; def=-DMAYO_VARIANT=MAYO_$i
    fi
    if [[ ${RESUME:-0} == 1 ]] && [[ $(grep -c "^$rev,$mode,[0-9]*,$i," results/software.csv) -ge "$REPS" ]]; then continue; fi
    katarg=MAYO-$i; [[ "$rev" == r1 ]] && katarg=MAYO_$i
    revdef=(); [[ "$rev" == r1 ]] && revdef=(-DBENCH_ROUND1)
    if (cd "$b/test" && taskset -c "$CPU" "./$target" "$katarg") >"results/${rev}_${mode}_mayo${i}_kat.log" 2>&1; then
      # Require explicit success message; some older drivers silently accept invalid names.
      if grep -qi 'Known Answer Tests PASSED' "results/${rev}_${mode}_mayo${i}_kat.log"; then echo "$rev,$mode,$i,PASS" >>results/kat_status.csv; else echo "$rev,$mode,$i,NO_PASS_MARKER" >>results/kat_status.csv; continue; fi
    else echo "$rev,$mode,$i,FAIL" >>results/kat_status.csv; continue; fi
    exe="$b/keygen_$i"
    if ! gcc -O3 -std=gnu11 -march=native -DTARGET_AMD64 -DTARGET_OS_UNIX -DMAYO_BUILD_TYPE_${typ^^} "$def" "${revdef[@]}" -I"$s/include" "$root/keygen_bench.c" "$b/src/$lib" "$b/src/libmayo_common_sys.a" -o "$exe" >>"$log" 2>&1; then
      echo "$rev,$mode,driver_$i,FAIL" >>results/errors.csv; continue
    fi
    for ((r=1;r<=REPS;r++)); do
      if line=$(taskset -c "$CPU" "$exe" "$i" "$RUNS"); then
        printf '%s,%s,%d,%s\n' "$rev" "$mode" "$r" "$line" >>results/software.csv
      else echo "$rev,$mode,measure_${i}_$r,FAIL" >>results/errors.csv; fi
    done
    printf 'DONE %s %s MAYO-%s\n' "$rev" "$mode" "$i"
  done
 done
done
