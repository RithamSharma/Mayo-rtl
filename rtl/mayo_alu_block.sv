`timescale 1ns/1ps
module mayo_alu_block #(
  parameter integer K = 9,
  parameter integer M = 64,
  parameter integer EXP_W = 8,
  parameter logic [15:0] F_TAIL = 16'h8208
) (
  input  logic                   clk_i,
  input  logic                   rst_ni,
  input  logic                   zeroize_i,
  input  logic [K-1:0]           valid_i,
  input  logic [K*3-1:0]         op_i,
  input  logic [K-1:0]           clear_acc_i,
  input  logic [K*EXP_W-1:0]     exponent_i,
  input  logic [K*M*4-1:0]       a_i,
  input  logic [K*M*4-1:0]       b_i,
  output logic [K*M*4-1:0]       result_o,
  output logic [K-1:0]           result_valid_o,
  output logic [K-1:0]           busy_o
);
  genvar i;
  generate
    for (i = 0; i < K; i = i + 1) begin : g_alu
      mayo_gf16_alu #(.M(M), .EXP_W(EXP_W),.F_TAIL(F_TAIL)) u_alu (
        .clk_i, .rst_ni, .zeroize_i,
        .valid_i       (valid_i[i]),
        .op_i          (op_i[i*3 +: 3]),
        .clear_acc_i   (clear_acc_i[i]),
        .exponent_i    (exponent_i[i*EXP_W +: EXP_W]),
        .a_i           (a_i[i*M*4 +: M*4]),
        .b_i           (b_i[i*M*4 +: M*4]),
        .result_o      (result_o[i*M*4 +: M*4]),
        .result_valid_o(result_valid_o[i]),
        .busy_o        (busy_o[i])
      );
    end
  endgenerate
endmodule
