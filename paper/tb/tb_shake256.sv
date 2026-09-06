`timescale 1ns/1ps

module tb_shake256;
  logic clk = 1'b0;
  logic rst_n = 1'b0;
  always #5 clk = ~clk;

  logic start;
  logic [31:0] message_bytes;
  logic [31:0] output_bytes;
  logic in_valid;
  logic in_ready;
  logic [7:0] in_byte;
  logic out_valid;
  logic out_ready;
  logic [7:0] out_byte;
  logic busy;
  logic done;
  reg [7:0] expected_empty [0:63];
  reg [7:0] expected_abc [0:63];
  integer output_index;

  shake256_stream dut (
    .clk_i(clk), .rst_ni(rst_n), .start_i(start),
    .message_bytes_i(message_bytes), .output_bytes_i(output_bytes),
    .in_valid_i(in_valid), .in_ready_o(in_ready), .in_byte_i(in_byte),
    .out_valid_o(out_valid), .out_ready_i(out_ready), .out_byte_o(out_byte),
    .busy_o(busy), .done_o(done)
  );

  task automatic begin_hash(input integer length);
    begin
      @(negedge clk);
      message_bytes = length;
      output_bytes = 64;
      start = 1;
      @(negedge clk);
      start = 0;
    end
  endtask

  task automatic send_byte(input [7:0] value);
    begin
      while (!in_ready) @(negedge clk);
      in_byte = value;
      in_valid = 1;
      @(negedge clk);
      in_valid = 0;
    end
  endtask

  initial begin
    $readmemh("tb/data/shake256_empty_64.hex", expected_empty);
    $readmemh("tb/data/shake256_abc_64.hex", expected_abc);
    start = 0; message_bytes = 0; output_bytes = 0;
    in_valid = 0; in_byte = 0; out_ready = 1;
    repeat (3) @(posedge clk);
    rst_n = 1;

    output_index = 0;
    begin_hash(0);
    while (!done) begin
      @(posedge clk);
      if (out_valid && out_ready) begin
        if (out_byte !== expected_empty[output_index])
          $fatal(1, "SHAKE256(empty) byte %0d: got %02x expected %02x",
                 output_index, out_byte, expected_empty[output_index]);
        output_index = output_index + 1;
      end
    end
    if (output_index != 64) $fatal(1, "empty output length mismatch");

    output_index = 0;
    begin_hash(3);
    send_byte(8'h61);
    send_byte(8'h62);
    send_byte(8'h63);
    while (!done) begin
      @(posedge clk);
      if (out_valid && out_ready) begin
        if (out_byte !== expected_abc[output_index])
          $fatal(1, "SHAKE256(abc) byte %0d: got %02x expected %02x",
                 output_index, out_byte, expected_abc[output_index]);
        output_index = output_index + 1;
      end
    end
    if (output_index != 64) $fatal(1, "abc output length mismatch");

    $display("PASS: SHAKE256 FIPS 202 known-answer tests");
    $finish;
  end
endmodule
