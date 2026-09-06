`timescale 1ns/1ps

// Packed row-major transpose. Element (r,c) is bits 4*(r*COLS+c) +: 4.
module gf16_matrix_transpose #(
  parameter int unsigned ROWS = 8,
  parameter int unsigned COLS = 8
) (
  input  logic [4*ROWS*COLS-1:0] matrix_i,
  output logic [4*ROWS*COLS-1:0] matrix_o
);
  integer row_i;
  integer col_i;
  always_comb begin
    matrix_o = '0;
    for (row_i = 0; row_i < ROWS; row_i = row_i + 1)
      for (col_i = 0; col_i < COLS; col_i = col_i + 1)
        matrix_o[4*(col_i*ROWS + row_i) +: 4] =
          matrix_i[4*(row_i*COLS + col_i) +: 4];
  end
endmodule
