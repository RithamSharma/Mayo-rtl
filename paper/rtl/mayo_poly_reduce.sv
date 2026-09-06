`timescale 1ns/1ps

// Reduce coefficients modulo f(z)=z^64+8*z^3+2*z^2+8. For MAYO1, the
// unreduced whipped polynomial has 64+44 coefficients. One high coefficient
// is eliminated per cycle.
module mayo_poly_reduce #(
  parameter int unsigned M = 64,
  parameter int unsigned EXTRA = 44,
  parameter int unsigned INDEX_W = $clog2(M+EXTRA)
) (
  input  logic                     clk_i,
  input  logic                     rst_ni,
  input  logic                     start_i,
  input  logic [4*(M+EXTRA)-1:0]   polynomial_i,
  output logic [4*M-1:0]           reduced_o,
  output logic                     busy_o,
  output logic                     done_o
);
  logic [4*(M+EXTRA)-1:0] polynomial_q;
  logic [INDEX_W-1:0] degree_q;

  function automatic logic [3:0] gf_mul(
    input logic [3:0] a,
    input logic [3:0] b
  );
    logic [7:0] p;
    integer i;
    begin
      p=0;
      for(i=0;i<4;i=i+1) if(b[i]) p=p^({4'b0,a}<<i);
      for(i=7;i>=4;i=i-1) if(p[i]) begin
        p[i]=0; p[i-3]=p[i-3]^1'b1; p[i-4]=p[i-4]^1'b1;
      end
      gf_mul=p[3:0];
    end
  endfunction

  always_ff @(posedge clk_i or negedge rst_ni) begin : p_reduce
    logic [4*(M+EXTRA)-1:0] next_polynomial;
    logic [3:0] high;
    if (!rst_ni) begin
      polynomial_q <= '0;
      degree_q     <= '0;
      reduced_o    <= '0;
      busy_o       <= 1'b0;
      done_o       <= 1'b0;
    end else begin
      done_o <= 1'b0;
      if (start_i && !busy_o) begin
        polynomial_q <= polynomial_i;
        degree_q     <= M+EXTRA-1;
        busy_o       <= 1'b1;
      end else if (busy_o) begin
        next_polynomial = polynomial_q;
        high = polynomial_q[4*degree_q +: 4];
        next_polynomial[4*(degree_q-M+0) +: 4] =
          next_polynomial[4*(degree_q-M+0) +: 4] ^ gf_mul(high,4'h8);
        next_polynomial[4*(degree_q-M+2) +: 4] =
          next_polynomial[4*(degree_q-M+2) +: 4] ^ gf_mul(high,4'h2);
        next_polynomial[4*(degree_q-M+3) +: 4] =
          next_polynomial[4*(degree_q-M+3) +: 4] ^ gf_mul(high,4'h8);
        next_polynomial[4*degree_q +: 4] = 4'h0;
        polynomial_q <= next_polynomial;
        if (degree_q == M) begin
          reduced_o <= next_polynomial[4*M-1:0];
          busy_o    <= 1'b0;
          done_o    <= 1'b1;
        end else degree_q <= degree_q - 1'b1;
      end
    end
  end
endmodule
