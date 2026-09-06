`timescale 1ns/1ps
module tb_datapath_engines;
  import mayo_pkg::*;
  localparam integer R=2,C=3,TAU=2;
  logic clk=0,rst_n=0;
  logic solve_start,solve_busy,solve_done,solve_ok,solve_fault;
  logic [R*C*4-1:0] mat;
  logic [R*4-1:0] y;
  logic [C*4-1:0] randv,solution;
  logic tr_start,tr_in_valid,tr_in_ready,tr_out_valid,tr_out_ready,tr_busy,tr_done;
  logic [TAU*4-1:0] tr_in,tr_out;
  logic [TAU-1:0] tr_in_lanes,tr_out_lanes;
  logic [3:0] got[0:5];
  integer i,n;
  always #5 clk=~clk;
  gf16_sample_solution #(.ROWS(R),.COLS(C)) u_solve(
    .clk_i(clk),.rst_ni(rst_n),.start_i(solve_start),.matrix_i(mat),.y_i(y),
    .randomizer_i(randv),.solution_o(solution),.busy_o(solve_busy),.done_o(solve_done),
    .solvable_o(solve_ok),.fault_o(solve_fault));
  gf16_matrix_transpose_pipelined #(.ROWS(R),.COLS(C),.TAU(TAU)) u_tr(
    .clk_i(clk),.rst_ni(rst_n),.start_i(tr_start),.in_valid_i(tr_in_valid),
    .in_ready_o(tr_in_ready),.in_data_i(tr_in),.in_lane_valid_i(tr_in_lanes),
    .out_valid_o(tr_out_valid),.out_ready_i(tr_out_ready),.out_data_o(tr_out),
    .out_lane_valid_o(tr_out_lanes),.busy_o(tr_busy),.done_o(tr_done));
  initial begin
    solve_start=0;mat=0;y=0;randv=0;tr_start=0;tr_in_valid=0;tr_in=0;
    tr_in_lanes='1;tr_out_ready=1;
    repeat(2)@(negedge clk);rst_n=1;
    if(mayo_params_pkg::mayo_n(mayo_params_pkg::PROFILE_MAYO1)!=86 ||
       mayo_params_pkg::mayo_m(mayo_params_pkg::PROFILE_MAYO5)!=142 ||
       mayo_params_pkg::mayo_f_tail(mayo_params_pkg::PROFILE_MAYO3)!=16'h7108)
      $fatal(1,"official parameter profile mismatch");
    // A=[[1,2,0],[0,1,1]], y=A*[3,4,5]^T=[b,1].
    mat[0*4+:4]=1;mat[1*4+:4]=2;mat[2*4+:4]=0;
    mat[3*4+:4]=0;mat[4*4+:4]=1;mat[5*4+:4]=1;
    y[0*4+:4]=4'hb;y[1*4+:4]=4'h1;
    randv[0*4+:4]=7;randv[1*4+:4]=6;randv[2*4+:4]=5;
    @(negedge clk);solve_start=1;@(negedge clk);solve_start=0;
    if(!solve_done||!solve_ok||solve_fault)$fatal(1,"solver rejected full-rank system");
    if((gf16_mul(1,solution[0*4+:4])^gf16_mul(2,solution[1*4+:4]))!==4'hb ||
       (solution[1*4+:4]^solution[2*4+:4])!==4'h1)$fatal(1,"solver residual mismatch");

    // Load [1 2 3;4 5 6], expect [1 4;2 5;3 6].
    @(negedge clk);tr_start=1;@(negedge clk);tr_start=0;
    for(i=0;i<3;i=i+1) begin
      tr_in[3:0]=2*i+1;tr_in[7:4]=2*i+2;tr_in_valid=1;
      @(negedge clk);
    end
    tr_in_valid=0;n=0;
    while(n<6) begin
      @(posedge clk);
      if(tr_out_valid) for(i=0;i<TAU;i=i+1) if(tr_out_lanes[i]) begin got[n]=tr_out[i*4+:4];n=n+1;end
    end
    if(got[0]!=1||got[1]!=4||got[2]!=2||got[3]!=5||got[4]!=3||got[5]!=6)
      $fatal(1,"transpose output mismatch");
    $display("PASS tb_datapath_engines");$finish;
  end
endmodule
