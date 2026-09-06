package mayo_params_pkg;
  // Historical MAYO1 parameters used by the 2024 hardware paper.
  parameter int unsigned FIELD_BITS      = 4;
  parameter int unsigned FIELD_SIZE      = 16;
  parameter int unsigned N               = 66;
  parameter int unsigned M               = 64;
  parameter int unsigned O               = 8;
  parameter int unsigned K               = 9;
  parameter int unsigned V               = N - O;

  parameter int unsigned PACKED_W        = FIELD_BITS * M;
  parameter int unsigned SOLUTION_ELEMS  = K * O;
  parameter int unsigned AUGMENTED_ELEMS = SOLUTION_ELEMS + 1;
  parameter int unsigned AUGMENTED_W     = FIELD_BITS * AUGMENTED_ELEMS;
  parameter int unsigned SK_SEED_BYTES   = 24;
  parameter int unsigned PK_SEED_BYTES   = 16;
  parameter int unsigned SALT_BYTES      = 24;
  parameter int unsigned DIGEST_BYTES    = 32;
  parameter int unsigned O_BYTES         = 232;
  parameter int unsigned P1_BYTES        = 54752;
  parameter int unsigned P2_BYTES        = 14848;
  parameter int unsigned P3_BYTES        = 1152;
  parameter int unsigned CPK_BYTES       = 1168;
  parameter int unsigned SIGNATURE_BYTES = 321;
  parameter int unsigned WHIP_EXTRA      = K*(K+1)/2 - 1;
  parameter int unsigned AES_LANES       = PACKED_W / 128;
  parameter int unsigned VECTOR_ALUS     = K;
  parameter int unsigned MEMORY_BANKS    = K + 1;

  // Packed element i is always word[FIELD_BITS*i +: FIELD_BITS].
  function automatic logic [FIELD_BITS-1:0] packed_element(
      input logic [PACKED_W-1:0] word,
      input int unsigned index
  );
    packed_element = word[FIELD_BITS*index +: FIELD_BITS];
  endfunction
endpackage
