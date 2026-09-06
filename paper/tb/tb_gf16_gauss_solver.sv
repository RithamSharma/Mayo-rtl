`timescale 1ns/1ps

module tb_gf16_gauss_solver;
  localparam ROWS = 4;
  localparam VARS = 6;
  logic clk = 0;
  logic rst_n = 0;
  always #5 clk = ~clk;
  logic matrix_we;
  logic [1:0] matrix_row;
  logic [2:0] matrix_col;
  logic [3:0] matrix_value;
  logic randomizer_we;
  logic [2:0] randomizer_index;
  logic [3:0] randomizer_value;
  logic start;
  logic [2:0] solution_index;
  logic [3:0] solution_value;
  logic busy;
  logic done;
  logic success;
  reg [3:0] a [0:ROWS-1][0:VARS-1];
  reg [3:0] b [0:ROWS-1];
  reg [3:0] x [0:VARS-1];
  integer r;
  integer c;

  gf16_gauss_solver #(.ROWS(ROWS), .VARS(VARS)) dut (
    .clk_i(clk), .rst_ni(rst_n), .matrix_we_i(matrix_we),
    .matrix_row_i(matrix_row), .matrix_col_i(matrix_col),
    .matrix_value_i(matrix_value), .randomizer_we_i(randomizer_we),
    .randomizer_index_i(randomizer_index), .randomizer_value_i(randomizer_value),
    .start_i(start), .solution_index_i(solution_index),
    .solution_value_o(solution_value), .busy_o(busy), .done_o(done),
    .success_o(success)
  );

  function automatic [3:0] gf_mul(input [3:0] av, input [3:0] bv);
    reg [7:0] p;
    integer i;
    begin
      p=0;
      for(i=0;i<4;i=i+1) if(bv[i]) p=p^({4'b0,av}<<i);
      for(i=7;i>=4;i=i-1) if(p[i]) begin
        p[i]=0; p[i-3]=p[i-3]^1; p[i-4]=p[i-4]^1;
      end
      gf_mul=p[3:0];
    end
  endfunction

  task automatic write_matrix(input integer rr, input integer cc, input [3:0] v);
    begin
      @(negedge clk); matrix_row=rr; matrix_col=cc; matrix_value=v; matrix_we=1;
      @(negedge clk); matrix_we=0;
    end
  endtask

  task automatic write_randomizer(input integer ii, input [3:0] v);
    begin
      @(negedge clk); randomizer_index=ii; randomizer_value=v; randomizer_we=1;
      @(negedge clk); randomizer_we=0;
    end
  endtask

  reg [3:0] check;
  initial begin
    matrix_we=0; randomizer_we=0; start=0;
    matrix_row=0; matrix_col=0; matrix_value=0;
    randomizer_index=0; randomizer_value=0; solution_index=0;
    // Full row rank with deliberately shifted pivot columns.
    a[0][0]=0; a[0][1]=1; a[0][2]=2; a[0][3]=3; a[0][4]=4; a[0][5]=5;
    a[1][0]=0; a[1][1]=0; a[1][2]=1; a[1][3]=6; a[1][4]=7; a[1][5]=8;
    a[2][0]=0; a[2][1]=0; a[2][2]=0; a[2][3]=1; a[2][4]=9; a[2][5]=10;
    a[3][0]=0; a[3][1]=0; a[3][2]=0; a[3][3]=0; a[3][4]=1; a[3][5]=11;
    // Target solution. x[0] is free and must remain its randomizer value.
    x[0]=4'hc; x[1]=1; x[2]=2; x[3]=3; x[4]=4; x[5]=5;
    for(r=0;r<ROWS;r=r+1) begin
      b[r]=0;
      for(c=0;c<VARS;c=c+1) b[r]=b[r]^gf_mul(a[r][c],x[c]);
    end
    repeat(3) @(posedge clk); rst_n=1;
    // Use a randomizer that is deliberately not the solution so the DUT must
    // perform elimination and back-substitution rather than return its input.
    write_randomizer(0,4'hc);write_randomizer(1,4'h7);
    write_randomizer(2,4'h6);write_randomizer(3,4'h5);
    write_randomizer(4,4'h4);write_randomizer(5,4'h3);
    for(r=0;r<ROWS;r=r+1) begin
      for(c=0;c<VARS;c=c+1) write_matrix(r,c,a[r][c]);
      check=b[r];
      check=check^gf_mul(a[r][0],4'hc)^gf_mul(a[r][1],4'h7);
      check=check^gf_mul(a[r][2],4'h6)^gf_mul(a[r][3],4'h5);
      check=check^gf_mul(a[r][4],4'h4)^gf_mul(a[r][5],4'h3);
      write_matrix(r,VARS,check);
    end
    @(negedge clk); start=1;
    @(negedge clk); start=0;
    wait(done);
    if(!success) $fatal(1,"solver reported rank failure");
    for(c=0;c<VARS;c=c+1) begin
      solution_index=c; #1; x[c]=solution_value;
    end
    for(r=0;r<ROWS;r=r+1) begin
      check=0;
      for(c=0;c<VARS;c=c+1) check=check^gf_mul(a[r][c],x[c]);
      if(check!==b[r]) $fatal(1,"solution check failed at row %0d",r);
    end
    // A rank-deficient system must fail closed.
    for(r=0;r<ROWS;r=r+1)begin
      for(c=0;c<VARS;c=c+1)write_matrix(r,c,4'h0);
      write_matrix(r,VARS,(r==0)?4'h1:4'h0);
    end
    @(negedge clk);start=1;@(negedge clk);start=0;wait(done);
    if(success)$fatal(1,"solver accepted rank-deficient system");
    $display("PASS: GF(16) MAYO Gaussian solver");
    $finish;
  end
endmodule
