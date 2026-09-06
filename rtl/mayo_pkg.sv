`timescale 1ns/1ps
package mayo_pkg;
  localparam logic [4:0] GF16_POLY = 5'b1_0011; // x^4 + x + 1

  typedef enum logic [2:0] {
    ALU_ADD       = 3'd0,
    ALU_MUL       = 3'd1,
    ALU_MAC       = 3'd2,
    ALU_BMAC      = 3'd3,
    ALU_EMULSIFY  = 3'd4
  } alu_op_e;

  typedef enum logic [2:0] {
    CMD_KEYGEN    = 3'd0,
    CMD_EXPAND_SK = 3'd1,
    CMD_SIGN      = 3'd2,
    CMD_EXPAND_PK = 3'd3,
    CMD_VERIFY    = 3'd4
  } mayo_cmd_e;

  typedef enum logic [3:0] {
    STAGE_IDLE      = 4'd0,
    STAGE_IO        = 4'd1,
    STAGE_AES       = 4'd2,
    STAGE_SHAKE     = 4'd3,
    STAGE_TRANSPOSE = 4'd4,
    STAGE_ENCODE    = 4'd5,
    STAGE_DECODE    = 4'd6,
    STAGE_ALU       = 4'd7,
    STAGE_SOLVE     = 4'd8,
    STAGE_COMPARE   = 4'd9,
    STAGE_ZEROIZE   = 4'd10,
    STAGE_RANDOM    = 4'd11
  } stage_e;
  localparam logic [3:0] STAGE_PRNG = STAGE_AES;
  localparam logic [3:0] STAGE_KECCAK = STAGE_SHAKE;

  typedef enum logic [5:0] {
    UOP_NOP, UOP_RANDOM_SEED, UOP_SHAKE_EXPAND_SK, UOP_AES_EXPAND_P,
    UOP_COMPUTE_P3, UOP_ENCODE_PK, UOP_COMPUTE_L, UOP_HASH_MESSAGE,
    UOP_HASH_SALT, UOP_HASH_TARGET, UOP_SAMPLE_VR, UOP_COMPUTE_M_VPV,
    UOP_COMPUTE_RHS_A, UOP_TRANSPOSE_A, UOP_SAMPLE_SOLUTION,
    UOP_COMPUTE_SIGNATURE, UOP_ENCODE_SIGNATURE, UOP_DECODE_SIGNATURE,
    UOP_EVAL_PUBLIC_MAP, UOP_COMPARE_TARGET, UOP_ZEROIZE
  } micro_op_e;

  function automatic logic [3:0] gf16_add(
    input logic [3:0] a,
    input logic [3:0] b
  );
    gf16_add = a ^ b;
  endfunction

  function automatic logic [3:0] gf16_mul(
    input logic [3:0] a,
    input logic [3:0] b
  );
    logic [7:0] product;
    integer i;
    begin
      product = 8'h00;
      for (i = 0; i < 4; i = i + 1)
        if (b[i]) product = product ^ ({4'b0, a} << i);

      // Reduce modulo x^4 + x + 1, from the highest term downward.
      for (i = 7; i >= 4; i = i - 1)
        if (product[i]) begin
          product[i]   = 1'b0;
          product[i-3] = product[i-3] ^ 1'b1;
          product[i-4] = product[i-4] ^ 1'b1;
        end
      gf16_mul = product[3:0];
    end
  endfunction

  function automatic logic [3:0] gf16_inv(input logic [3:0] a);
    logic [3:0] a2, a4, a8;
    begin
      a2 = gf16_mul(a,a);
      a4 = gf16_mul(a2,a2);
      a8 = gf16_mul(a4,a4);
      gf16_inv = gf16_mul(gf16_mul(a8,a4),a2);
    end
  endfunction
endpackage
