`timescale 1ns/1ps
module mayo_gf16_alu #(
  parameter integer M = 64,
  parameter integer EXP_W = 8,
  parameter logic [15:0] F_TAIL = 16'h8208
) (
  input  logic                 clk_i,
  input  logic                 rst_ni,
  input  logic                 zeroize_i,
  input  logic                 valid_i,
  input  logic [2:0]           op_i,
  input  logic                 clear_acc_i,
  input  logic [EXP_W-1:0]     exponent_i,
  input  logic [M*4-1:0]       a_i,
  input  logic [M*4-1:0]       b_i,
  output logic [M*4-1:0]       result_o,
  output logic                 result_valid_o,
  output logic                 busy_o
);
  import mayo_pkg::*;

  logic [M*4-1:0] add_w, mul_w, acc_q, result_q;
  logic [M*4-1:0] emul_result;
  logic emul_start, emul_busy, emul_done;
  integer lane;

  always @* begin
    add_w = '0;
    mul_w = '0;
    for (lane = 0; lane < M; lane = lane + 1) begin
      add_w[lane*4 +: 4] = gf16_add(a_i[lane*4 +: 4], b_i[lane*4 +: 4]);
      mul_w[lane*4 +: 4] = gf16_mul(a_i[lane*4 +: 4], b_i[lane*4 +: 4]);
    end
  end

  assign emul_start = valid_i && (op_i == ALU_EMULSIFY) && !emul_busy;
  assign busy_o = emul_busy;
  assign result_o = result_q;

  mayo_emulsifier #(.M(M), .EXP_W(EXP_W),
    .TAIL0(F_TAIL[3:0]),.TAIL1(F_TAIL[7:4]),
    .TAIL2(F_TAIL[11:8]),.TAIL3(F_TAIL[15:12])) u_emulsifier (
    .clk_i, .rst_ni, .zeroize_i,
    .start_i    (emul_start),
    .exponent_i,
    .vector_i   (a_i),
    .vector_o   (emul_result),
    .busy_o     (emul_busy),
    .done_o     (emul_done)
  );

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      acc_q          <= '0;
      result_q       <= '0;
      result_valid_o <= 1'b0;
    end else begin
      result_valid_o <= 1'b0;
      if(zeroize_i) begin acc_q<='0;result_q<='0;end
      else if (emul_done) begin
        result_q       <= emul_result;
        result_valid_o <= 1'b1;
      end else if (valid_i && !emul_busy && (op_i != ALU_EMULSIFY)) begin
        case (op_i)
          ALU_ADD: begin
            result_q       <= add_w;
            result_valid_o <= 1'b1;
          end
          ALU_MUL: begin
            result_q       <= mul_w;
            result_valid_o <= 1'b1;
          end
          ALU_MAC, ALU_BMAC: begin
            if (clear_acc_i) begin
              acc_q    <= mul_w;
              result_q <= mul_w;
            end else begin
              acc_q    <= acc_q ^ mul_w;
              result_q <= acc_q ^ mul_w;
            end
            result_valid_o <= 1'b1;
          end
          default: begin
            result_q       <= '0;
            result_valid_o <= 1'b1;
          end
        endcase
      end
    end
  end
endmodule
