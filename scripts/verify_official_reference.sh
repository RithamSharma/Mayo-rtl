#!/usr/bin/env bash
set -euo pipefail

readonly MAYO_COMMIT=fa1a5fb107bc174e8f615e8bbc9da2ea8c087825
readonly MAYO_URL=https://github.com/PQCMayo/MAYO-C.git
reference_dir=$(mktemp -d /tmp/mayo-official-kat.XXXXXX)
cleanup() { rm -rf -- "$reference_dir"; }
trap cleanup EXIT

git clone --quiet --filter=blob:none "$MAYO_URL" "$reference_dir"
git -C "$reference_dir" checkout --quiet --detach "$MAYO_COMMIT"

sha256sum -c <<EOF
4e56d600d7c0027952dd40725cb9ff05c0b5b10550dcdd72b17ce904f70e86de  $reference_dir/KAT/PQCsignKAT_24_MAYO_1.rsp
a68435c4f30e4b0ed64ce8c82eb1d732fbad91399accf3416409542e57bdc966  $reference_dir/KAT/PQCsignKAT_24_MAYO_2.rsp
6727eb49619fd83f22882b767622e2328e1f6b45fc34fcf320d9a5105a70f06d  $reference_dir/KAT/PQCsignKAT_32_MAYO_3.rsp
828e5c3e0632f03a2a3d25fe552a29b0a1372b7e7327d4a56ed0bb24696930ac  $reference_dir/KAT/PQCsignKAT_40_MAYO_5.rsp
EOF

cmake -S "$reference_dir" -B "$reference_dir/build" \
  -DMAYO_BUILD_TYPE=ref -DENABLE_AESNI=OFF -DENABLE_TESTS=ON
cmake --build "$reference_dir/build" -j2
ctest --test-dir "$reference_dir/build" --output-on-failure
