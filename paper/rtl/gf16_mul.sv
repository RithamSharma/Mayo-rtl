`timescale 1ns/1ps

module gf16_mul (
    input  logic [3:0] a,
    input  logic [3:0] b,
    output logic [3:0] product
);
  // Multiply in GF(2^4), reducing with x^4 + x + 1 (binary 1_0011).
  function automatic logic [3:0] multiply(input logic [3:0] lhs,
                                           input logic [3:0] rhs);
    logic [3:0] multiplicand;
    logic [3:0] multiplier;
    logic [3:0] result;
    logic       carry;
    int unsigned round;
    begin
      multiplicand = lhs;
      multiplier   = rhs;
      result       = 4'h0;
      for (round = 0; round < 4; round++) begin
        if (multiplier[0]) begin
          result = result ^ multiplicand;
        end
        carry        = multiplicand[3];
        multiplicand = multiplicand << 1;
        if (carry) begin
          // The low four bits of the modulus are 4'b0011.
          multiplicand = multiplicand ^ 4'h3;
        end
        multiplier = multiplier >> 1;
      end
      multiply = result;
    end
  endfunction

  assign product = multiply(a, b);
endmodule
