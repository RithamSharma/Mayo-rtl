`timescale 1ns/1ps
module mayo_memory_arbiter #(
  parameter integer BANKS = 11,
  parameter integer ADDR_W = 7,
  parameter integer WORD_W = 256
) (
  input  logic [BANKS-1:0]          alu_en_i,
  input  logic [BANKS-1:0]          alu_we_i,
  input  logic [BANKS*ADDR_W-1:0]   alu_addr_i,
  input  logic [BANKS*WORD_W-1:0]   alu_wdata_i,
  input  logic [BANKS-1:0]          aux_en_i,
  input  logic [BANKS-1:0]          aux_we_i,
  input  logic [BANKS*ADDR_W-1:0]   aux_addr_i,
  input  logic [BANKS*WORD_W-1:0]   aux_wdata_i,
  output logic [BANKS-1:0]          bank_en_o,
  output logic [BANKS-1:0]          bank_we_o,
  output logic [BANKS*ADDR_W-1:0]   bank_addr_o,
  output logic [BANKS*WORD_W-1:0]   bank_wdata_o,
  output logic [BANKS-1:0]          alu_grant_o,
  output logic [BANKS-1:0]          aux_grant_o,
  output logic [BANKS-1:0]          collision_o
);
  integer bank;
  always @* begin
    bank_en_o    = '0;
    bank_we_o    = '0;
    bank_addr_o  = '0;
    bank_wdata_o = '0;
    alu_grant_o  = '0;
    aux_grant_o  = '0;
    collision_o  = alu_en_i & aux_en_i;

    for (bank = 0; bank < BANKS; bank = bank + 1) begin
      if (alu_en_i[bank]) begin
        bank_en_o[bank] = 1'b1;
        bank_we_o[bank] = alu_we_i[bank];
        bank_addr_o[bank*ADDR_W +: ADDR_W] = alu_addr_i[bank*ADDR_W +: ADDR_W];
        bank_wdata_o[bank*WORD_W +: WORD_W] = alu_wdata_i[bank*WORD_W +: WORD_W];
        alu_grant_o[bank] = 1'b1;
      end else if (aux_en_i[bank]) begin
        bank_en_o[bank] = 1'b1;
        bank_we_o[bank] = aux_we_i[bank];
        bank_addr_o[bank*ADDR_W +: ADDR_W] = aux_addr_i[bank*ADDR_W +: ADDR_W];
        bank_wdata_o[bank*WORD_W +: WORD_W] = aux_wdata_i[bank*WORD_W +: WORD_W];
        aux_grant_o[bank] = 1'b1;
      end
    end
  end
endmodule
