`timescale 1ns/1ps

// Multiply an m-element GF(16) vector by z^exponent modulo
// f(z) = z^64 + 8*z^3 + 2*z^2 + 8.  This is the E_ij operation used by
// PAPER_2024 MAYO1.  One multiplication by z is performed per clock.
module mayo_emulsifier #(
  parameter int unsigned M = 64,
  parameter int unsigned EXP_W = 6
) (
  input  logic                 clk_i,
  input  logic                 rst_ni,
  input  logic                 start_i,
  input  logic [EXP_W-1:0]     exponent_i,
  input  logic [4*M-1:0]       vector_i,
  output logic [4*M-1:0]       vector_o,
  output logic                 busy_o,
  output logic                 done_o
);
  logic [4*M-1:0] state_q;
  logic [EXP_W-1:0] remaining_q;

  function automatic logic [3:0] gf_mul(
    input logic [3:0] a,
    input logic [3:0] b
  );
    logic [7:0] p;
    integer bit_i;
    begin
      p = '0;
      for (bit_i = 0; bit_i < 4; bit_i = bit_i + 1)
        if (b[bit_i]) p = p ^ ({4'b0, a} << bit_i);
      for (bit_i = 7; bit_i >= 4; bit_i = bit_i - 1)
        if (p[bit_i]) begin
          p[bit_i]   = 1'b0;
          p[bit_i-3] = p[bit_i-3] ^ 1'b1;
          p[bit_i-4] = p[bit_i-4] ^ 1'b1;
        end
      gf_mul = p[3:0];
    end
  endfunction

  function automatic logic [4*M-1:0] multiply_by_z(
    input logic [4*M-1:0] value
  );
    logic [4*M-1:0] shifted;
    logic [3:0] top;
    integer element_i;
    begin
      shifted = '0;
      top = value[4*(M-1) +: 4];
      for (element_i = 1; element_i < M; element_i = element_i + 1)
        shifted[4*element_i +: 4] = value[4*(element_i-1) +: 4];
      shifted[4*0 +: 4] = gf_mul(top, 4'h8);
      shifted[4*2 +: 4] = shifted[4*2 +: 4] ^ gf_mul(top, 4'h2);
      shifted[4*3 +: 4] = shifted[4*3 +: 4] ^ gf_mul(top, 4'h8);
      multiply_by_z = shifted;
    end
  endfunction

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      state_q     <= '0;
      remaining_q <= '0;
      vector_o    <= '0;
      busy_o      <= 1'b0;
      done_o      <= 1'b0;
    end else begin
      done_o <= 1'b0;
      if (start_i && !busy_o) begin
        state_q     <= vector_i;
        remaining_q <= exponent_i;
        if (exponent_i == '0) begin
          vector_o <= vector_i;
          done_o   <= 1'b1;
        end else begin
          busy_o <= 1'b1;
        end
      end else if (busy_o) begin
        state_q     <= multiply_by_z(state_q);
        remaining_q <= remaining_q - 1'b1;
        if (remaining_q == {{(EXP_W-1){1'b0}}, 1'b1}) begin
          vector_o <= multiply_by_z(state_q);
          busy_o   <= 1'b0;
          done_o   <= 1'b1;
        end
      end
    end
  end
endmodule
