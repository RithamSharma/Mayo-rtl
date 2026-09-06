`timescale 1ns/1ps

module gf16_inv (
    input  logic [3:0] a,
    output logic [3:0] inverse
);
  // The table is the multiplicative inverse map for x^4 + x + 1.
  // Zero maps to zero by explicit datapath convention; it is not a field inverse.
  always_comb begin
    case (a)
      4'h0: inverse = 4'h0;
      4'h1: inverse = 4'h1;
      4'h2: inverse = 4'h9;
      4'h3: inverse = 4'he;
      4'h4: inverse = 4'hd;
      4'h5: inverse = 4'hb;
      4'h6: inverse = 4'h7;
      4'h7: inverse = 4'h6;
      4'h8: inverse = 4'hf;
      4'h9: inverse = 4'h2;
      4'ha: inverse = 4'hc;
      4'hb: inverse = 4'h5;
      4'hc: inverse = 4'ha;
      4'hd: inverse = 4'h4;
      4'he: inverse = 4'h3;
      4'hf: inverse = 4'h8;
      default: inverse = 4'h0;
    endcase
  end
endmodule
