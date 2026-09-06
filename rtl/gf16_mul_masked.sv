`timescale 1ns/1ps
// Two-share first-order ISW GF(16) multiplier. A fresh independent random
// nibble is mandatory for every multiplication. Physical synthesis still
// requires glitch-aware placement/routing and leakage validation.
module gf16_mul_masked (
  input logic [3:0] a0_i,a1_i,b0_i,b1_i,random_i,
  output logic [3:0] c0_o,c1_o
);
  import mayo_pkg::*;
  always @* begin
    c0_o=gf16_mul(a0_i,b0_i)^random_i;
    c1_o=gf16_mul(a1_i,b1_i)^gf16_mul(a0_i,b1_i)^
         gf16_mul(a1_i,b0_i)^random_i;
  end
endmodule
