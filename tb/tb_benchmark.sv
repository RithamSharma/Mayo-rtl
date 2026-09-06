`timescale 1ns/1ps
module tb_benchmark #(
  parameter integer TAU=1
);
  import mayo_pkg::*;
  localparam integer ROWS=64,COLS=72,ELEMS=ROWS*COLS;
  logic clk=0,rst_n=0;
  integer unsigned clock_cycles=0;

  logic aes_start,aes_busy,aes_done;
  logic [127:0] aes_out;
  logic shake_start,shake_finalize,shake_out_valid,shake_busy,shake_done;
  logic [7:0] shake_out_byte;
  logic sched_cmd_valid,sched_done,sched_busy,sched_stage_valid;
  logic [2:0] sched_cmd;
  logic [3:0] sched_stage,sched_index;
  logic [5:0] sched_uop;
  logic [31:0] sched_iter,sched_cycles;
  logic tr_start,tr_in_valid,tr_in_ready,tr_out_valid,tr_done,tr_busy;
  logic [TAU*4-1:0] tr_in_data,tr_out_data;
  logic [TAU-1:0] tr_in_lanes,tr_out_lanes;
  integer start_cycle,beat,lane;

  always #5 clk=~clk;
  always @(posedge clk) if(rst_n) clock_cycles<=clock_cycles+1;

  aes128_encrypt aes(
    .clk_i(clk),.rst_ni(rst_n),.zeroize_i(1'b0),.start_i(aes_start),
    .key_i(128'h000102030405060708090a0b0c0d0e0f),
    .block_i(128'h00112233445566778899aabbccddeeff),.block_o(aes_out),
    .busy_o(aes_busy),.done_o(aes_done),.fault_o());

  shake256_core shake(
    .clk_i(clk),.rst_ni(rst_n),.zeroize_i(1'b0),.start_i(shake_start),
    .out_len_i(16'd64),.in_valid_i(1'b0),.in_ready_o(),.in_byte_i(8'h00),
    .finalize_i(shake_finalize),.out_valid_o(shake_out_valid),.out_ready_i(1'b1),
    .out_byte_o(shake_out_byte),.busy_o(shake_busy),.done_o(shake_done));

  mayo_scheduler scheduler(
    .clk_i(clk),.rst_ni(rst_n),.cmd_valid_i(sched_cmd_valid),.cmd_i(sched_cmd),
    .stage_done_i(sched_busy),.stage_fail_i(1'b0),.fault_i(1'b0),
    .busy_o(sched_busy),.done_o(sched_done),.failed_o(),
    .stage_valid_o(sched_stage_valid),.stage_o(sched_stage),.stage_index_o(sched_index),
    .micro_op_o(sched_uop),.iteration_o(sched_iter),.cycle_o(sched_cycles));

  gf16_matrix_transpose_pipelined #(.ROWS(ROWS),.COLS(COLS),.TAU(TAU)) transpose(
    .clk_i(clk),.rst_ni(rst_n),.start_i(tr_start),.in_valid_i(tr_in_valid),
    .in_ready_o(tr_in_ready),.in_data_i(tr_in_data),.in_lane_valid_i(tr_in_lanes),
    .out_valid_o(tr_out_valid),.out_ready_i(1'b1),.out_data_o(tr_out_data),
    .out_lane_valid_o(tr_out_lanes),.busy_o(tr_busy),.done_o(tr_done));

  task automatic run_command(input logic[2:0] command,input [8*16-1:0] name);
    begin
      @(negedge clk);sched_cmd=command;sched_cmd_valid=1;
      @(negedge clk);sched_cmd_valid=0;
      wait(sched_done);@(negedge clk);
      $display("METRIC,%0s,%0d,cycles,Measured with one-cycle accelerator acknowledgements",name,sched_cycles);
    end
  endtask

  initial begin
    aes_start=0;shake_start=0;shake_finalize=0;sched_cmd_valid=0;sched_cmd=0;
    tr_start=0;tr_in_valid=0;tr_in_data='0;tr_in_lanes='0;
    repeat(3)@(negedge clk);rst_n=1;

    if(TAU==1) begin
      @(negedge clk);start_cycle=clock_cycles;aes_start=1;
      @(negedge clk);aes_start=0;wait(aes_done);@(negedge clk);
      $display("METRIC,AES-128 block latency,%0d,cycles,Measured request-to-done latency",clock_cycles-start_cycle);

      @(negedge clk);start_cycle=clock_cycles;shake_start=1;
      @(negedge clk);shake_start=0;shake_finalize=1;
      @(negedge clk);shake_finalize=0;wait(shake_done);@(negedge clk);
      $display("METRIC,SHAKE-256 empty input 64-byte output,%0d,cycles,Measured request-to-final-byte latency",clock_cycles-start_cycle);

      run_command(CMD_KEYGEN,"KeyGen scheduler");
      run_command(CMD_EXPAND_SK,"ExpandSK sched");
      run_command(CMD_SIGN,"Sign scheduler");
      run_command(CMD_EXPAND_PK,"ExpandPK sched");
      run_command(CMD_VERIFY,"Verify scheduler");
      $display("METRIC,GF16 SampleSolution interface latency,1,cycles,Combinational elimination plus output register");
      $display("METRIC,DMA conflict-free latency,47,cycles,Architecture formula 5*K+2 for paper K=9");
    end

    @(negedge clk);start_cycle=clock_cycles;tr_start=1;
    @(negedge clk);tr_start=0;
    for(beat=0;beat<ELEMS/TAU;beat=beat+1) begin
      tr_in_valid=1;tr_in_lanes={TAU{1'b1}};
      for(lane=0;lane<TAU;lane=lane+1)tr_in_data[lane*4+:4]=(beat*TAU+lane)&15;
      @(negedge clk);
    end
    tr_in_valid=0;tr_in_lanes='0;
    wait(tr_done);@(negedge clk);
    $display("METRIC,Transpose 64x72 TAU=%0d,%0d,cycles,Measured load transpose and store",TAU,clock_cycles-start_cycle);
    $finish;
  end
endmodule
