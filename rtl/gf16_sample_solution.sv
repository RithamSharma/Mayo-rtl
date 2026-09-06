`timescale 1ns/1ps
// Fixed-cycle interface for Algorithm 2/4. The elimination network always
// scans every column and row; pivot values affect data muxes, never latency.
// A final residual check detects transient/datapath faults before success.
module gf16_sample_solution #(
  parameter integer ROWS=64,
  parameter integer COLS=72
) (
  input logic clk_i,rst_ni,start_i,
  input logic [ROWS*COLS*4-1:0] matrix_i,
  input logic [ROWS*4-1:0] y_i,
  input logic [COLS*4-1:0] randomizer_i,
  output logic [COLS*4-1:0] solution_o,
  output logic busy_o,done_o,solvable_o,fault_o
);
  import mayo_pkg::*;
  logic [3:0] aug[0:ROWS-1][0:COLS];
  logic [3:0] candidate[0:COLS-1];
  logic [3:0] residual;
  integer pivot_col[0:ROWS-1];
  integer row,col,scan,pivot_row,selected,c;
  logic found;
  logic [3:0] factor,inv,tmp,yr;
  logic rank_ok,residual_ok;

  always @* begin
    for(row=0;row<ROWS;row=row+1) begin
      yr=y_i[row*4 +:4];
      for(col=0;col<COLS;col=col+1) begin
        aug[row][col]=matrix_i[(row*COLS+col)*4 +:4];
        yr=yr^gf16_mul(aug[row][col],randomizer_i[col*4 +:4]);
      end
      aug[row][COLS]=yr;
      pivot_col[row]=0;
    end
    pivot_row=0;
    for(col=0;col<COLS;col=col+1) begin
      selected=pivot_row;found=1'b0;
      for(scan=0;scan<ROWS;scan=scan+1)
        if(scan>=pivot_row && !found && aug[scan][col]!=0) begin
          selected=scan;found=1'b1;
        end
      if(found && pivot_row<ROWS) begin
        for(c=0;c<=COLS;c=c+1) begin
          tmp=aug[pivot_row][c];aug[pivot_row][c]=aug[selected][c];aug[selected][c]=tmp;
        end
        inv=gf16_inv(aug[pivot_row][col]);
        for(c=0;c<=COLS;c=c+1) aug[pivot_row][c]=gf16_mul(aug[pivot_row][c],inv);
        for(row=0;row<ROWS;row=row+1) begin
          factor=aug[row][col];
          if(row!=pivot_row)
            for(c=0;c<=COLS;c=c+1)
              aug[row][c]=aug[row][c]^gf16_mul(factor,aug[pivot_row][c]);
        end
        pivot_col[pivot_row]=col;pivot_row=pivot_row+1;
      end
    end
    rank_ok=(pivot_row==ROWS);
    for(col=0;col<COLS;col=col+1) candidate[col]=randomizer_i[col*4 +:4];
    for(row=0;row<ROWS;row=row+1)
      candidate[pivot_col[row]]=candidate[pivot_col[row]]^aug[row][COLS];
    residual_ok=1'b1;
    for(row=0;row<ROWS;row=row+1) begin
      residual='0;
      for(col=0;col<COLS;col=col+1)
        residual=residual^gf16_mul(matrix_i[(row*COLS+col)*4 +:4],candidate[col]);
      if(residual!=y_i[row*4 +:4]) residual_ok=1'b0;
    end
  end

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if(!rst_ni) begin solution_o<='0;busy_o<=0;done_o<=0;solvable_o<=0;fault_o<=0;end
    else begin
      done_o<=0;busy_o<=0;
      if(start_i) begin
        for(col=0;col<COLS;col=col+1) solution_o[col*4 +:4]<=candidate[col];
        solvable_o<=rank_ok && residual_ok;
        fault_o<=rank_ok && !residual_ok;
        done_o<=1;
      end
    end
  end
endmodule
