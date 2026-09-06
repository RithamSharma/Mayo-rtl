`timescale 1ns/1ps
module tb_crypto_cores;
  logic clk=0, rst_n=0;
  logic aes_start, aes_busy, aes_done;
  logic [127:0] aes_key, aes_in, aes_out;
  logic ctr_init, ctr_next, ctr_ready, ctr_valid;
  logic [127:0] ctr_key, ctr_count, ctr_stream, ctr_count_o;
  logic shake_start, shake_in_valid, shake_in_ready, shake_finalize;
  logic shake_out_valid, shake_out_ready, shake_busy, shake_done;
  logic [7:0] shake_in_byte, shake_out_byte;
  logic [15:0] shake_out_len;
  logic [511:0] shake_got;
  integer n;

  always #5 clk=~clk;

  aes128_encrypt u_aes(.clk_i(clk),.rst_ni(rst_n),.zeroize_i(1'b0),.start_i(aes_start),
    .key_i(aes_key),.block_i(aes_in),.block_o(aes_out),.busy_o(aes_busy),.done_o(aes_done),.fault_o());
  aes128_ctr u_ctr(.clk_i(clk),.rst_ni(rst_n),.zeroize_i(1'b0),.init_i(ctr_init),.key_i(ctr_key),
    .counter_i(ctr_count),.next_i(ctr_next),.ready_o(ctr_ready),.stream_o(ctr_stream),
    .stream_valid_o(ctr_valid),.counter_o(ctr_count_o),.fault_o());
  shake256_core u_shake(.clk_i(clk),.rst_ni(rst_n),.zeroize_i(1'b0),.start_i(shake_start),
    .out_len_i(shake_out_len),.in_valid_i(shake_in_valid),.in_ready_o(shake_in_ready),
    .in_byte_i(shake_in_byte),.finalize_i(shake_finalize),.out_valid_o(shake_out_valid),
    .out_ready_i(shake_out_ready),.out_byte_o(shake_out_byte),.busy_o(shake_busy),.done_o(shake_done));

  initial begin
    aes_start=0; aes_key=0; aes_in=0; ctr_init=0; ctr_next=0; ctr_key=0; ctr_count=0;
    shake_start=0; shake_out_len=0; shake_in_valid=0; shake_in_byte=0;
    shake_finalize=0; shake_out_ready=1; shake_got=0;
    repeat(2) @(negedge clk); rst_n=1;

    // FIPS-197 C.1 AES-128 encryption known-answer test.
    aes_key=128'h000102030405060708090a0b0c0d0e0f;
    aes_in =128'h00112233445566778899aabbccddeeff;
    @(negedge clk); aes_start=1;
    @(negedge clk); aes_start=0;
    wait(aes_done);
    if(aes_out!==128'h69c4e0d86a7b0430d8cdb78070b4c55a)
      $fatal(1,"AES-128 KAT failed: %h",aes_out);

    // NIST SP 800-38A F.5.1 first AES-CTR key-stream block.
    ctr_key=128'h2b7e151628aed2a6abf7158809cf4f3c;
    ctr_count=128'hf0f1f2f3f4f5f6f7f8f9fafbfcfdfeff;
    @(negedge clk); ctr_init=1;
    @(negedge clk); ctr_init=0; ctr_next=1;
    @(negedge clk); ctr_next=0;
    wait(ctr_valid);
    if(ctr_stream!==128'hec8cdf7398607cb0f2d21675ea9ea1e4)
      $fatal(1,"AES-CTR KAT failed: %h",ctr_stream);

    // FIPS-202 SHAKE256("", 512 bits).
    shake_out_len=64;
    @(negedge clk); shake_start=1;
    @(negedge clk); shake_start=0; shake_finalize=1;
    @(negedge clk); shake_finalize=0;
    n=0;
    while(n<64) begin
      @(posedge clk);
      if(shake_out_valid) begin
        shake_got[511-n*8 -:8]=shake_out_byte;
        n=n+1;
      end
    end
    if(shake_got!==512'h46b9dd2b0ba88d13233b3feb743eeb243fcd52ea62b81b82b50c27646ed5762fd75dc4ddd8c0f200cb05019d67b592f6fc821c49479ab48640292eacb3b7c4be)
      $fatal(1,"SHAKE256 empty KAT failed: %h",shake_got);
    $display("PASS tb_crypto_cores");
    $finish;
  end
endmodule
