`timescale 1ns/1ps
// Bank-aware gather/execute/scatter DMA. Descriptors name two memory operands
// and one destination per ALU. Reads are issued directly to the Memory Wrapper;
// at most one access per bank is emitted in a cycle. Same-bank requests are
// serialized deterministically, eliminating the exposed vector data path.
module mayo_bank_dma #(
  parameter integer K=9, M=64, BANKS=K+2, DEPTH=66,
  parameter integer WORD_W=M*4, ADDR_W=$clog2(DEPTH),
  parameter integer BANK_W=$clog2(BANKS), EXP_W=8
) (
  input logic clk_i, rst_ni, zeroize_i, start_i,
  input logic [K*BANK_W-1:0] src_a_bank_i, src_b_bank_i, dst_bank_i,
  input logic [K*ADDR_W-1:0] src_a_addr_i, src_b_addr_i, dst_addr_i,
  input logic [K*3-1:0] op_i,
  input logic [K-1:0] clear_acc_i,
  input logic [K*EXP_W-1:0] exponent_i,
  output logic busy_o, done_o, fault_o,
  output logic [BANKS-1:0] mem_en_o, mem_we_o,
  output logic [BANKS*ADDR_W-1:0] mem_addr_o,
  output logic [BANKS*WORD_W-1:0] mem_wdata_o,
  input logic [BANKS*WORD_W-1:0] mem_rdata_i,
  output logic [K-1:0] alu_valid_o,
  output logic [K*3-1:0] alu_op_o,
  output logic [K-1:0] alu_clear_acc_o,
  output logic [K*EXP_W-1:0] alu_exponent_o,
  output logic [K*WORD_W-1:0] alu_a_o, alu_b_o,
  input logic [K*WORD_W-1:0] alu_result_i,
  input logic [K-1:0] alu_result_valid_i
);
  typedef enum logic [2:0] {D_IDLE,D_READ_A,D_WAIT_A,D_READ_B,D_WAIT_B,D_EXEC,D_WRITE} dstate_e;
  dstate_e state_q;
  localparam integer ALU_IDX_W=(K<=1)?1:$clog2(K);
  localparam logic [ALU_IDX_W-1:0] LAST_ALU=K-1;
  localparam logic [BANK_W:0] BANKS_VALUE=BANKS;
  localparam logic [ADDR_W:0] DEPTH_VALUE=DEPTH;
  logic [ALU_IDX_W-1:0] alu_idx_q;
  logic [K*BANK_W-1:0] a_bank_q,b_bank_q,d_bank_q;
  logic [K*ADDR_W-1:0] a_addr_q,b_addr_q,d_addr_q;
  logic [K*3-1:0] op_q;
  logic [K-1:0] clear_q;
  logic [K*EXP_W-1:0] exp_q;
  logic [K*WORD_W-1:0] a_q,b_q,result_q;
  logic desc_invalid_w;
  integer di;

  assign busy_o=state_q!=D_IDLE;
  assign alu_op_o=op_q; assign alu_clear_acc_o=clear_q; assign alu_exponent_o=exp_q;
  assign alu_a_o=a_q; assign alu_b_o=b_q;

  always @* begin
    desc_invalid_w=1'b0;
    for(di=0;di<K;di=di+1)
      if({1'b0,src_a_bank_i[di*BANK_W +:BANK_W]}>=BANKS_VALUE ||
         {1'b0,src_b_bank_i[di*BANK_W +:BANK_W]}>=BANKS_VALUE ||
         {1'b0,dst_bank_i[di*BANK_W +:BANK_W]}>=BANKS_VALUE ||
         {1'b0,src_a_addr_i[di*ADDR_W +:ADDR_W]}>=DEPTH_VALUE ||
         {1'b0,src_b_addr_i[di*ADDR_W +:ADDR_W]}>=DEPTH_VALUE ||
         {1'b0,dst_addr_i[di*ADDR_W +:ADDR_W]}>=DEPTH_VALUE)
        desc_invalid_w=1'b1;
  end

  always @* begin
    mem_en_o='0; mem_we_o='0; mem_addr_o='0; mem_wdata_o='0; alu_valid_o='0;
    if(state_q==D_READ_A) begin
      mem_en_o[a_bank_q[alu_idx_q*BANK_W +:BANK_W]]=1'b1;
      mem_addr_o[a_bank_q[alu_idx_q*BANK_W +:BANK_W]*ADDR_W +:ADDR_W]=
        a_addr_q[alu_idx_q*ADDR_W +:ADDR_W];
    end else if(state_q==D_READ_B) begin
      mem_en_o[b_bank_q[alu_idx_q*BANK_W +:BANK_W]]=1'b1;
      mem_addr_o[b_bank_q[alu_idx_q*BANK_W +:BANK_W]*ADDR_W +:ADDR_W]=
        b_addr_q[alu_idx_q*ADDR_W +:ADDR_W];
    end else if(state_q==D_EXEC) alu_valid_o={K{1'b1}};
    else if(state_q==D_WRITE) begin
      mem_en_o[d_bank_q[alu_idx_q*BANK_W +:BANK_W]]=1'b1;
      mem_we_o[d_bank_q[alu_idx_q*BANK_W +:BANK_W]]=1'b1;
      mem_addr_o[d_bank_q[alu_idx_q*BANK_W +:BANK_W]*ADDR_W +:ADDR_W]=
        d_addr_q[alu_idx_q*ADDR_W +:ADDR_W];
      mem_wdata_o[d_bank_q[alu_idx_q*BANK_W +:BANK_W]*WORD_W +:WORD_W]=
        result_q[alu_idx_q*WORD_W +:WORD_W];
    end
  end

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if(!rst_ni) begin
      state_q<=D_IDLE; alu_idx_q<='0; done_o<=0; fault_o<=0;
      a_bank_q<='0;b_bank_q<='0;d_bank_q<='0;a_addr_q<='0;b_addr_q<='0;d_addr_q<='0;
      op_q<='0;clear_q<='0;exp_q<='0;a_q<='0;b_q<='0;result_q<='0;
    end else begin
      done_o<=0;
      if(zeroize_i) begin
        state_q<=D_IDLE;alu_idx_q<=0;fault_o<=0;a_q<='0;b_q<='0;result_q<='0;
        a_bank_q<='0;b_bank_q<='0;d_bank_q<='0;a_addr_q<='0;b_addr_q<='0;d_addr_q<='0;
        op_q<='0;clear_q<='0;exp_q<='0;
      end else case(state_q)
        D_IDLE: if(start_i && desc_invalid_w) begin fault_o<=1;done_o<=1; end
        else if(start_i) begin
          a_bank_q<=src_a_bank_i;b_bank_q<=src_b_bank_i;d_bank_q<=dst_bank_i;
          a_addr_q<=src_a_addr_i;b_addr_q<=src_b_addr_i;d_addr_q<=dst_addr_i;
          op_q<=op_i;clear_q<=clear_acc_i;exp_q<=exponent_i;
          alu_idx_q<=0;fault_o<=0;state_q<=D_READ_A;
        end
        D_READ_A: state_q<=D_WAIT_A;
        D_WAIT_A: begin
          a_q[alu_idx_q*WORD_W +:WORD_W]<=mem_rdata_i[a_bank_q[alu_idx_q*BANK_W +:BANK_W]*WORD_W +:WORD_W];
          state_q<=D_READ_B;
        end
        D_READ_B: state_q<=D_WAIT_B;
        D_WAIT_B: begin
          b_q[alu_idx_q*WORD_W +:WORD_W]<=mem_rdata_i[b_bank_q[alu_idx_q*BANK_W +:BANK_W]*WORD_W +:WORD_W];
          if(alu_idx_q==LAST_ALU) begin alu_idx_q<=0;state_q<=D_EXEC;end
          else begin alu_idx_q<=alu_idx_q+1'b1;state_q<=D_READ_A;end
        end
        D_EXEC: if(&alu_result_valid_i) begin result_q<=alu_result_i;alu_idx_q<=0;state_q<=D_WRITE; end
        D_WRITE: begin
          if(alu_idx_q==LAST_ALU) begin alu_idx_q<=0;state_q<=D_IDLE;done_o<=1;end
          else alu_idx_q<=alu_idx_q+1'b1;
        end
        default: state_q<=D_IDLE;
      endcase
    end
  end
endmodule
