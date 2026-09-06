`timescale 1ns/1ps

// Independent synchronous single-port banks. This shape maps cleanly to FPGA
// block RAM and permits the k parallel MAYO datapaths to access one bank each.
module mayo_banked_memory #(
  parameter int unsigned BANKS  = 10,
  parameter int unsigned DEPTH  = 128,
  parameter int unsigned WORD_W = 256,
  parameter int unsigned ADDR_W = $clog2(DEPTH)
) (
  input  logic                       clk_i,
  input  logic [BANKS-1:0]           en_i,
  input  logic [BANKS-1:0]           we_i,
  input  logic [BANKS*ADDR_W-1:0]    addr_i,
  input  logic [BANKS*WORD_W-1:0]    wdata_i,
  output logic [BANKS*WORD_W-1:0]    rdata_o
);
  (* ram_style = "block" *) logic [WORD_W-1:0] mem [0:BANKS-1][0:DEPTH-1];
  integer bank_i;

  always_ff @(posedge clk_i) begin
    for (bank_i = 0; bank_i < BANKS; bank_i = bank_i + 1) begin
      if (en_i[bank_i]) begin
        if (we_i[bank_i])
          mem[bank_i][addr_i[bank_i*ADDR_W +: ADDR_W]] <=
            wdata_i[bank_i*WORD_W +: WORD_W];
        else
          rdata_o[bank_i*WORD_W +: WORD_W] <=
            mem[bank_i][addr_i[bank_i*ADDR_W +: ADDR_W]];
      end
    end
  end
endmodule
