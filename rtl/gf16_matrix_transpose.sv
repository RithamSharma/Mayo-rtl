`timescale 1ns/1ps
module gf16_matrix_transpose #(
  parameter integer ROWS = 8,
  parameter integer COLS = 8
) (
  input  logic [ROWS*COLS*4-1:0] matrix_i,
  output logic [ROWS*COLS*4-1:0] matrix_o
);
  integer row, col;
  always @* begin
    matrix_o = '0;
    for (row = 0; row < ROWS; row = row + 1)
      for (col = 0; col < COLS; col = col + 1)
        matrix_o[(col*ROWS + row)*4 +: 4] =
          matrix_i[(row*COLS + col)*4 +: 4];
  end
endmodule
