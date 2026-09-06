`timescale 1ns/1ps

module tb_aes128;
  logic clk = 0;
  logic rst_n = 0;
  always #5 clk = ~clk;

  logic aes_start;
  logic [127:0] key;
  logic [127:0] block_in;
  logic [127:0] block_out;
  logic aes_busy;
  logic aes_done;
  logic ctr_start;
  logic ctr_valid;
  logic [7:0] ctr_byte;
  logic ctr_busy;
  logic ctr_done;
  integer byte_i;
  reg [255:0] ctr_expected;

  aes128_encrypt u_aes (
    .clk_i(clk), .rst_ni(rst_n), .start_i(aes_start), .key_i(key),
    .block_i(block_in), .block_o(block_out), .busy_o(aes_busy), .done_o(aes_done)
  );
  aes128_ctr_stream u_ctr (
    .clk_i(clk), .rst_ni(rst_n), .start_i(ctr_start), .key_i(key),
    .output_bytes_i(32), .out_valid_o(ctr_valid), .out_ready_i(1'b1),
    .out_byte_o(ctr_byte), .busy_o(ctr_busy), .done_o(ctr_done)
  );

  initial begin
    aes_start = 0; ctr_start = 0;
    key = 128'h000102030405060708090a0b0c0d0e0f;
    block_in = 128'h00112233445566778899aabbccddeeff;
    ctr_expected = 256'hc6a13b37878f5b826f4f8162a1c8d879_7346139595c0b41e497bbde365f42d0a;
    repeat (3) @(posedge clk);
    rst_n = 1;

    @(negedge clk); aes_start = 1;
    @(negedge clk); aes_start = 0;
    wait (aes_done);
    if (block_out !== 128'h69c4e0d86a7b0430d8cdb78070b4c55a)
      $fatal(1, "AES-128 FIPS vector mismatch: %032x", block_out);

    byte_i = 0;
    @(negedge clk); ctr_start = 1;
    @(negedge clk); ctr_start = 0;
    while (!ctr_done) begin
      @(posedge clk);
      if (ctr_valid) begin
        if (ctr_byte !== ctr_expected[255-8*byte_i -: 8])
          $fatal(1, "AES-CTR byte %0d mismatch: %02x", byte_i, ctr_byte);
        byte_i = byte_i + 1;
      end
    end
    if (byte_i != 32) $fatal(1, "AES-CTR output length mismatch");
    $display("PASS: AES-128 block and MAYO counter-mode vectors");
    $finish;
  end
endmodule
