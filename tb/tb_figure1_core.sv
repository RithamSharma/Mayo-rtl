`timescale 1ns/1ps

module tb_figure1_core;
  import mayo_pkg::*;
  localparam integer K=2, M=4, N=8, BANKS=K+2, WORD_W=M*4, ADDR_W=$clog2(N);

  logic clk=0, rst_n=0;
  logic cmd_valid, stage_done, cmd_busy, cmd_done, stage_valid;
  logic [2:0] cmd;
  logic [3:0] stage, stage_index;
  logic [K-1:0] alu_valid, alu_clear, alu_result_valid, alu_busy;
  logic [K*3-1:0] alu_op;
  logic [K*8-1:0] alu_exp;
  logic [K*WORD_W-1:0] alu_a, alu_b, alu_result;
  logic [BANKS-1:0] alu_en, alu_we, aux_en, aux_we, alu_grant, aux_grant, collision;
  logic [BANKS*ADDR_W-1:0] alu_addr, aux_addr;
  logic [BANKS*WORD_W-1:0] alu_wdata, aux_wdata, mem_rdata;
  integer idx, stage_acks;
  logic saw_solve, saw_transpose, saw_zeroize;

  always #5 clk=~clk;

  mayo_figure1_core #(.K(K),.M(M),.N(N),.O(2),.BANKS(BANKS)) dut (
    .clk_i(clk),.rst_ni(rst_n),
    .cmd_valid_i(cmd_valid),.cmd_i(cmd),.stage_done_i(stage_done),.stage_fail_i(1'b0),.fault_i(1'b0),
    .cmd_busy_o(cmd_busy),.cmd_done_o(cmd_done),.stage_valid_o(stage_valid),
    .stage_o(stage),.stage_index_o(stage_index),
    .alu_valid_i(alu_valid),.alu_op_i(alu_op),.alu_clear_acc_i(alu_clear),
    .alu_exponent_i(alu_exp),.alu_a_i(alu_a),.alu_b_i(alu_b),
    .alu_result_o(alu_result),.alu_result_valid_o(alu_result_valid),.alu_busy_o(alu_busy),
    .alu_mem_en_i(alu_en),.alu_mem_we_i(alu_we),.alu_mem_addr_i(alu_addr),
    .alu_mem_wdata_i(alu_wdata),.alu_mem_grant_o(alu_grant),
    .aux_mem_en_i(aux_en),.aux_mem_we_i(aux_we),.aux_mem_addr_i(aux_addr),
    .aux_mem_wdata_i(aux_wdata),.aux_mem_grant_o(aux_grant),
    .mem_rdata_o(mem_rdata),.mem_collision_o(collision),
    .dma_start_i(1'b0),.dma_src_a_bank_i('0),.dma_src_b_bank_i('0),.dma_dst_bank_i('0),
    .dma_src_a_addr_i('0),.dma_src_b_addr_i('0),.dma_dst_addr_i('0),.dma_op_i('0),
    .dma_clear_acc_i('0),.dma_exponent_i('0),
    .aes_init_i(1'b0),.aes_key_i('0),.aes_counter_i('0),.aes_next_i(1'b0),
    .shake_start_i(1'b0),.shake_out_len_i('0),.shake_in_valid_i(1'b0),
    .shake_in_byte_i('0),.shake_finalize_i(1'b0),.shake_out_ready_i(1'b0)
  );

  task automatic stage_ack(input logic [3:0] expected_stage);
    begin
      if (!stage_valid || stage !== expected_stage)
        $fatal(1, "stage mismatch: got %0d expected %0d", stage, expected_stage);
      @(negedge clk); stage_done=1;
      @(negedge clk); stage_done=0;
    end
  endtask

  initial begin
    cmd_valid=0; stage_done=0; cmd=0;
    alu_valid=0; alu_op=0; alu_clear=0; alu_exp=0; alu_a=0; alu_b=0;
    alu_en=0; alu_we=0; alu_addr=0; alu_wdata=0;
    aux_en=0; aux_we=0; aux_addr=0; aux_wdata=0;
    repeat(2) @(negedge clk); rst_n=1;

    // Auxiliary write to bank 0, address 3, followed by a synchronous read.
    @(negedge clk);
    aux_en[0]=1; aux_we[0]=1;
    aux_addr[0*ADDR_W +: ADDR_W]=3;
    aux_wdata[0*WORD_W +: WORD_W]=16'hcafe;
    @(negedge clk); aux_en=0; aux_we=0;
    @(negedge clk); aux_en[0]=1; aux_addr[0*ADDR_W +: ADDR_W]=3;
    @(negedge clk); aux_en=0;
    if (mem_rdata[0*WORD_W +: WORD_W] !== 16'hcafe) $fatal(1, "memory readback failed");

    // Same-bank collision: ALU client wins deterministically.
    @(negedge clk);
    alu_en[1]=1; alu_we[1]=1; aux_en[1]=1; aux_we[1]=1;
    alu_addr[1*ADDR_W +: ADDR_W]=2; aux_addr[1*ADDR_W +: ADDR_W]=2;
    alu_wdata[1*WORD_W +: WORD_W]=16'h1234;
    aux_wdata[1*WORD_W +: WORD_W]=16'hdead;
    #1;
    if (!collision[1] || !alu_grant[1] || aux_grant[1]) $fatal(1, "arbiter priority failed");
    @(negedge clk); alu_en=0; alu_we=0; aux_en=0; aux_we=0;
    @(negedge clk); aux_en[1]=1; aux_addr[1*ADDR_W +: ADDR_W]=2;
    @(negedge clk); aux_en=0;
    if (mem_rdata[1*WORD_W +: WORD_W] !== 16'h1234) $fatal(1, "collision write priority failed");

    // Scheduler sequence for SIGN.
    @(negedge clk); cmd=CMD_SIGN; cmd_valid=1;
    @(negedge clk); cmd_valid=0;
    stage_acks=0;saw_solve=0;saw_transpose=0;saw_zeroize=0;
    while(cmd_busy) begin
      if(!stage_valid || stage==STAGE_IDLE)$fatal(1,"invalid microcode issue");
      if(stage==STAGE_SOLVE)saw_solve=1;
      if(stage==STAGE_TRANSPOSE)saw_transpose=1;
      if(stage==STAGE_ZEROIZE)saw_zeroize=1;
      @(negedge clk);stage_done=1;
      @(negedge clk);stage_done=0;stage_acks=stage_acks+1;
      if(stage_acks>1000)$fatal(1,"scheduler failed to terminate");
    end
    if(!saw_solve||!saw_transpose||!saw_zeroize)$fatal(1,"SIGN microcode omitted required stage");
    if (!cmd_done) $fatal(1, "scheduler did not complete SIGN");

    // Terminal microcode must scrub prior secret/intermediate memory writes.
    @(negedge clk);aux_en[0]=1;aux_addr[0*ADDR_W+:ADDR_W]=3;
    @(negedge clk);aux_en=0;
    if(mem_rdata[0*WORD_W+:WORD_W]!==0)$fatal(1,"terminal memory scrub failed");

    // Both ALUs execute a vector addition concurrently.
    alu_a[0*WORD_W +: WORD_W]=16'h1234; alu_b[0*WORD_W +: WORD_W]=16'hffff;
    alu_a[1*WORD_W +: WORD_W]=16'h5678; alu_b[1*WORD_W +: WORD_W]=16'h1111;
    alu_op[0*3 +: 3]=ALU_ADD; alu_op[1*3 +: 3]=ALU_ADD;
    @(negedge clk); alu_valid=2'b11;
    @(negedge clk); alu_valid=0;
    if (alu_result !== {16'h4769,16'hedcb}) $fatal(1, "parallel ALU block failed: %h",alu_result);

    $display("PASS tb_figure1_core");
    $finish;
  end
endmodule
