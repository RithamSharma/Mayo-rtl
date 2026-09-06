`timescale 1ns/1ps
module mayo_emulsifier #(
  parameter integer M = 64,
  parameter integer EXP_W = 8,
  parameter logic [3:0] TAIL0 = 4'h8,
  parameter logic [3:0] TAIL1 = 4'h0,
  parameter logic [3:0] TAIL2 = 4'h2,
  parameter logic [3:0] TAIL3 = 4'h8
) (
  input  logic                 clk_i,
  input  logic                 rst_ni,
  input  logic                 zeroize_i,
  input  logic                 start_i,
  input  logic [EXP_W-1:0]     exponent_i,
  input  logic [M*4-1:0]       vector_i,
  output logic [M*4-1:0]       vector_o,
  output logic                 busy_o,
  output logic                 done_o
);
  import mayo_pkg::*;

  logic [M*4-1:0] state_q;
  logic [EXP_W-1:0] remaining_q;

  function automatic [M*4-1:0] emulsify_once(input logic [M*4-1:0] u);
    logic [M*4-1:0] v;
    logic [3:0] top;
    integer i;
    begin
      v = '0;
      top = u[(M-1)*4 +: 4];
      for (i = 1; i < M; i = i + 1)
        v[i*4 +: 4] = u[(i-1)*4 +: 4];

      // Reduction for f(z)=z^M+TAIL3*z^3+...+TAIL0.
      v[0*4 +: 4] = gf16_mul(TAIL0, top);
      if (M > 1) v[1*4 +: 4] = v[1*4 +: 4] ^ gf16_mul(TAIL1, top);
      if (M > 2) v[2*4 +: 4] = v[2*4 +: 4] ^ gf16_mul(TAIL2, top);
      if (M > 3) v[3*4 +: 4] = v[3*4 +: 4] ^ gf16_mul(TAIL3, top);
      emulsify_once = v;
    end
  endfunction

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      state_q     <= '0;
      vector_o    <= '0;
      remaining_q <= '0;
      busy_o      <= 1'b0;
      done_o      <= 1'b0;
    end else begin
      done_o <= 1'b0;
      if(zeroize_i) begin state_q<='0;vector_o<='0;remaining_q<='0;busy_o<=0;end
      else if (start_i && !busy_o) begin
        state_q     <= vector_i;
        remaining_q <= exponent_i;
        if (exponent_i == '0) begin
          vector_o <= vector_i;
          done_o   <= 1'b1;
          busy_o   <= 1'b0;
        end else begin
          busy_o <= 1'b1;
        end
      end else if (busy_o) begin
        state_q     <= emulsify_once(state_q);
        remaining_q <= remaining_q - 1'b1;
        if (remaining_q == {{(EXP_W-1){1'b0}}, 1'b1}) begin
          vector_o <= emulsify_once(state_q);
          busy_o   <= 1'b0;
          done_o   <= 1'b1;
        end
      end
    end
  end
endmodule
