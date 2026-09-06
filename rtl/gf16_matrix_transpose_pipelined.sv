`timescale 1ns/1ps
// Two-pass transpose for unpacked GF(16) matrices. TAU elements are accepted
// or produced per cycle; the final partial beat is marked with lane_valid.
module gf16_matrix_transpose_pipelined #(
  parameter integer ROWS=64, COLS=72, TAU=2,
  parameter integer COUNT_W=$clog2(ROWS*COLS+1)
) (
  input logic clk_i,rst_ni,start_i,
  input logic in_valid_i,
  output logic in_ready_o,
  input logic [TAU*4-1:0] in_data_i,
  input logic [TAU-1:0] in_lane_valid_i,
  output logic out_valid_o,
  input logic out_ready_i,
  output logic [TAU*4-1:0] out_data_o,
  output logic [TAU-1:0] out_lane_valid_o,
  output logic busy_o,done_o
);
  typedef enum logic [1:0] {T_IDLE,T_LOAD,T_STORE} tstate_e;
  tstate_e state_q;
  logic [3:0] matrix_q[0:ROWS*COLS-1];
  logic [COUNT_W-1:0] count_q;
  integer lane,idx,row,col,accepted;
  assign busy_o=state_q!=T_IDLE;
  assign in_ready_o=state_q==T_LOAD;
  assign out_valid_o=state_q==T_STORE;
  always @* begin
    out_data_o='0;out_lane_valid_o='0;
    for(lane=0;lane<TAU;lane=lane+1) begin
      idx=count_q+lane;
      if(idx<ROWS*COLS) begin
        row=idx%ROWS; col=idx/ROWS;
        out_data_o[lane*4 +:4]=matrix_q[row*COLS+col];
        out_lane_valid_o[lane]=1'b1;
      end
    end
  end
  always_ff @(posedge clk_i or negedge rst_ni) begin
    if(!rst_ni) begin state_q<=T_IDLE;count_q<=0;done_o<=0; end
    else begin
      done_o<=0;
      case(state_q)
        T_IDLE:if(start_i) begin count_q<=0;state_q<=T_LOAD;end
        T_LOAD:if(in_valid_i) begin
          accepted=0;
          for(lane=0;lane<TAU;lane=lane+1) if(in_lane_valid_i[lane] && count_q+accepted<ROWS*COLS) begin
            matrix_q[count_q+accepted]<=in_data_i[lane*4 +:4];accepted=accepted+1;
          end
          if(count_q+accepted>=ROWS*COLS) begin count_q<=0;state_q<=T_STORE;end
          else count_q<=count_q+accepted;
        end
        T_STORE:if(out_ready_i) begin
          if(count_q+TAU>=ROWS*COLS) begin state_q<=T_IDLE;count_q<=0;done_o<=1;end
          else count_q<=count_q+TAU;
        end
        default:state_q<=T_IDLE;
      endcase
    end
  end
endmodule
