`timescale 1ns/1ps

module gf16_vec_mac #(
    parameter int unsigned ELEMENTS = 64,
    parameter int unsigned PACKED_W = 4 * ELEMENTS
) (
    input  logic                clk,
    input  logic                rst_n,
    input  logic                in_valid,
    output logic                in_ready,
    input  logic [PACKED_W-1:0] src_a,
    input  logic [PACKED_W-1:0] src_b,
    input  logic [PACKED_W-1:0] acc_in,
    output logic                out_valid,
    input  logic                out_ready,
    output logic [PACKED_W-1:0] result
);
  logic [PACKED_W-1:0] mac_value;
  genvar element;

  for (element = 0; element < ELEMENTS; element++) begin : generate_products
    logic [3:0] nibble_product;
    gf16_mul multiplier (
        .a       (src_a[4*element +: 4]),
        .b       (src_b[4*element +: 4]),
        .product (nibble_product)
    );
    assign mac_value[4*element +: 4] =
        acc_in[4*element +: 4] ^ nibble_product;
  end

  assign in_ready = !out_valid || out_ready;

  always_ff @(posedge clk) begin
    if (!rst_n) begin
      out_valid <= 1'b0;
      result    <= '0;
    end else if (in_ready) begin
      out_valid <= in_valid;
      if (in_valid) begin
        result <= mac_value;
      end
    end
  end

`ifndef SYNTHESIS
  logic                previous_stall;
  logic [PACKED_W-1:0] previous_result;
  logic                previous_input_stall;
  logic [PACKED_W-1:0] previous_src_a;
  logic [PACKED_W-1:0] previous_src_b;
  logic [PACKED_W-1:0] previous_acc_in;

  always @(posedge clk) begin
    if (!rst_n) begin
      previous_stall       <= 1'b0;
      previous_input_stall <= 1'b0;
    end else begin
      if (previous_stall && (!out_valid || result !== previous_result)) begin
        $fatal(1, "gf16_vec_mac output changed while stalled");
      end
      if (previous_input_stall &&
          (!in_valid || src_a !== previous_src_a ||
           src_b !== previous_src_b || acc_in !== previous_acc_in)) begin
        $fatal(1, "gf16_vec_mac input changed while stalled");
      end
      previous_stall       <= out_valid && !out_ready;
      previous_result      <= result;
      previous_input_stall <= in_valid && !in_ready;
      previous_src_a       <= src_a;
      previous_src_b       <= src_b;
      previous_acc_in      <= acc_in;
    end
  end
`endif
endmodule
