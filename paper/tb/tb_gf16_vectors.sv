`timescale 1ns/1ps

module tb_gf16_vectors;
  localparam integer CASES = 128;
  localparam integer WIDTH = 256;

  logic clk = 1'b0;
  logic rst_n = 1'b0;
  logic in_valid;
  logic add_in_ready;
  logic mac_in_ready;
  logic [WIDTH-1:0] src_a;
  logic [WIDTH-1:0] src_b;
  logic [WIDTH-1:0] acc_in;
  logic add_out_valid;
  logic mac_out_valid;
  logic out_ready;
  logic [WIDTH-1:0] add_result;
  logic [WIDTH-1:0] mac_result;

  logic [WIDTH-1:0] vectors_a [0:CASES-1];
  logic [WIDTH-1:0] vectors_b [0:CASES-1];
  logic [WIDTH-1:0] vectors_acc [0:CASES-1];
  logic [WIDTH-1:0] expected_add [0:CASES-1];
  logic [WIDTH-1:0] expected_mac [0:CASES-1];
  integer index;
  integer stall_cycle;

  always #5 clk = ~clk;

  gf16_vec_add #(.PACKED_W(WIDTH)) dut_add (
      .clk, .rst_n, .in_valid, .in_ready(add_in_ready),
      .src_a, .src_b, .out_valid(add_out_valid), .out_ready,
      .result(add_result)
  );

  gf16_vec_mac #(.ELEMENTS(64)) dut_mac (
      .clk, .rst_n, .in_valid, .in_ready(mac_in_ready),
      .src_a, .src_b, .acc_in, .out_valid(mac_out_valid), .out_ready,
      .result(mac_result)
  );

  initial begin
    $readmemh("vectors/generated/vec_a.hex", vectors_a);
    $readmemh("vectors/generated/vec_b.hex", vectors_b);
    $readmemh("vectors/generated/vec_acc.hex", vectors_acc);
    $readmemh("vectors/generated/vec_add.hex", expected_add);
    $readmemh("vectors/generated/vec_mac.hex", expected_mac);

    in_valid = 1'b0;
    out_ready = 1'b0;
    src_a = '0;
    src_b = '0;
    acc_in = '0;
    repeat (3) @(posedge clk);
    rst_n <= 1'b1;
    @(posedge clk);

    for (index = 0; index < CASES; index = index + 1) begin
      while (!(add_in_ready && mac_in_ready)) @(posedge clk);
      src_a <= vectors_a[index];
      src_b <= vectors_b[index];
      acc_in <= vectors_acc[index];
      in_valid <= 1'b1;
      out_ready <= 1'b0;
      @(posedge clk);
      in_valid <= 1'b0;

      // Deterministic backpressure exercises the output stability contract.
      for (stall_cycle = 0; stall_cycle < (index % 4); stall_cycle = stall_cycle + 1) begin
        @(posedge clk);
        if (!add_out_valid || !mac_out_valid) begin
          $fatal(1, "valid dropped while stalled at vector %0d", index);
        end
        if (add_result !== expected_add[index]) begin
          $fatal(1, "vector add mismatch at vector %0d", index);
        end
        if (mac_result !== expected_mac[index]) begin
          $fatal(1, "vector MAC mismatch at vector %0d", index);
        end
      end

      out_ready <= 1'b1;
      @(posedge clk);
      if (!add_out_valid || !mac_out_valid) begin
        $fatal(1, "missing result at vector %0d", index);
      end
      if (add_result !== expected_add[index]) begin
        $fatal(1, "vector add mismatch at vector %0d", index);
      end
      if (mac_result !== expected_mac[index]) begin
        $fatal(1, "vector MAC mismatch at vector %0d", index);
      end
      out_ready <= 1'b0;
      @(posedge clk);
    end

    $display("PASS: %0d randomized vector add/MAC cases with backpressure", CASES);
    $finish;
  end
endmodule

