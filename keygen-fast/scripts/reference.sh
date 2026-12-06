#!/usr/bin/env bash
# Pin exact Round-1 upstream before compiling; never use a moving branch.
set -euo pipefail
cd "$(dirname "$0")/.."
ref="${MAYO_REF:-$PWD/build/MAYO-C}"
pin=3c9be9ea140b9c0352ed4bd7bb121493b5ff92f3
mkdir -p build reports
if [[ ! -d "$ref/.git" ]]; then git clone https://github.com/PQCMayo/MAYO-C.git "$ref"; fi
git -C "$ref" checkout --detach "$pin"
[[ "$(git -C "$ref" rev-parse HEAD)" == "$pin" ]]
gcc -O2 -std=gnu11 -DTARGET_AMD64 -DENABLE_PARAMS_DYNAMIC \
  -I"$ref/include" -I"$ref/src" -I"$ref/src/generic" -I"$ref/src/common" \
  verification/official_seed_driver.c "$ref"/src/{mayo,params,bitsliced_arithmetic}.c \
  "$ref"/src/common/{aes_c,aes128ctr,fips202,mem}.c -o build/official_seed
python verification/generate_vectors.py "$ref/KAT/PQCsignKAT_24_MAYO_1.rsp" build/official_seed | tee reports/reference_validation.log
