`timescale 1ns/1ps
// Microcoded Algorithms 1--5 sequencer. Each operation is held until its
// fixed-latency engine acknowledges it. Loop indices and bounds are public.
module mayo_scheduler #(
  parameter integer N=66, M=64, O=8, K=9, MAX_ATTEMPTS=256
) (
  input logic clk_i, rst_ni, cmd_valid_i,
  input logic [2:0] cmd_i,
  input logic stage_done_i, stage_fail_i, fault_i,
  output logic busy_o, done_o, failed_o, stage_valid_o,
  output logic [3:0] stage_o, stage_index_o,
  output logic [5:0] micro_op_o,
  output logic [31:0] iteration_o, cycle_o
);
  import mayo_pkg::*;
  localparam integer V=N-O;
  localparam integer AES_BLOCKS=((V*(V+1)/2+V*O)*M*4+127)/128;
  logic [2:0] cmd_q;
  logic [3:0] pc_q;
  logic [31:0] iter_q, attempt_q, cycles_q, repeat_w;
  logic [3:0] stage_w;
  logic [5:0] op_w;
  logic last_pc_w;

  always @* begin
    stage_w=STAGE_IDLE; op_w=UOP_NOP; repeat_w=1; last_pc_w=1'b0;
    case(cmd_q)
      CMD_KEYGEN: case(pc_q)
        0: begin stage_w=STAGE_RANDOM; op_w=UOP_RANDOM_SEED; end
        1: begin stage_w=STAGE_SHAKE; op_w=UOP_SHAKE_EXPAND_SK; end
        2: begin stage_w=STAGE_AES; op_w=UOP_AES_EXPAND_P; repeat_w=AES_BLOCKS; end
        3: begin stage_w=STAGE_ALU; op_w=UOP_COMPUTE_P3; repeat_w=M*O; end
        4: begin stage_w=STAGE_ENCODE; op_w=UOP_ENCODE_PK; end
        default: begin stage_w=STAGE_ZEROIZE; op_w=UOP_ZEROIZE; last_pc_w=1'b1; end
      endcase
      CMD_EXPAND_SK: case(pc_q)
        0: begin stage_w=STAGE_SHAKE; op_w=UOP_SHAKE_EXPAND_SK; end
        1: begin stage_w=STAGE_AES; op_w=UOP_AES_EXPAND_P; repeat_w=AES_BLOCKS; end
        2: begin stage_w=STAGE_ALU; op_w=UOP_COMPUTE_L; repeat_w=M*V; end
        default: begin stage_w=STAGE_ZEROIZE; op_w=UOP_ZEROIZE; last_pc_w=1'b1; end
      endcase
      CMD_SIGN: case(pc_q)
        0: begin stage_w=STAGE_SHAKE; op_w=UOP_SHAKE_EXPAND_SK; end
        1: begin stage_w=STAGE_AES; op_w=UOP_AES_EXPAND_P; repeat_w=AES_BLOCKS; end
        2: begin stage_w=STAGE_ALU; op_w=UOP_COMPUTE_L; repeat_w=M*V; end
        3: begin stage_w=STAGE_SHAKE; op_w=UOP_HASH_MESSAGE; end
        4: begin stage_w=STAGE_SHAKE; op_w=UOP_HASH_SALT; end
        5: begin stage_w=STAGE_SHAKE; op_w=UOP_HASH_TARGET; end
        6: begin stage_w=STAGE_SHAKE; op_w=UOP_SAMPLE_VR; end
        7: begin stage_w=STAGE_ALU; op_w=UOP_COMPUTE_M_VPV; repeat_w=K*V; end
        8: begin stage_w=STAGE_ALU; op_w=UOP_COMPUTE_RHS_A; repeat_w=K*(K+1)/2; end
        9: begin stage_w=STAGE_TRANSPOSE; op_w=UOP_TRANSPOSE_A; end
        10: begin stage_w=STAGE_SOLVE; op_w=UOP_SAMPLE_SOLUTION; end
        11: begin stage_w=STAGE_ALU; op_w=UOP_COMPUTE_SIGNATURE; repeat_w=K*N; end
        12: begin stage_w=STAGE_ENCODE; op_w=UOP_ENCODE_SIGNATURE; end
        default: begin stage_w=STAGE_ZEROIZE; op_w=UOP_ZEROIZE; last_pc_w=1'b1; end
      endcase
      CMD_EXPAND_PK: case(pc_q)
        0: begin stage_w=STAGE_AES; op_w=UOP_AES_EXPAND_P; repeat_w=AES_BLOCKS; end
        default: begin stage_w=STAGE_ZEROIZE; op_w=UOP_ZEROIZE; last_pc_w=1'b1; end
      endcase
      CMD_VERIFY: case(pc_q)
        0: begin stage_w=STAGE_DECODE; op_w=UOP_DECODE_SIGNATURE; end
        1: begin stage_w=STAGE_AES; op_w=UOP_AES_EXPAND_P; repeat_w=AES_BLOCKS; end
        2: begin stage_w=STAGE_SHAKE; op_w=UOP_HASH_MESSAGE; end
        3: begin stage_w=STAGE_SHAKE; op_w=UOP_HASH_TARGET; end
        4: begin stage_w=STAGE_ALU; op_w=UOP_EVAL_PUBLIC_MAP; repeat_w=K*(K+1)/2; end
        5: begin stage_w=STAGE_COMPARE; op_w=UOP_COMPARE_TARGET; end
        default: begin stage_w=STAGE_ZEROIZE; op_w=UOP_ZEROIZE; last_pc_w=1'b1; end
      endcase
      default: begin stage_w=STAGE_ZEROIZE; op_w=UOP_ZEROIZE; last_pc_w=1'b1; end
    endcase
  end

  assign stage_o=busy_o ? stage_w : STAGE_IDLE;
  assign micro_op_o=busy_o ? op_w : UOP_NOP;
  assign stage_index_o=pc_q;
  assign iteration_o=(cmd_q==CMD_SIGN && pc_q>=6 && pc_q<=10) ? attempt_q : iter_q;
  assign cycle_o=cycles_q;
  assign stage_valid_o=busy_o;

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if(!rst_ni) begin
      cmd_q<='0; pc_q<='0; iter_q<='0; attempt_q<='0; cycles_q<='0;
      busy_o<=0; done_o<=0; failed_o<=0;
    end else begin
      done_o<=0;
      if(cmd_valid_i && !busy_o) begin
        cmd_q<=cmd_i; pc_q<=0; iter_q<=0; attempt_q<=0; cycles_q<=0;
        busy_o<=1; failed_o<=0;
      end else if(busy_o) begin
        cycles_q<=cycles_q+1'b1;
        if(fault_i) begin
          failed_o<=1; iter_q<=0;
          case(cmd_q)
            CMD_KEYGEN:pc_q<=5; CMD_EXPAND_SK:pc_q<=3; CMD_SIGN:pc_q<=13;
            CMD_EXPAND_PK:pc_q<=1; default:pc_q<=6;
          endcase
        end else if(stage_done_i) begin
          if(iter_q+1<repeat_w) iter_q<=iter_q+1'b1;
          else begin
            iter_q<=0;
            if(cmd_q==CMD_SIGN && pc_q==10 && stage_fail_i===1'b1) begin
              if(attempt_q+1<MAX_ATTEMPTS) begin attempt_q<=attempt_q+1'b1; pc_q<=6; end
              else begin failed_o<=1; pc_q<=13; end
            end else if(last_pc_w) begin busy_o<=0; done_o<=1; pc_q<=0; end
            else pc_q<=pc_q+1'b1;
          end
        end
      end
    end
  end
endmodule
