`timescale 1ns/1ps

// Small dual-read RAM for the MAYO signing linear solver.
// Reads are asynchronous so the solver control stays simple and close to the
// original reference-style row operations while avoiding a huge flip-flop array.
module mayo_matrix_ram #(
  parameter int unsigned DEPTH = 4672,
  parameter int unsigned ADDR_W = $clog2(DEPTH)
) (
  input  logic              clk_i,
  input  logic [ADDR_W-1:0] a_addr_i,
  input  logic              a_we_i,
  input  logic [3:0]        a_wr_data_i,
  output logic [3:0]        a_rd_data_o,
  input  logic [ADDR_W-1:0] b_addr_i,
  output logic [3:0]        b_rd_data_o
);
  (* ram_style = "distributed" *) logic [3:0] mem [0:DEPTH-1];

  assign a_rd_data_o = mem[a_addr_i];
  assign b_rd_data_o = mem[b_addr_i];

  always_ff @(posedge clk_i) begin
    if (a_we_i)
      mem[a_addr_i] <= a_wr_data_i;
  end
endmodule
