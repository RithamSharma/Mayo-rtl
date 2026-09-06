`timescale 1ns/1ps

module urbana_mayo_demo #(
    parameter int unsigned POR_BITS = 16
) (
    input  logic        CLK_100MHZ,
    input  logic [15:0] SW,
    input  logic [1:0]  BTN,
    output logic [15:0] LED
);
  // Urbana controls are asynchronous to the FPGA clock. Two flip-flops reduce
  // metastability risk; switches must be left stable before BTN0 is pressed.
  (* ASYNC_REG = "TRUE" *) logic [15:0] switch_meta = '0;
  (* ASYNC_REG = "TRUE" *) logic [15:0] switch_sync = '0;
  (* ASYNC_REG = "TRUE" *) logic [1:0]  button_meta = '0;
  (* ASYNC_REG = "TRUE" *) logic [1:0]  button_sync = '0;

  logic [POR_BITS-1:0] power_on_counter = '0;
  logic                rst_n;
  logic                calculate_delayed;
  logic                calculate_pulse;

  logic [3:0] operand_a;
  logic [3:0] operand_b;
  logic [3:0] accumulator;
  logic [255:0] vector_a;
  logic [255:0] vector_b;
  logic [255:0] vector_accumulator;
  logic         mac_in_ready;
  logic         mac_out_valid;
  logic [255:0] mac_result;
  logic [3:0]   visible_result;

  always_ff @(posedge CLK_100MHZ) begin
    switch_meta <= SW;
    switch_sync <= switch_meta;
    button_meta <= BTN;
    button_sync <= button_meta;

    if (!power_on_counter[POR_BITS-1]) begin
      power_on_counter <= power_on_counter + 1'b1;
    end
  end

  assign rst_n = power_on_counter[POR_BITS-1] && !button_sync[1];

  always_ff @(posedge CLK_100MHZ) begin
    if (!rst_n) begin
      calculate_delayed <= 1'b0;
    end else begin
      calculate_delayed <= button_sync[0];
    end
  end

  assign calculate_pulse = button_sync[0] && !calculate_delayed;
  assign operand_a        = switch_sync[3:0];
  assign operand_b        = switch_sync[7:4];
  assign accumulator      = switch_sync[11:8];

  // Replication exercises all 64 lanes of the actual 256-bit vector MAC while
  // the board displays lane zero.
  assign vector_a           = {64{operand_a}};
  assign vector_b           = {64{operand_b}};
  assign vector_accumulator = {64{accumulator}};

  // Preserve the full 64-lane milestone datapath in the board image. Without
  // DONT_TOUCH, identical demo inputs let synthesis collapse it to one lane.
  (* DONT_TOUCH = "TRUE" *) gf16_vec_mac vector_mac (
      .clk       (CLK_100MHZ),
      .rst_n     (rst_n),
      .in_valid (calculate_pulse),
      .in_ready (mac_in_ready),
      .src_a     (vector_a),
      .src_b     (vector_b),
      .acc_in    (vector_accumulator),
      .out_valid(mac_out_valid),
      .out_ready(1'b1),
      .result    (mac_result)
  );

  always_ff @(posedge CLK_100MHZ) begin
    if (!rst_n) begin
      visible_result <= 4'h0;
    end else if (mac_out_valid) begin
      visible_result <= mac_result[3:0];
    end
  end

  // LED groups read from left to right as acc, B, A, result.
  assign LED[3:0]   = visible_result;
  assign LED[7:4]   = operand_a;
  assign LED[11:8]  = operand_b;
  assign LED[15:12] = accumulator;

`ifndef SYNTHESIS
  always @(posedge CLK_100MHZ) begin
    if (rst_n && calculate_pulse && !mac_in_ready) begin
      $fatal(1, "Urbana demo issued an operation while the MAC was busy");
    end
  end
`endif
endmodule
