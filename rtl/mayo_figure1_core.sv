`timescale 1ns/1ps
module mayo_figure1_core #(
  parameter integer K = 9,
  parameter integer M = 64,
  parameter integer N = 66,
  parameter integer O = 8,
  parameter integer BANKS = K + 2,
  parameter integer WORD_W = M * 4,
  parameter integer ADDR_W = $clog2(N),
  parameter integer BANK_W = $clog2(BANKS),
  parameter integer EXP_W = 8,
  parameter logic [15:0] F_TAIL = 16'h8208
) (
  input  logic                       clk_i,
  input  logic                       rst_ni,

  // Figure-1 control plane. External AES/SHAKE/transpose wrappers acknowledge
  // each requested stage through stage_done_i.
  input  logic                       cmd_valid_i,
  input  logic [2:0]                 cmd_i,
  input  logic                       stage_done_i,
  input  logic                       stage_fail_i,
  input  logic                       fault_i,
  output logic                       cmd_busy_o,
  output logic                       cmd_done_o,
  output logic                       cmd_failed_o,
  output logic                       stage_valid_o,
  output logic [3:0]                 stage_o,
  output logic [3:0]                 stage_index_o,
  output logic [5:0]                 micro_op_o,
  output logic [31:0]                micro_iteration_o,
  output logic [31:0]                command_cycle_o,

  // k parallel GF(16) arithmetic units.
  input  logic [K-1:0]               alu_valid_i,
  input  logic [K*3-1:0]             alu_op_i,
  input  logic [K-1:0]               alu_clear_acc_i,
  input  logic [K*EXP_W-1:0]         alu_exponent_i,
  input  logic [K*WORD_W-1:0]        alu_a_i,
  input  logic [K*WORD_W-1:0]        alu_b_i,
  output logic [K*WORD_W-1:0]        alu_result_o,
  output logic [K-1:0]               alu_result_valid_o,
  output logic [K-1:0]               alu_busy_o,

  // Memory Access Controller clients: ALU side has priority over auxiliary
  // units (PRNG, Keccak, transpose, encoder/decoder, I/O).
  input  logic [BANKS-1:0]           alu_mem_en_i,
  input  logic [BANKS-1:0]           alu_mem_we_i,
  input  logic [BANKS*ADDR_W-1:0]    alu_mem_addr_i,
  input  logic [BANKS*WORD_W-1:0]    alu_mem_wdata_i,
  output logic [BANKS-1:0]           alu_mem_grant_o,

  input  logic [BANKS-1:0]           aux_mem_en_i,
  input  logic [BANKS-1:0]           aux_mem_we_i,
  input  logic [BANKS*ADDR_W-1:0]    aux_mem_addr_i,
  input  logic [BANKS*WORD_W-1:0]    aux_mem_wdata_i,
  output logic [BANKS-1:0]           aux_mem_grant_o,
  output logic [BANKS*WORD_W-1:0]    mem_rdata_o,
  output logic [BANKS-1:0]           mem_collision_o
  ,
  // Internal gather/execute/scatter DMA descriptor. When active, this client
  // owns the ALU-side memory port and directly feeds all vector ALUs.
  input  logic                       dma_start_i,
  input  logic [K*BANK_W-1:0]        dma_src_a_bank_i,
  input  logic [K*BANK_W-1:0]        dma_src_b_bank_i,
  input  logic [K*BANK_W-1:0]        dma_dst_bank_i,
  input  logic [K*ADDR_W-1:0]        dma_src_a_addr_i,
  input  logic [K*ADDR_W-1:0]        dma_src_b_addr_i,
  input  logic [K*ADDR_W-1:0]        dma_dst_addr_i,
  input  logic [K*3-1:0]             dma_op_i,
  input  logic [K-1:0]               dma_clear_acc_i,
  input  logic [K*EXP_W-1:0]         dma_exponent_i,
  output logic                       dma_busy_o,
  output logic                       dma_done_o,
  output logic                       dma_fault_o,
  // Attached constant-time symmetric cores. These streaming ports are also
  // usable independently by a host while no high-level command is active.
  input  logic                       aes_init_i,
  input  logic [127:0]               aes_key_i,
  input  logic [127:0]               aes_counter_i,
  input  logic                       aes_next_i,
  output logic                       aes_ready_o,
  output logic [127:0]               aes_stream_o,
  output logic                       aes_stream_valid_o,
  output logic                       aes_fault_o,
  input  logic                       shake_start_i,
  input  logic [15:0]                shake_out_len_i,
  input  logic                       shake_in_valid_i,
  output logic                       shake_in_ready_o,
  input  logic [7:0]                 shake_in_byte_i,
  input  logic                       shake_finalize_i,
  output logic                       shake_out_valid_o,
  input  logic                       shake_out_ready_i,
  output logic [7:0]                 shake_out_byte_o,
  output logic                       shake_busy_o,
  output logic                       shake_done_o
);
  import mayo_pkg::*;
  logic [BANKS-1:0] bank_en, bank_we;
  logic [BANKS*ADDR_W-1:0] bank_addr;
  logic [BANKS*WORD_W-1:0] bank_wdata;
  logic [BANKS-1:0] dma_mem_en,dma_mem_we,arb_alu_en,arb_alu_we,arb_alu_grant;
  logic [BANKS*ADDR_W-1:0] dma_mem_addr,arb_alu_addr;
  logic [BANKS*WORD_W-1:0] dma_mem_wdata,arb_alu_wdata;
  logic [K-1:0] dma_alu_valid,dma_alu_clear;
  logic [K*3-1:0] dma_alu_op;
  logic [K*EXP_W-1:0] dma_alu_exp;
  logic [K*WORD_W-1:0] dma_alu_a,dma_alu_b;
  logic scrub_busy,scrub_done;
  logic stage_done_sched;
  logic security_fault;
  logic core_zeroize;
  logic [127:0] aes_counter_unused;
  wire dma_selected = dma_busy_o || dma_start_i===1'b1;

  assign arb_alu_en=dma_selected?dma_mem_en:alu_mem_en_i;
  assign arb_alu_we=dma_selected?dma_mem_we:alu_mem_we_i;
  assign arb_alu_addr=dma_selected?dma_mem_addr:alu_mem_addr_i;
  assign arb_alu_wdata=dma_selected?dma_mem_wdata:alu_mem_wdata_i;
  assign alu_mem_grant_o=dma_selected?'0:arb_alu_grant;

  assign security_fault=(fault_i===1'b1)||dma_fault_o||aes_fault_o;
  assign core_zeroize=security_fault||(stage_valid_o&&stage_o==mayo_pkg::STAGE_ZEROIZE);
  assign stage_done_sched=(stage_o==mayo_pkg::STAGE_ZEROIZE)?scrub_done:stage_done_i;

  mayo_scheduler #(.N(N),.M(M),.O(O),.K(K)) u_scheduler (
    .clk_i, .rst_ni, .cmd_valid_i, .cmd_i, .stage_done_i(stage_done_sched),
    .stage_fail_i(stage_fail_i===1'b1), .fault_i(security_fault),
    .busy_o(cmd_busy_o), .done_o(cmd_done_o),
    .failed_o(cmd_failed_o),.stage_valid_o, .stage_o, .stage_index_o,
    .micro_op_o,.iteration_o(micro_iteration_o),.cycle_o(command_cycle_o)
  );

  mayo_alu_block #(.K(K), .M(M), .EXP_W(EXP_W),.F_TAIL(F_TAIL)) u_alu_block (
    .clk_i, .rst_ni, .zeroize_i(core_zeroize),
    .valid_i       (dma_selected?dma_alu_valid:alu_valid_i),
    .op_i          (dma_selected?dma_alu_op:alu_op_i),
    .clear_acc_i   (dma_selected?dma_alu_clear:alu_clear_acc_i),
    .exponent_i    (dma_selected?dma_alu_exp:alu_exponent_i),
    .a_i           (dma_selected?dma_alu_a:alu_a_i),
    .b_i           (dma_selected?dma_alu_b:alu_b_i),
    .result_o      (alu_result_o),
    .result_valid_o(alu_result_valid_o),
    .busy_o        (alu_busy_o)
  );

  mayo_memory_arbiter #(.BANKS(BANKS), .ADDR_W(ADDR_W), .WORD_W(WORD_W))
  u_memory_access_controller (
    .alu_en_i(arb_alu_en), .alu_we_i(arb_alu_we),
    .alu_addr_i(arb_alu_addr), .alu_wdata_i(arb_alu_wdata),
    .aux_en_i(aux_mem_en_i), .aux_we_i(aux_mem_we_i),
    .aux_addr_i(aux_mem_addr_i), .aux_wdata_i(aux_mem_wdata_i),
    .bank_en_o(bank_en), .bank_we_o(bank_we),
    .bank_addr_o(bank_addr), .bank_wdata_o(bank_wdata),
    .alu_grant_o(arb_alu_grant), .aux_grant_o(aux_mem_grant_o),
    .collision_o(mem_collision_o)
  );

  mayo_memory_wrapper #(.BANKS(BANKS), .DEPTH(N), .WORD_W(WORD_W), .ADDR_W(ADDR_W))
  u_memory_wrapper (
    .clk_i, .rst_ni, .scrub_i(stage_valid_o&&stage_o==mayo_pkg::STAGE_ZEROIZE&&!scrub_busy&&!scrub_done), .en_i(bank_en), .we_i(bank_we),
    .addr_i(bank_addr), .wdata_i(bank_wdata), .rdata_o(mem_rdata_o),
    .scrub_busy_o(scrub_busy), .scrub_done_o(scrub_done)
  );

  mayo_bank_dma #(.K(K),.M(M),.BANKS(BANKS),.DEPTH(N),.WORD_W(WORD_W),
    .ADDR_W(ADDR_W),.BANK_W(BANK_W),.EXP_W(EXP_W)) u_dma (
    .clk_i,.rst_ni,.zeroize_i(core_zeroize),.start_i(dma_start_i===1'b1),
    .src_a_bank_i(dma_src_a_bank_i),.src_b_bank_i(dma_src_b_bank_i),.dst_bank_i(dma_dst_bank_i),
    .src_a_addr_i(dma_src_a_addr_i),.src_b_addr_i(dma_src_b_addr_i),.dst_addr_i(dma_dst_addr_i),
    .op_i(dma_op_i),.clear_acc_i(dma_clear_acc_i),.exponent_i(dma_exponent_i),
    .busy_o(dma_busy_o),.done_o(dma_done_o),.fault_o(dma_fault_o),
    .mem_en_o(dma_mem_en),.mem_we_o(dma_mem_we),.mem_addr_o(dma_mem_addr),
    .mem_wdata_o(dma_mem_wdata),.mem_rdata_i(mem_rdata_o),.alu_valid_o(dma_alu_valid),
    .alu_op_o(dma_alu_op),.alu_clear_acc_o(dma_alu_clear),.alu_exponent_o(dma_alu_exp),
    .alu_a_o(dma_alu_a),.alu_b_o(dma_alu_b),.alu_result_i(alu_result_o),
    .alu_result_valid_i(alu_result_valid_o)
  );

  aes128_ctr u_aes128_ctr(
    .clk_i,.rst_ni,.zeroize_i(core_zeroize),.init_i(aes_init_i===1'b1),.key_i(aes_key_i),.counter_i(aes_counter_i),
    .next_i(aes_next_i===1'b1),.ready_o(aes_ready_o),.stream_o(aes_stream_o),
    .stream_valid_o(aes_stream_valid_o),.counter_o(aes_counter_unused),.fault_o(aes_fault_o));
  shake256_core u_shake256(
    .clk_i,.rst_ni,.zeroize_i(core_zeroize),.start_i(shake_start_i===1'b1),.out_len_i(shake_out_len_i),
    .in_valid_i(shake_in_valid_i===1'b1),.in_ready_o(shake_in_ready_o),.in_byte_i(shake_in_byte_i),
    .finalize_i(shake_finalize_i===1'b1),.out_valid_o(shake_out_valid_o),
    .out_ready_i(shake_out_ready_i===1'b1),.out_byte_o(shake_out_byte_o),
    .busy_o(shake_busy_o),.done_o(shake_done_o));
endmodule
