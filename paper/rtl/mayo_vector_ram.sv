`timescale 1ns/1ps

// 256-bit logical words are banked across eight 32-bit FPGA block RAMs.
module mayo_vector_ram #(
  parameter int unsigned DEPTH=2211,
  parameter int unsigned ADDR_W=$clog2(DEPTH)
)(input logic clk_i,input logic we_i,input logic [ADDR_W-1:0]wr_addr_i,input logic [255:0]wr_data_i,
  input logic [ADDR_W-1:0]rd_addr_i,output logic [255:0]rd_data_o);
  genvar bank;
  generate for(bank=0;bank<8;bank=bank+1)begin:g_bank
    (* ram_style="block" *) logic [31:0]mem[0:DEPTH-1];
    always_ff @(posedge clk_i)begin
      if(we_i)mem[wr_addr_i]<=wr_data_i[32*bank+:32];
      rd_data_o[32*bank+:32]<=mem[rd_addr_i];
    end
  end endgenerate
endmodule

// Two-read version duplicates the small memory so each copy remains a valid
// simple dual-port BRAM template.
module mayo_vector_ram_2r #(
  parameter int unsigned DEPTH=81,
  parameter int unsigned ADDR_W=$clog2(DEPTH)
)(input logic clk_i,input logic we_i,input logic [ADDR_W-1:0]wr_addr_i,input logic [255:0]wr_data_i,
  input logic [ADDR_W-1:0]rd_addr_a_i,output logic [255:0]rd_data_a_o,
  input logic [ADDR_W-1:0]rd_addr_b_i,output logic [255:0]rd_data_b_o);
  genvar bank;
  generate for(bank=0;bank<8;bank=bank+1)begin:g_bank
    (* ram_style="block" *) logic [31:0]mem_a[0:DEPTH-1];
    (* ram_style="block" *) logic [31:0]mem_b[0:DEPTH-1];
    always_ff @(posedge clk_i)begin
      if(we_i)begin mem_a[wr_addr_i]<=wr_data_i[32*bank+:32];mem_b[wr_addr_i]<=wr_data_i[32*bank+:32];end
      rd_data_a_o[32*bank+:32]<=mem_a[rd_addr_a_i];
      rd_data_b_o[32*bank+:32]<=mem_b[rd_addr_b_i];
    end
  end endgenerate
endmodule
