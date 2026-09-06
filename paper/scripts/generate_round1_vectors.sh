#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
: "${ROUND1_REF_DIR:?set ROUND1_REF_DIR to the MAYO-C Round-1 source directory}"
mkdir -p build
cc -O3 -std=gnu99 -include time.h -DTARGET_X86 \
  -DENABLE_PARAMS_DYNAMIC -DMAYO_BUILD_TYPE_REF \
  -I"$ROUND1_REF_DIR/include" -I"$ROUND1_REF_DIR/src" \
  -I"$ROUND1_REF_DIR/src/common" -I"$ROUND1_REF_DIR/src/generic" \
  model_sv/ref_vectors_round1.c \
  "$ROUND1_REF_DIR/src/mayo.c" "$ROUND1_REF_DIR/src/params.c" \
  "$ROUND1_REF_DIR/src/bitsliced_arithmetic.c" \
  "$ROUND1_REF_DIR/src/common/aes128ctr.c" \
  "$ROUND1_REF_DIR/src/common/aes_c.c" \
  "$ROUND1_REF_DIR/src/common/fips202.c" \
  "$ROUND1_REF_DIR/src/common/mem.c" -o build/ref_vectors_round1
build/ref_vectors_round1
for source in build/round1_ref_*.bin; do
  xxd -p -c 1 "$source" > "vectors/$(basename "${source%.bin}").hex"
done
