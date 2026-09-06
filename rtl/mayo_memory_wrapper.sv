`timescale 1ns/1ps
module mayo_memory_wrapper #(
  parameter integer BANKS = 11,
  parameter integer DEPTH = 66,
  parameter integer WORD_W = 256,
  parameter integer ADDR_W = $clog2(DEPTH)
) (
  input  logic                       clk_i,
  input  logic                       rst_ni,
  input  logic                       scrub_i,
  input  logic [BANKS-1:0]           en_i,
  input  logic [BANKS-1:0]           we_i,
  input  logic [BANKS*ADDR_W-1:0]    addr_i,
  input  logic [BANKS*WORD_W-1:0]    wdata_i,
  output logic [BANKS*WORD_W-1:0]    rdata_o,
  output logic                       scrub_busy_o,
  output logic                       scrub_done_o
);
  logic [ADDR_W-1:0] scrub_addr_q;
  localparam logic [ADDR_W-1:0] LAST_ADDR=DEPTH-1;

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if(!rst_ni) begin
      scrub_addr_q<='0;scrub_busy_o<=0;scrub_done_o<=0;
    end else begin
      scrub_done_o<=0;
      if(scrub_i && !scrub_busy_o) begin scrub_addr_q<=0;scrub_busy_o<=1;end
      else if(scrub_busy_o) begin
        if(scrub_addr_q==LAST_ADDR) begin scrub_busy_o<=0;scrub_done_o<=1;scrub_addr_q<=0;end
        else scrub_addr_q<=scrub_addr_q+1'b1;
      end
    end
  end

  // Keep each logical bank in its own process. This coding form gives Vivado
  // an unambiguous single-port RAM with a scrub write, rather than flattening
  // the complete bank matrix into flip-flops.
  generate for (genvar bank = 0; bank < BANKS; bank = bank + 1) begin : g_bank
    (* ram_style = "block" *) logic [WORD_W-1:0] mem [0:DEPTH-1];
    always_ff @(posedge clk_i) begin
      if (scrub_busy_o)
        mem[scrub_addr_q] <= '0;
      else if (en_i[bank]) begin
        if (we_i[bank])
          mem[addr_i[bank*ADDR_W +: ADDR_W]] <= wdata_i[bank*WORD_W +: WORD_W];
        else
          rdata_o[bank*WORD_W +: WORD_W] <= mem[addr_i[bank*ADDR_W +: ADDR_W]];
      end
    end
  end endgenerate
endmodule
